#ifndef VLPCHOICEHUALUN_H
#define VLPCHOICEHUALUN_H

/* vlpChoiceHuaLun: a picture to choose one or two pulleys in, fixed or movable
 * ones. 244 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"

/* The enumerators' names are ours. */
enum HUALUN_TYPE
{
    HT_DONG = 0,    /* 动滑轮, movable */
    HT_DING         /* 定滑轮, fixed */
};

class vlpChoiceHuaLun : public NK2Dialog
{
    Q_OBJECT
public:
    vlpChoiceHuaLun(HUALUN_TYPE type, QWidget* parent = 0, const char* name = 0);
    ~vlpChoiceHuaLun();

    int getChoice();

protected:
    void mousePressEvent(QMouseEvent* e);

private:
    HUALUN_TYPE m_type;     /* +236 */
    int         m_iChoice;  /* +240 how many, or -1 */
};

#endif /* VLPCHOICEHUALUN_H */
