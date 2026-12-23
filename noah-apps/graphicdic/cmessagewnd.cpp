/*
 * cmessagewnd.cpp: CMessageWnd (see cmessagewnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <qlabel.h>
#include <qpe/applnk.h>
#include <qpe/qpeapplication.h>
#include "cmessagewnd.h"
#include "gdglobal.h"

CMessageWnd::CMessageWnd(QWidget *parent, const char *name, WFlags f)
    : CBaseWnd(parent, name, f, TRUE)
{
    setGeometry(40, 80, 240, 108);
    setBackgroundColor(QColor(255, 128, 128));
    m_picDir = QString(GetPicDir());
    m_pLabel = new QLabel(this);
    m_pLabel->setAlignment(Qt::AlignCenter);
    m_pLabel->setGeometry(0, 0, 240, 108);
    m_pLabel->setBackgroundColor(QColor(255, 128, 128));
    m_pLabel->setTextFormat(Qt::RichText);
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    qt_vendor_reserved = FALSE;
    setIcon(AppLnk(QPEApplication::qpeDir() + QString("apps/3Dictionary/graphicdic.desktop")).pixmap());
    setCaption(tr("system notify:"));
}

CMessageWnd::~CMessageWnd()
{
    if (m_pLabel) {
        delete m_pLabel;
        m_pLabel = 0;
    }
}

void CMessageWnd::show(QString text)
{
    printf("===========CMessageWnd::show==============\n");
    m_text = text;
    m_pLabel->setText(tr(text.latin1()));
    QWidget::show();
}

/* Unused (vendor). */
void CMessageWnd::close()
{
    printf("===========CMessageWnd::close=============\n");
    QWidget::close();
}

void CMessageWnd::closeEvent(QCloseEvent *e)
{
    printf("===========CMessageWnd::closeEvent=============\n");
    CBaseWnd::closeEvent(e);
}

void CMessageWnd::paintEvent(QPaintEvent *)
{
}
