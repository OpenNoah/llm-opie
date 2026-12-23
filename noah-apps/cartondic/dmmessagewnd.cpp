/*
 * dmmessagewnd.cpp: DMMessageWnd (see dmmessagewnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <qlabel.h>
#include <qpe/applnk.h>
#include <qpe/qpeapplication.h>
#include "dmmessagewnd.h"
#include "dmglobal.h"

DMMessageWnd::DMMessageWnd(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, FALSE)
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
    setIcon(AppLnk(QPEApplication::qpeDir() + QString("apps/3Dictionary/cartondic.desktop")).pixmap());
    setCaption(QObject::tr("system notify:"));
}

DMMessageWnd::~DMMessageWnd()
{
    if (m_pLabel) {
        delete m_pLabel;
        m_pLabel = 0;
    }
}

void DMMessageWnd::paintEvent(QPaintEvent *)
{
}

void DMMessageWnd::show(QString text)
{
    printf("===========DMMessageWnd::show==============\n");
    m_text = text;
    m_pLabel->setText(tr(text.latin1()));
    QWidget::show();
}

/* Unused (vendor). */
void DMMessageWnd::close()
{
    printf("===========DMMessageWnd::close=============\n");
    QWidget::close();
}

void DMMessageWnd::closeEvent(QCloseEvent *e)
{
    printf("===========DMMessageWnd::closeEvent=============\n");
    QWidget::closeEvent(e);
}
