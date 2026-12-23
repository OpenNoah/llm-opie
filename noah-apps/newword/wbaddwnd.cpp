/*
 * wbaddwnd.cpp: WBAddWnd (see wbaddwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include "wbaddwnd.h"
#include "wbmainwnd.h"
#include "wbglobal.h"
#include "nmcommonwidget.h"
#ifdef NOAH_HOST_RESIZE
#include <qimage.h>
#include <qpe/noahpage.h>
#endif

/* A word book has at most this many groups. */
#define MAX_GROUPS 50

bool WBAddWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            Global::hideInputMethod();
            close();
            break;
        case Key_Enter:
            Global::hideInputMethod();
            yesButtonClicked();
            break;
        }
    }
    return QWidget::event(e);
}

void WBAddWnd::yesButtonClicked()
{
    if ("" == m_edit->text()) {
        QMessageBox::information(0, "", tr("组名不能为空"));
    } else if ("" != m_edit->text() || strlen(m_edit->text().latin1()) < 10) {
        char name[WB_NAME_LEN] = { 0 };
        strcpy(name, GBK_CODEC->fromUnicode(m_edit->text()));
        if (iMark == 0) {
            if (m_groups == MAX_GROUPS) {
                QMessageBox::information(0, "", tr("生词组已到最大"));
            } else {
                unsigned short size = m_groups * WB_NAME_LEN;
                unsigned short count = 0;
                char old[WB_NAME_LEN] = { 0 };
                char *names = (char *)malloc(size);
                memset(names, 0, size);
                WBReadGroupList(language, m_groups, &count, names, size);
                qDebug("ReadGroupList success*******%d******!\n", count);
                for (int i = 0; i < count; i++) {
                    memcpy(old, names + i * WB_NAME_LEN, WB_NAME_LEN);
                    if (strcmp(name, old) == 0) {
                        free(names);
                        QMessageBox::information(0, "", tr("组名重复"));
                        return;
                    }
                }
                WBCreateNewGroup(language, name);
                ((WBMainWnd *)parent())->m_list->insertItem(GBK_CODEC->toUnicode(name));
                free(names);
            }
        } else {
            if (strcmp(m_oldName, name) != 0) {
                WBRenameAGroup(language, m_oldName, name);
                WBMainWnd *w = (WBMainWnd *)parent();
                w->m_list->clear();
                w->initTitleList();
                w->m_list->setSelected(iMark, TRUE);
                if (m_defaultId != 0)
                    w->m_list->changeItem(GBK_CODEC->toUnicode(name) + QString("%1").arg(tr("(默认)")), iMark);
            } else {
                QMessageBox::information(0, "", tr("组名重复"));
            }
        }
    }
    close();
}

WBAddWnd::WBAddWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    m_oldName = 0;
    m_defaultId = 0;
    setCaption(tr("wordbook"));
    clearWFlags(WStyle_Minimize);
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);
    setBackgroundPixmap(QPixmap(Dict_qembed_findData(Dict_qembed_findData("/pics/np1000/dict/NP_WORDBOOK_BG.png").latin1())));
    WBGetGroupNum(language, &m_groups);
    m_edit = new QLineEdit(this);
    m_edit->setFrame(FALSE);
    m_edit->setMaxLength(10);
    m_edit->setDefInputMethods(0x19, 8);
    m_edit->setGeometry(18, 36, 218, 24);
    m_edit->setFocus();
    m_yes = new QPushButton(this);
    m_yes->setGeometry(248, 36, 48, 24);
    m_yes->setBackgroundColor(white);
    m_yes->setText(tr("确定"));
    connect(m_yes, SIGNAL(clicked()), this, SLOT(yesButtonClicked()));
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    move(-1, -1);
#ifdef NOAH_HOST_RESIZE
    NoahPage *p = new NoahPage(this);
    p->add(m_edit, 18, 36, NoahPage::End - 84, 60);
    p->add(m_yes, NoahPage::End - 72, 36, NoahPage::End - 24, 60);
#endif
}

void WBAddWnd::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
#ifdef NOAH_HOST_RESIZE
    if (size() != QSize(320, 214))
        p.drawImage(0, 0, QImage(Dict_qembed_findData("/pics/np1000/dict/NP_WORDBOOK_BG.png")).smoothScale(width(), height()));
    else
#endif
    p.drawPixmap(0, 0, QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_WORDBOOK_BG.png")));
    p.drawText(20, 24, tr("请输入组名:"));
    p.end();
}

void WBAddWnd::initLineEdit(char *oldName, int defaultId)
{
    m_defaultId = defaultId;
    m_oldName = oldName;
    qDebug("***********%s********\n", m_oldName);
    m_edit->setText(GBK_CODEC->toUnicode(m_oldName));
}

WBAddWnd::~WBAddWnd()
{
}
