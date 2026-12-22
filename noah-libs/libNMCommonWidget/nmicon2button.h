/*
 * nmicon2button.h: two-state (toggle) icon button, 180 bytes.
 */
#ifndef NMICON2BUTTON_H
#define NMICON2BUTTON_H

#include <qwidget.h>
#include "nmcommondefs.h"

class QPixmap;
class QPainter;

class NMIcon2Button : public QWidget
{
    Q_OBJECT
public:
    NMIcon2Button(QWidget *parent, E_ButtonFlag flag, const char *name = 0, WFlags f = 0);
    ~NMIcon2Button();
    int CurrentState();

signals:
    void clicked(E_ButtonFlag, E_ButtonClickState);

protected:
    void mouseReleaseEvent(QMouseEvent *);
    void paintEvent(QPaintEvent *);
    void drawBackground(QPainter &p);

private:
    E_ButtonFlag m_flag;                /* +0x9c */
    int m_state;                        /* +0xa0: 0 normal, 1 clicked */
    int m_unused1;                      /* +0xa4: 24, never read */
    int m_unused2;                      /* +0xa8: 24, never read */
    QPixmap *m_pix;                     /* +0xac */
    QPixmap *m_pixClk;                  /* +0xb0 */
};

#endif
