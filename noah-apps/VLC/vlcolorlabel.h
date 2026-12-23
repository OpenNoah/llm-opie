#ifndef VLCOLORLABEL_H
#define VLCOLORLABEL_H

#include <qlabel.h>
#include <qcolor.h>

class vlColorLabel : public QLabel
{
    Q_OBJECT
public:
    vlColorLabel(QColor color, QWidget *parent = 0, char *name = 0);
    ~vlColorLabel();

    QColor getColor();

protected:
    void paintEvent(QPaintEvent *);
    void mouseReleaseEvent(QMouseEvent *);

public slots:
    void drawNewColor(const QColor &color);

signals:
    void retrnColor(QColor);

private:
    QColor m_color;   /* +228 — the ONLY own member (new(236) = 228+8 ✓) */
};

#endif /* VLCOLORLABEL_H */