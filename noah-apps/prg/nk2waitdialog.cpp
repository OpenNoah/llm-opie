// NK2WaitDialog (see nk2waitdialog.h). Vendor object 8 (0x436400..0x437600).

#include "nk2waitdialog.h"
#include "nk2embed.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

#include <qapplication.h>
#include <qpalette.h>
// RE: the vendor object has a copy of QGList's vtable and count(): it includes a header that
// pulls in qglist.h (which one is not known; this one does)
#include <qimage.h>
#include <qtimer.h>
#include <qpainter.h>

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
#if defined(NK2_CAS) && !defined(NK2_LIBCAS)
    m_stepTimer->start(100, TRUE);
    m_timeoutTimer->start(1000, TRUE);
#else
    m_stepTimer->start(50, TRUE);
    m_timeoutTimer->start(180000, TRUE);
#endif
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

#if defined(NK2_CAS) && !defined(NK2_LIBCAS)
#define WAIT_DOTS 6
#else
#define WAIT_DOTS 3
#endif

void NK2WaitDialog::paintEvent(QPaintEvent *e)
{
    if (!e)
        return;
    QFrame::paintEvent(e);
    // The text in the middle, with room for the dots
    QRect r = e->rect();
    QPixmap pm(r.size());
    pm.fill(this, r.left(), r.top());
    QPainter p(&pm);
    p.translate(-r.left(), -r.top());
    QFontMetrics fm(font());
    int textWidth = fm.width(m_text) + fm.width(".") * (WAIT_DOTS - m_step);
    int h = fm.height();
    int x = (192 - textWidth) / 2;
    int y = h + (56 - h) / 2;
    if (x < 0)
        x = 2;
    if (y < h)
        y = h + 2;
    p.drawText(x, y, m_text);
    p.end();
    bitBlt(this, r.left(), r.top(), &pm);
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
#if defined(NK2_CAS) && !defined(NK2_LIBCAS)
    m_step = 1;
    m_text += QString(".");
#else
    m_step = 3;
    m_text += QString("...");
#endif
    update();
    qApp->processEvents();
}

NK2WaitDialog::NK2WaitDialog(const QString &text, QWidget *parent, const char *name)
    : QLabel(parent, name, WType_TopLevel | WType_Modal | WStyle_Customize | WStyle_Dialog
             | WRepaintNoErase),
      m_text(text), m_step(0), m_stepTimer(0), m_timeoutTimer(0)
{
    if (m_text.isEmpty())
        m_text = tr("Waiting please");
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parent, wdRect));
#else
    setGeometry(wdRect);
#endif
    setBackgroundPixmap(nk2LoadPixmap("bg_popup_small"));
}
