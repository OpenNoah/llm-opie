/* vlmvarbcurve.cpp -- VLMVarbCurve, the variable-curve plot (vendor unit
 * @0x4eeeb0..0x4f21f0). Partial: preparInit, which the main window calls
 * before each run; the class itself (VLE's VLEVarbCurve with double
 * scales and without the recording slots) comes with the curve windows. */

#include "vlmvarbcurve.h"
#include "vlmkernel.h"
#include <qapplication.h>

/* (@0x62a3fc, the moc unit) The moc tr, until the class is written. */
QString VLMVarbCurve::tr(const char* s)
{
    return qApp->translate("VLMVarbCurve", s, 0);
}

/* (@0x4efa2c) The five curves' start values: for each of fun_graph[0]'s
 * five x/y variable names other than 数值0, the variable's value now (0
 * when unknown or 数值0); a curve with both names 数值0 is left alone. */
void VLMVarbCurve::preparInit()
{
    for (int k = 0; k < 5; k++) {
        if (fun_graph[0].s288[k] == tr("\xca\xfd\xd6\xb5\x30")
            && fun_graph[0].s308[k] == tr("\xca\xfd\xd6\xb5\x30"))
            continue;
        int n;
        if (!(fun_graph[0].s288[k] == tr("\xca\xfd\xd6\xb5\x30"))) {
            QString name = fun_graph[0].s288[k];
            for (n = 0; n < myallbl.num; n++) {
                if (myallbl.b[n].name == "")
                    break;
                if (myallbl.b[n].name == name)
                    goto x_found;
            }
            n = -1;
        x_found:
            ;
            if (n != -1)
                fun_graph[0].d104[k] = myallbl.b[n].value.toDouble();
            else
                fun_graph[0].d104[k] = 0;
        } else
            fun_graph[0].d104[k] = 0;
        if (!(fun_graph[0].s308[k] == tr("\xca\xfd\xd6\xb5\x30"))) {
            QString name = fun_graph[0].s308[k];
            for (n = 0; n < myallbl.num; n++) {
                if (myallbl.b[n].name == "")
                    break;
                if (myallbl.b[n].name == name)
                    goto y_found;
            }
            n = -1;
        y_found:
            ;
            if (n != -1) {
                fun_graph[0].d208[k] = myallbl.b[n].value.toDouble();
                continue;
            }
        }
        fun_graph[0].d208[k] = 0;
    }
}
