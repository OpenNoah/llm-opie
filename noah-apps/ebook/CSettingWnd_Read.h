/*
 * CSettingWnd_Read.h: CSettingWnd_Read, the page of CSettingWnd for the way and speed of reading.
 *
 * Reconstructed from the vendor binary (212 bytes); member names are ours.
 */
#ifndef CSETTINGWND_READ_H
#define CSETTINGWND_READ_H

#include <qwidget.h>
#include "commonfuncs.h"

class QButtonGroup;
class QRadioButton;
class QSlider;

class CSettingWnd_Read : public QWidget
{
    Q_OBJECT
public:
    CSettingWnd_Read(QWidget *parent, T_ReadCfg &cfg);
    ~CSettingWnd_Read();

private slots:
    void btngReadModeClicked(int mode);
    void sdReadSpeed_EveryMinValueChanged(int value);
    void sdReadSpeed_EveryTimeValueChanged(int value);

private:
    friend class CSettingWnd;
    E_ReadMode m_mode;
    int m_words;
    int m_speed;
    QButtonGroup *btngReadMode;
    QRadioButton *m_common;
    QRadioButton *m_scroll;
    QRadioButton *m_jump;
    QRadioButton *m_openCurtain;
    QRadioButton *m_closeCurtain;
    QButtonGroup *btngReadSpeed;
    QSlider *sdReadSpeed_EveryTime;     /* hidden, as its button */
    QSlider *sdReadSpeed_EveryMin;
    QRadioButton *m_everyMin;
    QRadioButton *m_everyTime;
};

#endif
