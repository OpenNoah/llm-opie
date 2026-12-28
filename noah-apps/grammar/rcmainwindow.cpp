// RCMainWindow (see rcmainwindow.h).

#include <iostream>
#include "rcmainwindow.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/global.h>
#include "yccpublic.h"
#include "yccbutton.h"
#include "yccfileread.h"
#include "yccdirbrowse.h"
#include "ycctestmain.h"
#include "yccovermassagebox.h"
#include "yccsearchshowmain.h"
#include "yccerrorviewlist.h"
#include "mylineedit.h"
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_PORT
#define fopen(file, mode) fopen(NOAH_PATH_C(file), mode)
#endif

RCMainWindow::RCMainWindow(QString file, QWidget *parent, const char *title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    QPixmap normal, pressed, searchNormal, searchPressed, back;
    fontSize = 16;
    m_file = file;
    if ((fpr = fopen(QTextCodec::codecForName("GBK")->fromUnicode(file), "rb")) == NULL)
        return;
    if (!yccFR.createMainIndex() || !yccFR.readHuffmanCode()) {
        fclose(fpr);
#ifndef __mips__
        fpr = NULL;                     // vendor: closeEvent() closes it a second time
#endif
        return;
    }
    setCaption(YCC_GBK(title));
    SetCustomButtons(1);
    YCC_LOAD(back, "bg_gramma.png");
    setBackgroundPixmap(QPixmap(YCC_PIC("bg_gramma.png")));
    YCC_LOAD(normal, "button_nor.png");
    YCC_LOAD(pressed, "button_clk.png");
    YCC_LOAD(searchNormal, "search.png");
    YCC_LOAD(searchPressed, "search_clk.png");
    m_search = new yccButton(searchNormal, searchPressed, "", this);
    m_search->setGeometry(back.width() - searchNormal.width(), 0, searchNormal.width(), searchNormal.height());
    connect(m_search, SIGNAL(clicked ()), this, SLOT(clickSearch()));
    m_zsd = new yccButton(normal, pressed, "语法知识点", this);
    m_zsd->setGeometry((back.width() - normal.width()) / 2, back.height() / 3 + 5, normal.width(), normal.height());
    connect(m_zsd, SIGNAL(clicked ()), this, SLOT(clickJieTiJiQiao()));
    m_mnks = new yccButton(normal, pressed, "模拟考场", this);
    m_mnks->setGeometry((back.width() - normal.width()) / 2, back.height() / 3 * 2 - 5, normal.width(), normal.height());
    connect(m_mnks, SIGNAL(pressed ()), this, SLOT(clickMoNiKaoShi()));
    QCopEnvelope("QPE/TaskBar", "showTaskBar()");
    m_edit = new MYLineEdit("", this);
    m_edit->setGeometry(120, 0, 200 - searchNormal.width(), searchNormal.height());
    m_edit->setFocus();
    m_edit->setDefInputMethods(31, 8);
    connect(m_edit, SIGNAL(presseEnter ()), this, SLOT(clickSearch()));
    showMaximized();
    createErrorReview();
}

RCMainWindow::~RCMainWindow()
{
}

QImage RCMainWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString name;
    bool down = state & QWSButton::MouseOver && state & QWSButton::Clicked;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (ODER.head)
            name += down ? "ErrView_CLK.png" : "ErrView_NOR.png";
        else
            name += "ErrView_GRY.png";
        break;
    default:
        break;
    }
    return QImage(YCC_PIC(name));
}

int RCMainWindow::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 62;
}

void RCMainWindow::ButtonClicked(WindowDecorationInterface::Button)
{
    if (ODER.head) {
        YccErrorViewList dlg(this, "", FALSE, 1, FALSE);
        dlg.setName("errorViewList");
        dlg.exec(FALSE);
    }
}

void RCMainWindow::clickJieTiJiQiao()
{
    defaultType = YCC_ZSD;
    YccDirBrowse dlg(this, "语法知识点", FALSE, 1, FALSE);
    dlg.setName("zsdDir");
    dlg.exec(FALSE);
}

void RCMainWindow::clickMoNiKaoShi()
{
    defaultType = YCC_MNKS;
    YccTestMain dlg(this, "模拟考场", FALSE, 1, TRUE);
    dlg.setName("examMain");
    dlg.exec(FALSE);
}

// One letter, digit or Chinese character at least; a single other sign is refused.
void RCMainWindow::clickSearch()
{
    QString key = QTextCodec::codecForName("GBK")->fromUnicode(m_edit->text());     // the bytes of the GBK text
    if (key.isNull() || key.isEmpty()) {
        YccOverMassageBox box(this);
        box.autoTiShi("请输入搜索关键字!", 3000);
        box.exec();
        return;
    }
    char text[32];
    memset(text, 0, sizeof(text));
    if (key.length() < 3) {
        strcpy(text, key);
        if ((key.length() == 1 && !isalnum((unsigned char)text[0]))
            || (key.length() == 2 && (unsigned char)text[0] < 0xb0)) {
            YccOverMassageBox box(this);
            box.autoTiShi("输入关键字被禁止!", 3000);
            box.exec();
            return;
        }
    }
    Global::hideInputMethod();
    YccSearchShowMain dlg(QTextCodec::codecForName("GBK")->fromUnicode(m_edit->text()),
                          QTextCodec::codecForName("GBK")->fromUnicode(m_file), this, QString::null, FALSE, 1, FALSE);
    dlg.setName("searchList");
    dlg.exec(FALSE);
}

void RCMainWindow::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape)
        close();
    else
        QDialog::keyPressEvent(e);
}

void RCMainWindow::closeEvent(QCloseEvent *e)
{
    if (fpr) {
        fclose(fpr);
#ifndef NOAH_HOST_PORT
        system("sync");
#endif
#ifndef __mips__
        fpr = NULL;
#endif
    }
    if (!saveErrorPose()) {
        YccOverMassageBox box(this);
        box.autoTiShiError("错题保存不成功,\n磁盘已满或被锁定!", 3000);
        box.exec();
    }
    ODER.cur = ODER.head;
    while (ODER.cur) {
        ODER.head = ODER.cur->next;
        delete ODER.cur;
        ODER.cur = ODER.head;
    }
    ODER.head = NULL;
    QDialog::closeEvent(e);
}
