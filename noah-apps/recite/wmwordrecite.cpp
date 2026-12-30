/*
 * wmwordrecite.cpp: WMWordRecite (see wmwordrecite.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qlabel.h>
#include <qcombobox.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qevent.h>
#include "wmwordrecite.h"
#include "wmworddisplay.h"
#include "wmglobal.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

WMWordRecite::WMWordRecite(QWidget *parent, const char *name)
    : NMQDialog(parent, name)
{
#ifndef __mips__
    /* Never set by the vendor before their first use. */
    m_display = 0;
    m_lastGroupWordNum = 0;
#endif
    setCaption(QObject::tr("Recite"));
    setName("wmstudy");
    setFixedSize(320, 216);
    m_groupNum = 0;
    if (g_WM_ptGlobalVar->mode != WM_LIST)
        WMReadUserSetting(g_WM_ptGlobalVar->setting);

    m_lessonLabel = new QLabel(this);
    m_lessonLabel->setGeometry(40, 20, 80, 25);
    m_lessonLabel->setAlignment(AlignCenter);
    m_lessonLabel->setBackgroundMode(PaletteBase);
    m_lessonLabel->setText(QObject::tr("Lesson"));
    m_groupLabel = new QLabel(this);
    m_groupLabel->setGeometry(40, 50, 80, 25);
    m_groupLabel->setAlignment(AlignCenter);
    m_groupLabel->setBackgroundMode(PaletteBase);
    m_groupLabel->setText(QObject::tr("Group"));
    m_methodLabel = new QLabel(this);
    m_methodLabel->setGeometry(40, 80, 80, 25);
    m_methodLabel->setAlignment(AlignCenter);
    m_methodLabel->setBackgroundMode(PaletteBase);
    m_methodLabel->setText(QObject::tr("Method"));
    m_speedLabel = new QLabel(this);
    m_speedLabel->setGeometry(40, 110, 80, 25);
    m_speedLabel->setAlignment(AlignCenter);
    m_speedLabel->setBackgroundMode(PaletteBase);
    m_speedLabel->setText(QObject::tr("Speed"));

    m_lesson = new QComboBox(FALSE, this);
    m_lesson->setGeometry(130, 20, 160, 25);
    lessonInit();
    m_lesson->setCurrentItem(g_WM_ptGlobalVar->setting->grade - 1);
    connect(m_lesson, SIGNAL(activated( int )), this, SLOT(procLesson( int )));
    m_group = new QComboBox(FALSE, this);
    m_group->setGeometry(130, 50, 160, 25);
    groupInit(g_WM_ptGlobalVar->setting->grade);
    m_group->setCurrentItem(g_WM_ptGlobalVar->setting->group - 1);
    m_method = new QComboBox(FALSE, this);
    m_method->setGeometry(130, 80, 160, 25);
    m_method->insertItem(QObject::tr("Word scan"));
    m_method->insertItem(QObject::tr("Word recite"));
    m_method->insertItem(QObject::tr("Explain recite"));
    m_method->setCurrentItem(g_WM_ptGlobalVar->setting->method);
    connect(m_method, SIGNAL(activated( int )), this, SLOT(procScan( int )));
    m_speed = new QComboBox(FALSE, this);
    m_speed->setGeometry(130, 110, 160, 25);
    speedInit();
    procScan(g_WM_ptGlobalVar->setting->method);

    m_confirm = new QPushButton(this);
    m_confirm->setGeometry(90, 150, 60, 25);
    m_confirm->setText(QObject::tr("Confirm"));
    connect(m_confirm, SIGNAL(released()), this, SLOT(procConfirm()));
    m_return = new QPushButton(this);
    m_return->setGeometry(180, 150, 60, 25);
    m_return->setText(QObject::tr("Return"));
    connect(m_return, SIGNAL(released()), this, SLOT(procrCancel()));

    if (g_WM_ptGlobalVar->mode == WM_LIST) {
        m_lesson->setDisabled(TRUE);
        m_group->setDisabled(TRUE);
    } else if (g_WM_ptGlobalVar->mode == WM_WORDLIB) {
        m_lesson->setDisabled(TRUE);
        m_lesson->setCurrentItem(31);
    }
    m_focus = 0;
    if (g_WM_ptGlobalVar->mode == WM_LIST)
        qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
#ifdef NOAH_HOST_RESIZE
    new NoahPage(this);
#endif
}

void WMWordRecite::lessonInit()
{
    unsigned short count = g_WM_ptGlobalVar->mode == WM_WORDLIB ? 32 : 31;
    for (unsigned short i = 0; i < count; i++)
        m_lesson->insertItem((*g_WM_ptGlobalVar->dictName)[i]);
}

void WMWordRecite::procLesson(int index)
{
    groupInit(index + 1);
}

