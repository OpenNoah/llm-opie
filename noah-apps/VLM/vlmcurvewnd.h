#ifndef VLMCURVEWND_H
#define VLMCURVEWND_H

#include <qwidget.h>

/* VLMCurveWnd: the 变量曲线 window, a QWidget (180 B: the operator new
 * size in VLMMainWindow::procDatumCurve). Skeleton: only the members other units use so far; the
 * class is reconstructed in vlmcurvewnd.cpp. */

class VLMVarbCurve;

class VLMCurveWnd : public QWidget
{
public:
    VLMCurveWnd(QWidget* parent = 0, const char* name = 0);
    ~VLMCurveWnd();

    char          m_reserved156[168 - 156];   /* layout pending */
    VLMVarbCurve* m_curve;                    /* +168 */
    char          m_reserved172[180 - 172];
};

#endif /* VLMCURVEWND_H */
