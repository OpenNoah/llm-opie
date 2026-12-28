/*
 * ReadModeSettingWnd.h: ReadModeSettingWnd, the way of reading as a window. Created, but never shown:
 * CSettingWnd took its place.
 *
 * Reconstructed from the vendor binary (244 bytes); member names are ours.
 */
#ifndef READMODESETTINGWND_H
#define READMODESETTINGWND_H

#include "AbstractWnd.h"
#include "commonfuncs.h"

class QButtonGroup;
class QLabel;
class QRadioButton;
class QSlider;
class QVBoxLayout;

class ReadModeSettingWnd : public AbstractWnd
{
    Q_OBJECT
public:
    ReadModeSettingWnd(QWidget *parent = 0);
    ~ReadModeSettingWnd();
    E_WndFlag Flag();
    int Activate();
    int Unactivate();
    int SetReadCfg(T_ReadCfg *cfg);

public slots:
    void procOk();
    void procBack();
    void SelectMode(int mode);

protected:
    int InitConstructData();
    int FreeConstructData();
    void ReturnFileOperationWnd();
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e)
    {
        procBack();
        e->accept();
    }

private:
    E_ReadMode m_mode;
    QButtonGroup *m_group;
    QRadioButton *m_common;
    QRadioButton *m_scroll;
    QRadioButton *m_jump;
    QRadioButton *m_openCurtain;
    QRadioButton *m_closeCurtain;
    QVBoxLayout *m_layout;
    NMQPushButton *m_btnOK;
    NMQPushButton *m_btnCancel;
    T_ReadCfg *m_cfg;
};

#endif
