#ifndef VLMFLASHDATA_H
#define VLMFLASHDATA_H

#include "nk2dialog.h"

class NK2MultiLineEdit;
class QLabel;
class QPaintEvent;
class QPushButton;

/* VLMFlashData: 闪照实验数据, the window with the times and positions that the strobe
 * picture recorded (g_strFlashData) */
class VLMFlashData : public NK2Dialog
{
    Q_OBJECT

public:
    VLMFlashData(QWidget* parent);
    ~VLMFlashData();

    void initUI();
    bool save(const char* name);

protected:
    virtual void paintEvent(QPaintEvent*);

private slots:
    void saveData();

private:
    QLabel* m_pLabel;            /* +236 */
    NK2MultiLineEdit* m_pMemo;   /* +240 */
    QPushButton* m_pbtnSave;     /* +244 */
    QPushButton* m_pbtnOK;       /* +248 */
};

#endif /* VLMFLASHDATA_H */
