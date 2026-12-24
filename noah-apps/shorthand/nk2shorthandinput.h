#ifndef NK2SHORTHANDINPUT_H
#define NK2SHORTHANDINPUT_H

#include <qwidget.h>
#include <qpointarray.h>

class QPainter;
class QTimer;

// One word, also the record of a .shd file.
struct T_HandFont
{
    int type;                   // 1: word, 2: space, 3: end of the line
    int red;
    int green;
    int blue;
    unsigned int data[24];      // 24 rows of 24 dots, bit 0 is the left one
};

// A field for writing with the pen.
class NK2ShortHandInput : public QWidget
{
    Q_OBJECT
public:
    NK2ShortHandInput(QWidget *parent = 0, const char *name = 0);
    ~NK2ShortHandInput();

signals:
    void getData(T_HandFont &font);

public slots:
    void setColor(QColor &color);
    void setIntervalTime(int time);
    void dealConvertData();

protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void leaveEvent(QEvent *e);

private:
    void initHandData();
    void fillPointToPoint(QPoint p1, QPoint p2);

    int m_intervalTime;
    bool m_writing;
    QColor m_color;
    QTimer *m_pTimer;
    T_HandFont m_font;
    QPointArray m_points;       // the last three points
    QPainter *m_pPainter;
};

#endif
