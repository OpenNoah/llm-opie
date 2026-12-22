/*
 * libtouch-handpanal.so (NP1501): the writing panel. Draws the strokes and collects their
 * points; writingEnd() is emitted with all of them when the pen has been up for the
 * configured time (or the buffer is full).
 *
 * The pen width and colour and the time come from hwsetting.conf ([lineWidth] value,
 * [LineColor] red/green/blue, [interval] value in ms); the "updateHandwriting()" message on
 * QPE/HWProperty reads them again.
 */
#ifndef HWWIDGET_H
#define HWWIDGET_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qtimer.h>
#include <qcstring.h>
#include "chshw.h"

#define HW_MAX_POINTS   1024

class HWWidget : public QWidget
{
    Q_OBJECT
public:
    HWWidget( QWidget *parent = 0, const char *name = 0, WFlags f = 0, QPixmap *bg = 0 );
    ~HWWidget();

public slots:
    void reset();
    void HWDrawLine( const QPoint &from, const QPoint &to );
    void checkRecognizeTimer();
    void AddOnePoint( const QPoint &p );
    bool CheckPoint( const QPoint &p, int distance );
    void procServerMessage( const QCString &msg, const QByteArray &data );
    void resetHandwriting();
    void slotSettingBg( QPixmap *bg );
    void setGeometry( const QRect &r );
    void setGeometry( int x, int y, int w, int h );

signals:
    void writingStart();
    void writingEnd( SamplePoint *points, int count );

protected:
    void paintEvent( QPaintEvent * );
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void mouseMoveEvent( QMouseEvent * );

private:
    bool mouseEventProcess( const QPoint &p, int type );

    int m_count;                // the points in m_points
    SamplePoint m_points[HW_MAX_POINTS];
    QRect m_rect;               // the panel; points outside are dropped
    QTimer *m_timer;            // running while the pen is up after a stroke
    int m_unused;
    QPainter m_painter;
    QPixmap *m_bg;              // the panel's part of the keyboard picture (HWinput's)
    bool m_bWriting;            // the pen is down
    QPoint m_last;              // the last point; x -1 after a stroke
    int m_interval;             // ms without the pen that end a character
    bool m_bActive;             // the panel has a size: emit the signals
    int m_red, m_green, m_blue;
    int m_lineWidth;
};

#endif
