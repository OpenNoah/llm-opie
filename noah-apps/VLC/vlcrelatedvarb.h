#ifndef VLCRELATEDVARB_H
#define VLCRELATEDVARB_H

/* VLCRelatedVarb: the 关联变量 page of VLCCurveSetup. For each of the
 * five curves in fun_graph[0] it has a "曲线N:" label, a colour
 * label and X/Y variable combo boxes (数值0 plus every myallbl name).
 * Only rows 0..2 are placed; rows 3 and 4 are created but hidden.
 *
 * Object layout (280 B; QWidget ends at +156), five-entry arrays:
 *   +156 the 曲线N: labels    +216 the colour labels
 *   +176 the " X:" labels     +236 the X combo boxes
 *   +196 the " Y:" labels     +256 the Y combo boxes
 *   +276 a pointer that initUI clears and the destructor deletes
 */

#include <qwidget.h>
#include "vlcpub.h"

class QLabel;
class QComboBox;
class vlColorLabel;

class VLCRelatedVarb : public QWidget
{
    Q_OBJECT
public:
    VLCRelatedVarb(QWidget* parent);
    ~VLCRelatedVarb();

    bool saveData();

private:
    void initUI();

    QLabel*       m_curveLabel[5];   /* +156 */
    QLabel*       m_xLabel[5];       /* +176 */
    QLabel*       m_yLabel[5];       /* +196 */
    vlColorLabel* m_color[5];        /* +216 */
    QComboBox*    m_xCombo[5];       /* +236 */
    QComboBox*    m_yCombo[5];       /* +256 */
    QWidget*      m_unused;          /* +276 */
};

#endif /* VLCRELATEDVARB_H */
