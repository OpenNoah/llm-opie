#ifndef NK2COLORSELECTOR_H
#define NK2COLORSELECTOR_H

#include <qwidget.h>

// One colour of the field.
class NK2MyWidget : public QWidget
{
    Q_OBJECT
public:
    NK2MyWidget(QColor &color, QWidget *parent = 0, const char *name = 0);
    ~NK2MyWidget();

signals:
    void setColor(QColor &color);

protected:
    void mousePressEvent(QMouseEvent *e);
};

// The field of the 16 colours.
class NK2ColorSelector : public QWidget
{
    Q_OBJECT
public:
    NK2ColorSelector(QWidget *parent = 0, const char *name = 0);
    ~NK2ColorSelector();

signals:
    void setColor(QColor &color);

public slots:
    void setBackColor(QColor &color);
};

#endif
