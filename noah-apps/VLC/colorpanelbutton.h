#ifndef COLORPANELBUTTON_H
#define COLORPANELBUTTON_H

#include <qframe.h>
#include <qcolor.h>

class ColorPanelButton : public QFrame
{
    Q_OBJECT
public:
    ColorPanelButton(const QColor &color, int x, int y, QWidget *parent,
                     const char *name, bool active);
    ~ColorPanelButton();

    void setActive(bool b);

protected:
    void paintEvent(QPaintEvent *);
    void enterEvent(QEvent *);
    void leaveEvent(QEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);

signals:
    void selected(const QColor &color);

private:
    QColor m_color;   /* +188 — the invalid QColor() default, then the ctor's
                       * operator= (the [188]=0/[192]=RGB_INVALID words —
                       * qcolor.h:46 — same pattern as vlColorLabel) */
    unsigned int m_active : 1;
};

#endif /* COLORPANELBUTTON_H */