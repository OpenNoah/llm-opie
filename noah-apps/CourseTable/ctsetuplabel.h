/*
 * ctsetuplabel.h: CTSetupLabel, a lesson as a label of its own. Not used (vendor): the window
 * draws the lessons itself.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef CTSETUPLABEL_H
#define CTSETUPLABEL_H

#include <qlabel.h>
#include "ctpublic.h"

class CTSetupLabel : public QLabel
{
    Q_OBJECT
public:
    CTSetupLabel(UINT32 index, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~CTSetupLabel();

signals:
    void getFocus(UINT32);
    void mouseDoubleClicked(UINT32);
    void keyPressed(UINT32, QKeyEvent *);

protected:
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mouseDoubleClickEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    void initUI();

    UINT32 m_index;                         /* +228 */
    int m_focus;                            /* +232 */
};

#endif
