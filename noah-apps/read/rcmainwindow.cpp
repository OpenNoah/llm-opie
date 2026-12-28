// RCMainWindow (see rcmainwindow.h).

#include "rcmainwindow.h"
#include <qpe/qcopenvelope_qws.h>
#include "yccpublic.h"
#include "yccbutton.h"
#include "yccfileread.h"
#include "yccdirbrowse.h"
#include "ycctestmain.h"
#include "yccanswerending.h"
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_PORT
#define fopen(file, mode) fopen(NOAH_PATH_C(file), mode)
#endif

YccFileRead yccFR;
YccTestIndex tId;

RCMainWindow::RCMainWindow(QString file, QString title, QWidget *parent, const char *name)
#ifdef NOAH_HOST_RESIZE
    : QMainWindow(parent, name), m_stretch(this, QSize(320, 214))
#else
    : QMainWindow(parent, name)
#endif
{
    fontSize = 16;
    m_current = 1;
    m_jtjq = NULL;
    m_zhxl = NULL;
    m_mnks = NULL;
    if ((fpr = fopen(QTextCodec::codecForName("GBK")->fromUnicode(file), "rb")) == NULL)
        return;
    if (!yccFR.createMainIndex() || !yccFR.readHuffmanCode()) {
        fclose(fpr);
#ifndef __mips__
        fpr = NULL;                     // vendor: closed again by the destructor
#endif
        return;
    }
    setCaption(YCC_GBK(title));
    YCC_LOAD(m_back, "bg_read.png");
    setBackgroundPixmap(m_back);
    YCC_LOAD(m_normal, "button_nor.png");
    YCC_LOAD(m_pressed, "button_clk.png");
    m_jtjq = new yccButton(m_pressed, m_pressed, "解题技巧", this);
    m_jtjq->setGeometry((m_back.width() - m_normal.width()) / 2, m_back.height() / 3, m_normal.width(), m_normal.height());
    connect(m_jtjq, SIGNAL(clicked ()), this, SLOT(clickJieTiJiQiao()));
    m_zhxl = new yccButton(m_normal, m_pressed, "综合训练", this);
    m_zhxl->setGeometry((m_back.width() - m_normal.width()) / 2, m_back.height() / 2, m_normal.width(), m_normal.height());
    connect(m_zhxl, SIGNAL(clicked ()), this, SLOT(clickZongHeXunLian()));
    m_mnks = new yccButton(m_normal, m_pressed, "模拟考场", this);
    m_mnks->setGeometry((m_back.width() - m_normal.width()) / 2, m_back.height() / 3 * 2, m_normal.width(), m_normal.height());
    connect(m_mnks, SIGNAL(pressed ()), this, SLOT(clickMoNiKaoShi()));
    QCopEnvelope("QPE/TaskBar", "showTaskBar()");
    showMaximized();
}

#ifdef NOAH_HOST_RESIZE
void RCMainWindow::resizeEvent(QResizeEvent *e)
{
    QMainWindow::resizeEvent(e);
    if (m_mnks)                         // the last one made
        m_stretch.apply();
}
#endif

RCMainWindow::~RCMainWindow()
{
    if (fpr)
        fclose(fpr);
    if (m_jtjq) {
        delete m_jtjq;
        m_jtjq = NULL;
    }
    if (m_zhxl) {
        delete m_zhxl;
        m_zhxl = NULL;
    }
    if (m_mnks) {
        delete m_mnks;
        m_mnks = NULL;
    }
}

bool RCMainWindow::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        QCopEnvelope("QPE/TaskBar", "showTaskBar()");
    }
    QMainWindow::event(e);
    return TRUE;
}

void RCMainWindow::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Right:
    case Key_Down:
        toDrawXiahHua(m_current, TRUE);
        m_current++;
        if (m_current > 3)
            m_current = 1;
        toDrawXiahHua(m_current, FALSE);
        break;
    case Key_Left:
    case Key_Up:
        toDrawXiahHua(m_current, TRUE);
        m_current--;
        if (m_current == 0)
            m_current = 3;
        toDrawXiahHua(m_current, FALSE);
        break;
    case Key_Enter:
        switch (m_current) {
        case 1:
            clickJieTiJiQiao();
            return;
        case 2:
            clickZongHeXunLian();
            return;
        case 3:
            clickMoNiKaoShi();
            return;
        }
    default:
        QWidget::keyPressEvent(e);
        break;
    }
}

/* Draws the button with its normal or its highlighted picture */
void RCMainWindow::toDrawXiahHua(int button, bool normal)
{
    switch (button) {
    case 1:
        if (normal)
            m_jtjq->m_normal = m_normal;
        else
            m_jtjq->m_normal = m_pressed;
        m_jtjq->repaint(0, 0, m_jtjq->width(), m_jtjq->height(), TRUE);
        m_current = 1;
        break;
    case 2:
        if (normal)
            m_zhxl->m_normal = m_normal;
        else
            m_zhxl->m_normal = m_pressed;
        m_zhxl->repaint(0, 0, m_zhxl->width(), m_zhxl->height(), TRUE);
        m_current = 2;
        break;
    case 3:
        if (normal)
            m_mnks->m_normal = m_normal;
        else
            m_mnks->m_normal = m_pressed;
        m_mnks->repaint(0, 0, m_mnks->width(), m_mnks->height(), TRUE);
        m_current = 3;
        break;
    }
}

void RCMainWindow::clickJieTiJiQiao()
{
    defaultType = YCC_JTJQ;
    if (m_current != 1) {
        toDrawXiahHua(m_current, TRUE);
        m_current = 1;
        toDrawXiahHua(m_current, FALSE);
    }
    YccDirBrowse dlg(0, this, "解题技巧", FALSE, 1, FALSE);
    dlg.setName("dirBrowse");
    dlg.exec(FALSE);
}

void RCMainWindow::clickZongHeXunLian()
{
    defaultType = YCC_ZHXL;
    if (m_current != 2) {
        toDrawXiahHua(m_current, TRUE);
        m_current = 2;
        toDrawXiahHua(m_current, FALSE);
    }
    YccDirBrowse dlg(0, this, "综合训练", FALSE, 1, FALSE);
    dlg.setName("dirBrowse");
    dlg.exec(FALSE);
}

void RCMainWindow::clickMoNiKaoShi()
{
    defaultType = YCC_MNKS;
    if (m_current != 3) {
        toDrawXiahHua(m_current, TRUE);
        m_current = 3;
        toDrawXiahHua(m_current, FALSE);
    }
    YccTestMain dlg(0, this, caption(), FALSE, 1, TRUE);
    dlg.setName("testMain");
    dlg.exec(FALSE);
}

void RCMainWindow::putinButClkPro()
{
    YccAnswerEnding dlg(this, QString::null, FALSE, 1, FALSE);
    dlg.setName("answerEnding");
    dlg.exec(TRUE);
}

void RCMainWindow::clickTijiao()
{
    clickTijiaoSignals();
}
