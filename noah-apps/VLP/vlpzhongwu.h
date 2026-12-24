#ifndef VLPZHONGWU_H
#define VLPZHONGWU_H

/* vlpZhongWu: 选择重物, a picture of the three things a pulley can lift. 240 bytes. */

#include "nk2dialog.h"
#include "nk2pub.h"
#include "vlppulleygroup.h"

class vlpZhongWu : public NK2Dialog
{
    Q_OBJECT
public:
    vlpZhongWu(QWidget* parent = 0, const char* name = 0);
    ~vlpZhongWu();

    PULLEY_HEAVY_TYPE getChoice();

protected:
    void mousePressEvent(QMouseEvent* e);

private:
    PULLEY_HEAVY_TYPE m_choice;     /* +236 */
};

#endif /* VLPZHONGWU_H */
