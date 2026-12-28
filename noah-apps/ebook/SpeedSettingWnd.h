/*
 * SpeedSettingWnd.h: SpeedSettingWnd, the speed of reading as a window. Created, but never shown:
 * CSettingWnd took its place.
 *
 * Reconstructed from the vendor binary (244 bytes); member names are ours.
 */
#ifndef SPEEDSETTINGWND_H
#define SPEEDSETTINGWND_H

#include "AbstractWnd.h"
#include "ReadOperationWnd.h"

class QButtonGroup;
class QLabel;
class QRadioButton;
class QSlider;
class QVBoxLayout;

class SpeedSettingWnd : public AbstractWnd
{
    Q_OBJECT
public:
    SpeedSettingWnd(QWidget *parent = 0);
    ~SpeedSettingWnd();
    E_WndFlag Flag();
    int Activate();
    int Unactivate();
    void SetSpeed(T_Speed speed);
    int SetReadCfg(T_ReadCfg *cfg);

public slots:
    void procOk();
    void procBack();
    void SliderEveryTime(int value);
    void SliderEveryMin(int value);
    void switchRadioTime();
    void switchRadioMin();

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
    UINT32 m_words;
    UINT32 m_speed;
    T_ReadCfg *m_cfg;
    QSlider *m_pSliderEveryTime;
    QSlider *m_pSliderEveryMin;
    QRadioButton *m_rbMin;
    QRadioButton *m_rbTime;
    QLabel *m_lblTime;
    QLabel *m_lblMin;
    NMQPushButton *m_btnOK;
    NMQPushButton *m_btnCancel;
};

#endif
