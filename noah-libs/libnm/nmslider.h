/*
 * NMSlider -- value slider of the NoMobile settings UI (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A QWidget (not a QSlider) with an integer range
 * [min, max] at +0x9c/+0xa0, the current value at +0xa4 and a label string at +0xa8. The
 * mouse handlers are moc slots (protected) and clicked(int) is the only signal.
 */
#ifndef NM_SLIDER_H
#define NM_SLIDER_H

#include <qwidget.h>
#include <qstring.h>

class NMSlider : public QWidget
{
    Q_OBJECT
public:
    NMSlider( QWidget *parent, const char *name, int min, int max );
    ~NMSlider();

    void setValue( int );
    int value() const { return m_value; }                       // inline: screensets
    void setLabel( const QString &text ) { m_label = text; }    // inline: screensets

signals:
    void clicked( int );

public slots:   // vendor moc table: all three public (access 2)
    void mouseMoveEvent( QMouseEvent * );
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );

protected:
    void paintEvent( QPaintEvent * );

private:
    void paintContent( QPainter & );

    int m_min;          // +0x9c
    int m_max;          // +0xa0
    int m_value;        // +0xa4
    QString m_label;    // +0xa8
};

#endif // NM_SLIDER_H
