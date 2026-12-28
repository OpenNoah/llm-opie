// desktopsearch (np1501): a flat button, a blue underlined text or a black one. np1501/notes/60-system-programs.md
#ifndef DSCHARACTORBTN_H
#define DSCHARACTORBTN_H

#include <qpushbutton.h>

enum t_dsBtnStyle { DS_BTN_LINK, DS_BTN_TEXT };

class DSCharactorBtn : public QPushButton
{
public:
    DSCharactorBtn(t_dsBtnStyle style, const QString &text, QWidget *parent = 0, const char *name = 0);
    ~DSCharactorBtn();
    void setStyle(t_dsBtnStyle style);

protected:
    void drawButton(QPainter *);

private:
    t_dsBtnStyle m_style;
};

#endif
