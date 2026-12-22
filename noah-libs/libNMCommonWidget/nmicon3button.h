/*
 * nmicon3button.h: three-state (normal, pressed, disabled) icon button,
 * 184 bytes.
 */
#ifndef NMICON3BUTTON_H
#define NMICON3BUTTON_H

#include <qwidget.h>
#include "nmcommondefs.h"

class QPixmap;
class QPainter;

class NMIcon3Button : public QWidget
{
    Q_OBJECT
public:
    NMIcon3Button(QWidget *parent, E_ButtonFlag flag, const char *name = 0, WFlags f = 0);
    ~NMIcon3Button();

public slots:
    void setEnabled(bool on);
    void changeButtonFlag(E_ButtonFlag flag);

signals:
    void clicked(E_ButtonFlag, E_ButtonClickState);

protected:
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void paintEvent(QPaintEvent *);
    void drawBackground(QPainter &p);

private:
    E_ButtonFlag m_flag;                /* +0x9c */
    int m_state;                        /* +0xa0: 0 normal, 1 pressed, 2 disabled */
    int m_unused1;                      /* +0xa4: 24, never read */
    int m_unused2;                      /* +0xa8: 24, never read */
    QPixmap *m_pix;                     /* +0xac */
    QPixmap *m_pixClk;                  /* +0xb0 */
    QPixmap *m_pixGry;                  /* +0xb4 */
};

#endif