void WMWordRecite::groupInit(unsigned char grade)
{
    qDebug("Rainleaf**************Grade = %d\n", grade);
    if (g_WM_ptGlobalVar->mode == WM_WORDLIB) {
        unsigned short num = 0;
        WBGetWordNum(WB_DICT_ENGLISH, &num);
        m_groupNum = num / WM_GROUPWORDS;
        m_lastGroupWordNum = num % WM_GROUPWORDS;
        qDebug("Rainleaf**************m_wLastGroupWordNum = %d\n", m_lastGroupWordNum);
        if (m_lastGroupWordNum != 0)
            m_groupNum++;
        else
            m_lastGroupWordNum = WM_GROUPWORDS;
    } else {
        m_groupNum = znbdc_GetFenzuCountIndex(grade, &m_lastGroupWordNum);
    }
    qDebug("Rainleaf**************m_dwGroupNum = %ld\n", (long)m_groupNum);
    m_group->clear();
    for (unsigned int i = 0; i < m_groupNum; i++)
        m_group->insertItem(QString("%1%2%3").arg(QObject::tr("The ")).arg(i + 1).arg(QObject::tr(" group")));
}

void WMWordRecite::speedInit()
{
    m_speed->insertItem(QObject::tr("Handle"));
    for (int i = 1; i <= 30; i++)
        m_speed->insertItem(QString("%1%2%3").arg(QObject::tr("Auto:")).arg(i).arg(QObject::tr("S")));
}

/* Vendor quirk: Return is not handled, only Enter; the keys for the page move the focus. */
bool WMWordRecite::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Enter:
            procConfirm();
            break;
        case Key_PageUp:
            if (m_focus != 0)
                m_focus--;
            changeFocus();
            break;
        case Key_PageDown:
            if (m_focus < 5)
                m_focus++;
            changeFocus();
            break;
        }
    }
    return NMQDialog::event(e);
}

WMWordRecite::~WMWordRecite()
{
}

void WMWordRecite::closeEvent(QCloseEvent *e)
{
    QWidget::closeEvent(e);         /* not NMQDialog (vendor) */
}

void WMWordRecite::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.end();
}

#ifdef NOAH_HOST_RESIZE
/* The controls stay together in the middle of a larger window. */
void WMWordRecite::resizeEvent(QResizeEvent *e)
{
    const int x = QMAX((width() - 320) / 2, 0), y = QMAX((height() - 216) / 2, 0);
    QWidget *labels[] = { m_lessonLabel, m_groupLabel, m_methodLabel, m_speedLabel };
    QWidget *boxes[] = { m_lesson, m_group, m_method, m_speed };
    NMQDialog::resizeEvent(e);
    for (int i = 0; i < 4; i++) {
        labels[i]->move(x + 40, y + 20 + 30 * i);
        boxes[i]->move(x + 130, y + 20 + 30 * i);
    }
    m_confirm->move(x + 90, y + 150);
    m_return->move(x + 180, y + 150);
}
#endif

/* Another method was chosen: no speed if the words are to be typed in. */
void WMWordRecite::procScan(int index)
{
    if (index == WM_WORD) {
        m_speed->setCurrentItem(0);
        m_speed->setDisabled(TRUE);
    } else {
        m_speed->setCurrentItem(g_WM_ptGlobalVar->setting->speed);
        m_speed->setDisabled(FALSE);
    }
}

void WMWordRecite::procConfirm()
{
    g_WM_ptGlobalVar->setting->grade = m_lesson->currentItem() + 1;
    g_WM_ptGlobalVar->setting->group = m_group->currentItem() + 1;
    g_WM_ptGlobalVar->setting->method = m_method->currentItem();
    g_WM_ptGlobalVar->setting->speed = m_speed->currentItem();
    if (g_WM_ptGlobalVar->setting->group == m_groupNum)
        g_WM_ptGlobalVar->groupWords = m_lastGroupWordNum;
    else
        g_WM_ptGlobalVar->groupWords = WM_GROUPWORDS;
    if (g_WM_ptGlobalVar->mode != WM_WORDLIB)
        WMModifyUserSetting(g_WM_ptGlobalVar->setting);
    m_display = new WMWordDisplay(this);
    m_display->showMaximized();
}

void WMWordRecite::changeFocus()
{
    qDebug("Rainleaf*****************the current focus is %d", m_focus);
    switch (m_focus) {
    case 0:
        m_lesson->setFocus();
        break;
    case 1:
        m_group->setFocus();
        break;
    case 2:
        m_method->setFocus();
        break;
    case 3:
        m_speed->setFocus();
        break;
    case 4:
        m_confirm->setFocus();
        break;
    case 5:
        m_return->setFocus();
        break;
    }
}

void WMWordRecite::procrCancel()
{
    close();
}
