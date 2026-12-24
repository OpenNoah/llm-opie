#ifndef VLCOLORDIALOG_H
#define VLCOLORDIALOG_H

#include "nk2dialog.h"

#include <qcolor.h>
#include <qframe.h>

class QLabel;
class QPushButton;
class QMouseEvent;

class ColorPanelButton : public QFrame
{
    Q_OBJECT
public:

    ColorPanelButton(const QColor &color, int x, int y, QWidget *parent,
                     const char *name, bool active);
    ~ColorPanelButton();

    /* m_active = b; setFrameStyle(active ? 50: 0) */
    void setActive(bool b);

protected:
    void paintEvent(QPaintEvent *);
    void enterEvent(QEvent *);
    void leaveEvent(QEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *); /* emit selected */

signals:

    void selected(const QColor &color);

private:
    QColor m_color;
    unsigned int m_active : 1;
};

/* Nobody calls it. */
class vlColorDialog : public NK2Dialog
{
    Q_OBJECT
public:

    vlColorDialog(QColor color, QWidget *parent = 0, char *name = 0);
    vlColorDialog(QWidget *parent, char *name);   /* uncalled in VLP */
    ~vlColorDialog();

    QColor getColor();

protected:
    void mouseReleaseEvent(QMouseEvent *);

public slots:
    /* the grid buttons' selected → the preview's setBackgroundColor (the connect: "selected(const
     * QColor&)" → "showChoiceColor(const QColor&)" — addColor ). */
    void showChoiceColor(const QColor &color);
    /* emit selected(preview bg_col) + accept (the OK button's released + the QAccel's Key_Enter). */
    void clickOk();

signals:
    /* The moc signature string = 'selected(const QColor&)' — the SAME signal signature as
     * ColorPanelButton's + vlColorLabel's dialog connect (the family's shared "2selected (const
     * QColor &)" string). */
    void selected(const QColor &color);

private:

    void addColor(const int *rgb, int x, int y);

    QLabel      *m_preview;       /* +236 — the colour preview swatch */
    QPushButton *m_okButton;      /* +240 — tr("确定") */
    QPushButton *m_cancelButton;  /* +244 — tr("取消") */
};

#endif /* VLCOLORDIALOG_H */