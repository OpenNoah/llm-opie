/**********************************************************************
 ** NMQShutDown — np1000 auto-shutdown widget. RECONSTRUCTED from the
 ** vendor qpe binary (stripped; np1501 RE, 06-opie.md round 27y). The
 ** vendor source does not exist in-tree; this is rebuilt from the
 ** disassembly. Vendor method set: ctor/dtor/timeout/hide/eventFilter +
 ** moc. Status: structure + ctor/hide/eventFilter decoded; the 1380B
 ** timeout() countdown/color logic is PARTIAL (marked RE-FINE below).
 **********************************************************************/
#ifndef NMQ_SHUTDOWN_H
#define NMQ_SHUTDOWN_H

#include <qwidget.h>
#include <qpixmap.h>

class QTimer;
class QLabel;

class NMQShutDown : QWidget
{
    Q_OBJECT
public:
    NMQShutDown( QWidget *parent = 0, const char *name = 0, uint flags = 0 );
    virtual ~NMQShutDown();

    // vendor override: emits QCop QPE/System NP1000_shutdown(int) + stops timer
    void hide();

protected:
    // vendor: intercepts QEvent types 2..7 (MouseButtonPress..KeyRelease)
    virtual bool eventFilter( QObject *o, QEvent *e );

private slots:
    void timeout();

private:
    QPixmap m_pixmap;      // auto_turnoff.png smoothScaled(320,240)
    int     m_countdown;   // countdown value (vendor member @ offset 160)
    QTimer *m_timer;       // countdown timer
    QLabel *m_label;       // countdown-HTML display (vendor member @ offset 168;
                           //   timeout sets it via virtual vtable+452 = setText)
    char    m_done;        // expiry flag (vendor member @ offset 164)
    // RE-FINE: vendor member @ offset 156 (pointer; expiry path tests p[36])
    //   + the ctor tail (0x4753e8+) that creates m_label/m_timer/m_done.
};

#endif // NMQ_SHUTDOWN_H
