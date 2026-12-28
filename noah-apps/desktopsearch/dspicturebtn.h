// desktopsearch (np1501): a button of up to three pictures. np1501/notes/60-system-programs.md
#ifndef DSPICTUREBTN_H
#define DSPICTUREBTN_H

#include <qpushbutton.h>
#include <qimage.h>

class DSPictureBtn : public QPushButton
{
public:
    DSPictureBtn(const QString &normal, const QString &down, const QString &disabled, QWidget *parent = 0);

protected:
    void drawButton(QPainter *);

private:
    QImage m_normal;
    QImage m_disabled;
    QImage m_down;
};

#endif
