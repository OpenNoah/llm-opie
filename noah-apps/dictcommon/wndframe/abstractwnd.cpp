/*
 * abstractwnd.cpp: AbstractWnd (see abstractwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include "abstractwnd.h"
#include "wndcontroller.h"

void AbstractWnd::BackupCurrntParameter()
{
    BaseParameter *p = new BaseParameter(0, FALSE, QString(0), -1, -1, (unsigned int)-1, FALSE, FALSE, FALSE);
    p->SetParameter(m_pParam);
    m_pBackup->append(p);
}

/* Closing the start window ends the program; the others go back to the window
   before (WndController::ReturnWnd). */
void AbstractWnd::closeEvent(QCloseEvent *e)
{
    if (Flag() == WND_MAINENTRY) {
        e->accept();
    } else if (Flag() == WND_DETAIL) {
        if (!m_pParam) {
            e->accept();
        } else if (m_pParam->m_bSingle) {
            e->ignore();
            WndController::Instance(FALSE)->ReturnWnd();
            if (!WndController::Instance(FALSE)->GetActiveWnd())
                printf("Oops, fail to get active window\n");
        } else {
            e->ignore();
            WndController::Instance(FALSE)->ReturnWnd();
        }
    } else {
        e->ignore();
        WndController::Instance(FALSE)->ReturnWnd();
    }
}

AbstractWnd::AbstractWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pParam(0), m_pBackup(0), m_bNewParam(FALSE)
{
    SetCustomButtons(0);
    setFixedSize(320, 214);
    InitConstructData();
}

AbstractWnd::~AbstractWnd()
{
    FreeConstructData();
}

bool AbstractWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        if (((QKeyEvent *)e)->key() == Key_Escape)
            close(FALSE);
    }
    return NMQWidget::event(e);
}

int AbstractWnd::Activate()
{
    if (m_pBackup->count() && !m_bNewParam) {
        /* coming back: the parameter saved when the next window opened */
        BaseParameter *p = m_pBackup->getLast();
        p->m_bRestored = TRUE;
        m_pParam->SetParameter(p);
        QList<BaseParameter> *list = m_pBackup;
        list->last();
        list->remove();
        delete p;
    }
    m_bNewParam = FALSE;
    if (!m_pParam->m_bKeep)
        InitActivateData();
    ProcParameter(*m_pParam);
    if (!isVisible()) {
        move(-1, -1);
        show();
    }
    return 0;
}

int AbstractWnd::InitConstructData()
{
    setGeometry(0, 0, 320, 240);
    m_pParam = new BaseParameter(0, FALSE, QString(0), -1, -1, (unsigned int)-1, FALSE, FALSE, FALSE);
    m_pBackup = new QList<BaseParameter>;
    return 0;
}

int AbstractWnd::FreeConstructData()
{
    if (m_pParam) {
        delete m_pParam;
        m_pParam = 0;
    }
    if (m_pBackup) {
        delete m_pBackup;
        m_pBackup = 0;
    }
    return 0;
}

int AbstractWnd::SetParameter(const BaseParameter *p)
{
    m_pParam->SetParameter(p);
    m_bNewParam = TRUE;
    return 0;
}

QString AbstractWnd::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return QString();
}

int AbstractWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

int AbstractWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void AbstractWnd::ButtonClicked(WindowDecorationInterface::Button)
{
}

void AbstractWnd::ProcParameter(const BaseParameter &)
{
}

int AbstractWnd::FreeActivateData()
{
    return 0;
}

int AbstractWnd::InitActivateData()
{
    return 0;
}

int AbstractWnd::Unactivate()
{
    if (!m_pParam->m_bKeep) {
        hide();
        FreeActivateData();
    } else {
        m_pParam->m_bKeep = FALSE;
    }
    return 0;
}
