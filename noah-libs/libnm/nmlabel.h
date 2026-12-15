/*
 * NMLabel -- clickable label of the NoMobile UI (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A QLabel (QObject: moc with one signal, clicked)
 * that emits clicked() on a completed mouse click or on a Return key release. Two flag
 * bytes at +0xe4 (mouse pressed) and +0xe5 (Return pressed) are its only state.
 */
#ifndef NM_LABEL_H
#define NM_LABEL_H

#include <qlabel.h>
#include <qstring.h>

class NMLabel : public QLabel
{
    Q_OBJECT
public:
    NMLabel( const QString &text, QWidget *parent, const char *name, uint f );
    NMLabel( QWidget *parent, const char *name, uint f );
    ~NMLabel() {}   // RE: inline in the vendor (weak D0/D1 symbols, no out-of-line D2)

signals:
    void clicked();

protected:
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void keyPressEvent( QKeyEvent * );
    void keyReleaseEvent( QKeyEvent * );
    void paintEvent( QPaintEvent * );

private:
    void init();

    bool m_pressed;     // +0xe4
    bool m_keyPressed;  // +0xe5
};

#endif // NM_LABEL_H
