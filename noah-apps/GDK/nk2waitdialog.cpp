// NK2WaitDialog (see nk2waitdialog.h): GDK's version of the class in nkpublic.

#include "nk2waitdialog.h"
#include "nk2common.h"

#include <qapplication.h>
#include <qpalette.h>
// RE: the vendor object has a copy of QGList's vtable and count(): it includes a header that
// pulls in qglist.h (which one is not known; this one does)
#include <qimage.h>
#include <qtimer.h>

#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

// The dialog's geometry.
static QRect wdRect( 64, 79, 192, 56 );

void NK2WaitDialog::start()
{
    if (!m_stepTimer) {
        m_stepTimer = new QTimer(this);
        connect(m_stepTimer, SIGNAL(timeout()), this, SLOT(procOneStep()));
    }
    if (!m_timeoutTimer) {
        m_timeoutTimer = new QTimer(this);
        connect(m_timeoutTimer, SIGNAL(timeout()), this, SLOT(stop()));
    }
    show();
    qApp->installEventFilter(this);
    m_stepTimer->start(50, TRUE);
    m_timeoutTimer->start(180000, TRUE);
}

void NK2WaitDialog::stop()
{
    if (m_stepTimer)
        m_stepTimer->stop();
    if (m_timeoutTimer)
        m_timeoutTimer->stop();
    qApp->removeEventFilter(this);
    hide();
}

void NK2WaitDialog::paintEvent(QPaintEvent *e)
{
    if (!e)
        return;
    QFrame::paintEvent(e);
}

NK2WaitDialog::~NK2WaitDialog()
{
    if (m_stepTimer) {
        delete m_stepTimer;
        m_stepTimer = 0;
    }
    if (m_timeoutTimer) {
        delete m_timeoutTimer;
        m_timeoutTimer = 0;
    }
}

void NK2WaitDialog::procOneStep()
{
    m_step = 3;
    m_text += QString("...");
    update();
    qApp->processEvents();
}

NK2WaitDialog::NK2WaitDialog(const QString &text, QWidget *parent, const char *name)
    : QLabel(parent, name, WType_TopLevel | WType_Modal | WStyle_Customize | WStyle_Dialog
             | WRepaintNoErase),
      m_text(text), m_step(0), m_stepTimer(0), m_timeoutTimer(0)
{
    if (m_text.isEmpty())
        m_text = tr("请稍候");
    setText(m_text);
    setAlignment(AlignCenter);
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parent, wdRect));
#else
    setGeometry(wdRect);
#endif
    setBackgroundPixmap(nk2Pixmap("bg_popup_small"));
#ifndef __mips__                        // as HandBookcase's: the text is on dark blue
    {
        QPalette pal(palette());
        pal.setColor(QColorGroup::Foreground, white);
        setPalette(pal);
    }
#endif
}
