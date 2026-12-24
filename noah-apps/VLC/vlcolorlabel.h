#ifndef VLCOLORLABEL_H
#define VLCOLORLABEL_H

#include <qlabel.h>
#include <qcolor.h>
#include "nk2pub.h"

class vlColorLabel : public QLabel
{
    Q_OBJECT
public:
    vlColorLabel(QColor color, QWidget *parent = 0, char *name = 0);
    vlColorLabel(QWidget *parent = 0, char *name = 0);
    ~vlColorLabel();

    void setColor(QColor color);

    QColor getColor();

protected:
    void paintEvent(QPaintEvent *);
    void mouseReleaseEvent(QMouseEvent *);

public slots:
    void drawNewColor(const QColor &color);

signals:
    void retrnColor(QColor);

private:
    QColor m_color;
};

#endif /* VLCOLORLABEL_H */