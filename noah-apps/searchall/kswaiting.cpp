/*
 * kswaiting.cpp: see kswaiting.h. Reconstructed from the vendor binary.
 */
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qpe/qpeapplication.h>
#include "kswaiting.h"

KSWaiting::KSWaiting(QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    setGeometry(64, 65, 192, 56);
    /* Vendor quirk: the device's directory, not $OPIEDIR. */
    setBackgroundPixmap(QPixmap("/opt/QtPalmtop/pics/np1000/dict/deco_messageframe.png"));
    setFixedSize(192, 56);
    QHBoxLayout *layout = new QHBoxLayout(this);
    m_label = new QLabel(QObject::tr("搜索中,请稍候..."), this);
    m_label->setBackgroundMode(NoBackground);
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(*backgroundPixmap());
    m_label->setFrameStyle(6);
    m_label->installEventFilter(this);
    layout->addWidget(m_label);
    m_label->setAlignment(AlignHCenter | AlignVCenter);
}
