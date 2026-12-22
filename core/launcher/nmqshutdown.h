/**********************************************************************
 ** NMQShutDown — np1000 auto-shutdown widget. RECONSTRUCTED from the
 ** vendor qpe binary (stripped; np1501 RE, 06-opie.md round 27y). The
 ** vendor source does not exist in-tree; this is rebuilt from the
 ** disassembly. Vendor method set: ctor/dtor/timeout/hide/eventFilter +
 ** moc. Status: FULLY decoded (add78: timeout/eventFilter/dtors — the
 ** old "1380B timeout PARTIAL" note was a stale sweep; vendor 1532B).
 **********************************************************************/
#ifndef NMQ_SHUTDOWN_H
#define NMQ_SHUTDOWN_H

#include <qwidget.h>
#include <qpixmap.h>

class QTimer;
class QLabel;

// add58: PUBLIC inheritance — the tree had `: QWidget` (class-default
// PRIVATE) from the 27y reconstruction; it never surfaced because
// nothing ever constructed NMQShutDown. The vendor's save()/restore()
// call QWidget members on NMQShutDown* from outside (showFullScreen,
// the widget_state gate) — impossible under private inheritance.
class NMQShutDown : public QWidget
{
    Q_OBJECT
public:
    NMQShutDown( QWidget *parent = 0, const char *name = 0, uint flags = 0 );
    virtual ~NMQShutDown();

    // vendor override: emits QCop QPE/System NP1000_shutdown(int) + stops
    // timer. VIRTUAL in the vendor (add58): its vtable (@0x4d1508) holds
    // NMQShutDown::hide (0x474bb0) in slot 40 as a statically-filled
    // entry — no reloc = local symbol = override (slot 39 = QWidget::show
    // via reloc). OpieScreenSaver::restore calls it through vtable[40].
    virtual void hide();

protected:
    // vendor: intercepts QEvent types 2..7 (MouseButtonPress..KeyRelease)
    virtual bool eventFilter( QObject *o, QEvent *e );

private slots:
    void timeout();

private:
    // Vendor layout (add58, CONFIRMED): sizeof = 172 = the operator_new
    // (0xac) in OpieScreenSaver::save — QWidget base 156 + FOUR members:
    //   m_timer@156 (the expiry path's "p[36]" test = QTimer::id, id@+36),
    //   m_countdown@160, m_done@164, m_label@168.
    // NO pixmap member — the ctor's image is a dead temporary (the
    // vendor ctor has no setBackgroundPixmap; verified scan of
    // 0x475300-0x475d00).
    QTimer *m_timer;       // countdown timer (vendor @156)
    int     m_countdown;   // countdown value (vendor @160)
    bool    m_done;        // expiry flag (vendor @164; bool: lbu, 2026-12-22)
    QLabel *m_label;       // countdown-HTML display (vendor @168;
                           //   timeout sets it via virtual vtable+452 = setText)
};

#endif // NMQ_SHUTDOWN_H
