// The caret of the formula and the marked part (libAskEdit.so).
#ifndef CARET_H
#define CARET_H

#include <qpoint.h>
#include <qsize.h>
#include <qstring.h>
#include <qcolor.h>

class QPainter;
class InputHandle;

class Caret
{
public:
    Caret(InputHandle *handle);

    long getBlinkRate();
    QPoint getMagicCaretPosition();
    bool isSelectionVisible();
    bool isVisible();
    void moveDot(long dot);
    void setBlinkRate(long rate);
    void setMagicCaretPosition(const QPoint &p);
    void setSelectionVisible(bool b);
    void setVisible(bool b);
    long getHeight();
    void setHeight(long height);
    QPoint getLocation();
    void setLocation(long x, long y);
    QSize getSize();
    void setSize(long width, long height);
    long getWidth();
    void setWidth(long width);
    long getX();
    void setX(long x);
    long getY();
    void setY(long y);
    void setBounds(long x, long y, long width, long height);
    void paint(QPainter &p);
    QString toString();

private:
    bool visible;               // 0
    long blinkRate;             // 4
    bool selectionVisible;      // 8
    QPoint magicCaretPosition;  // 12
    long height;                // 20
    long width;                 // 24
    long x;                     // 28
    long y;                     // 32
    QColor lightColor;          // 36
    QColor darkColor;           // 44
    InputHandle *handle;        // 52
};

#endif
