#ifndef VLCCURVESETUP_H
#define VLCCURVESETUP_H

/* VLCCurveSetup: the 变量曲线设置 dialog. A QTabWidget with the 基本属性
 * (VLCBaseAttr) and 关联变量 (VLCRelatedVarb) pages and 确定/取消.
 * 确定 runs both pages' saveData, marks fun_graph[0] in use and
 * accepts.
 *
 * Object layout (256 B; NK2Dialog ends at +236):
 *   +236 the QTabWidget   +248 the VLCBaseAttr page
 *   +240/+244 确定/取消   +252 the VLCRelatedVarb page
 */

#include "nk2dialog.h"
#include "vlcpub.h"

class QTabWidget;
class QPushButton;
class VLCBaseAttr;
class VLCRelatedVarb;

class VLCCurveSetup : public NK2Dialog
{
    Q_OBJECT
public:
    VLCCurveSetup(QWidget* parent);
    ~VLCCurveSetup();

private slots:
    void saveData();

private:
    void initUI();

    QTabWidget*     m_tab;        /* +236 */
    QPushButton*    m_ok;         /* +240 */
    QPushButton*    m_cancel;     /* +244 */
    VLCBaseAttr*    m_baseAttr;   /* +248 */
    VLCRelatedVarb* m_relVarb;    /* +252 */
};

#endif /* VLCCURVESETUP_H */
