#ifndef DMSCONFIGDLG_H
#define DMSCONFIGDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"

class QCheckBox;
class QComboBox;
class QLabel;
class QPushButton;
class QRadioButton;
class QWidget;

class DMSConfigDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSConfigDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSConfigDlg();
    void initUI();
    void setXUnit(int);
    void SetCoord(bool);
    void SetCoordEnable(bool);
    void SetRadian(bool);
    void SetGrid(bool);
    void SetShowCoord(bool);
    bool GetCoord();
    bool GetRadian();
    bool GetGrid();
    bool GetTooth();
    bool GetShowCoord();
    int GetDotNum();
    int GetOBJPresion();
    int getXUnit();
    void SetOBJPresion(int);
    void SetDotNum(int);
    void SetTooth(bool);

public slots:
    void enterBtnClicked();
    void CoordClicked();
    void PIClicked();

public:
    int                     m_212[3];    // not seen in use
    QCheckBox *             m_224;
    QCheckBox *             m_228;
    QCheckBox *             m_232;
    QCheckBox *             m_236;
    QCheckBox *             m_240;
    QRadioButton *          m_244;
    QRadioButton *          m_248;
    QLabel *                m_252;
    QComboBox *             m_256;
    QLabel *                m_260;
    QComboBox *             m_264;
    QComboBox *             m_268;
    QPushButton *           m_272;
    QPushButton *           m_276;
    int                     m_280;    // not seen in use
    bool                    m_284;
    bool                    m_285;
    bool                    m_286;
    bool                    m_287;
    int                     m_288;
    int                     m_292;
    int                     m_296;
    int                     m_300;
};

#endif
