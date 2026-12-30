/*
 * NMShiftLabel -- a one-line label whose text scrolls horizontally when it is wider than
 * the widget (rmanager; used for the path line of the file manager).
 *
 * Layout from the vendor code: QWidget base; text (QString) at +0x9c, scroll offset at +0xa0,
 * text width at +0xa4, text height at +0xa8. The QPaintDevice subobject is at +0x24.
 * The meta-object code comes from moc (nmshiftlabel.moc).
 */
#ifndef NMSHIFTLABEL_H
#define NMSHIFTLABEL_H

#include <qwidget.h>
#include <qstring.h>

class NMShiftLabel : public QWidget
{
    Q_OBJECT

public:
    NMShiftLabel( QWidget * parent = 0, const char * name = 0, WFlags f = 0 );
    ~NMShiftLabel();

    void setText( const QString & text );
    QString text() const;       // not used (vendor)
    void moveText( int dx );

protected:
    void paintEvent( QPaintEvent * e );
    void mousePressEvent( QMouseEvent * e );

private:
    QString m_text;
    int     m_offset;
    int     m_textWidth;
    int     m_textHeight;
};

#endif /* NMSHIFTLABEL_H */
