/*
 * NMShiftLabel -- a one-line label whose text scrolls when it is wider than the widget
 * (the path line of the file browser; the same class as in rmanager).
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
    QString text() const;           // not called; the name is ours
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
