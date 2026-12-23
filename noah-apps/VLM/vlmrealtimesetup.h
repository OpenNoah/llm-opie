#ifndef VLMREALTIMESETUP_H
#define VLMREALTIMESETUP_H

#include "nk2dialog.h"

class QLabel;
class QComboBox;
class QPushButton;

/* VLMRealTimeSetup: 实时数据输出设置, which object's live values to output
 * (DATA_OUT: the index into s_obj, or -1 for none). Vendor unit
 * @0x60d210..0x60eb10, vlmrealtimesetup.cpp; moc output separate.
 * 256 B (VLMCanvasView::createExperimentData has it on the stack). */
class VLMRealTimeSetup : public NK2Dialog
{
    Q_OBJECT
public:
    VLMRealTimeSetup(QWidget* parent);
    ~VLMRealTimeSetup();

private slots:
    void procOK();

private:
    QLabel*      m_label1;       /* +236 对运动对象: */
    QLabel*      m_label2;       /* +240 输出实时数据 */
    QComboBox*   m_combo;        /* +244 不输出数据, then the objects */
    QPushButton* m_okButton;     /* +248 */
    QPushButton* m_cancelButton; /* +252 */
};

#endif /* VLMREALTIMESETUP_H */
