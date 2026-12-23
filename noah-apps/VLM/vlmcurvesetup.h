#ifndef VLMCURVESETUP_H
#define VLMCURVESETUP_H

/* VLMCurveSetup: the 变量曲线设置 dialog (vendor unit 0x4eddf0..0x4eeeb0
 * plus its moc unit). A QTabWidget with the 基本属性
 * (VLMBaseAttr) and 关联变量 (VLMRelatedVarb) pages and 确定/取消.
 * 确定 runs both pages' saveData, marks fun_graph[0] in use and
 * accepts.
 *
 * Object layout (256 B; NK2Dialog ends at +236):
 *   +236 the QTabWidget   +248 the VLMBaseAttr page
 *   +240/+244 确定/取消   +252 the VLMRelatedVarb page
 */

#include "nk2dialog.h"

class QTabWidget;
class QPushButton;
class VLMBaseAttr;
class VLMRelatedVarb;

class VLMCurveSetup : public NK2Dialog
{
    Q_OBJECT
public:
    VLMCurveSetup(QWidget* parent);
    ~VLMCurveSetup();

private slots:
    void saveData();

private:
    void initUI();

    QTabWidget*     m_tab;        /* +236 */
    QPushButton*    m_ok;         /* +240 */
    QPushButton*    m_cancel;     /* +244 */
    VLMBaseAttr*    m_baseAttr;   /* +248 */
    VLMRelatedVarb* m_relVarb;    /* +252 */
};

#endif /* VLMCURVESETUP_H */
