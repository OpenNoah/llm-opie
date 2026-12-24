/* vlcguifun.cpp: helpers of the dialogs. See vlcguifun.h. */

#include "vlcguifun.h"
#include "vlcpub.h"
#include "vlcdata.h"

/* Blue is the low byte: QColor::rgb() without the alpha. */
int qcolorToInt(QColor c)
{
    return c.red() * 65536 + c.green() * 256 + c.blue();
}

/* An equation as text: "2H2(气体) + O2(气体) = 2H2O(液体)". */
QString zuHeFangChengShi(FANGCHENGSHI* fcs)
{
    QString str = "";
    int i;
    for (i = 0; i < fcs->source_count; i++) {
        if (fcs->i_source[i] != 1)
            str += QString::number(fcs->i_source[i]);
        str += fcs->a_source[i];
        if (i == fcs->source_count - 1)
            str += " = ";
        else
            str += " + ";
    }
    for (i = 0; i < fcs->target_count; i++) {
        if (fcs->i_target[i] != 1)
            str += QString::number(fcs->i_target[i]);
        str += fcs->a_target[i];
        if (i != fcs->target_count - 1)
            str += " + ";
    }
    return str;
}
