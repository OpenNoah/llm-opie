#ifndef DMSGUGANFRM_H
#define DMSGUGANFRM_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qframe.h>

class QComboBox;
class QGroupBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QWidget;
class QWidgetStack;

class DMSGuganFrm : public QFrame
{
    Q_OBJECT
public:
    DMSGuganFrm(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSGuganFrm();
    void setMinIndex(double);
    void setMaxIndex(double);
    void setCurValIndex(double);
    void setStepIndex(double);
    double getMinIndex();
    double getMaxIndex();
    double getStepIndex();
    double getCurValIndex();
    void InitUI();
    void SetRoom(double, double, double);
    void SetStep(double);
    void SetStepCurrentItem(double);
    double getMin();
    double getMax();
    double getStep();
    double getCurValue();
    int getMoveMode();
    void SetMoveMode(int);

private slots:
    void SetZoomClicked(int);
    void SetRoomClicked(int);
    void SetRoom2Clicked(int);
    void SetCurValClicked(int);
    void SetStepClicked(int);
    void SetMoveClicked(int);
    void InitRoom(bool);

signals:
    void roomclicked(double, double, double, double, int, int);

public:
    QLabel *                m_188;
    QComboBox *             m_192;
    QGroupBox *             m_196;
    QLabel *                m_200;
    QComboBox *             m_204;
    QLabel *                m_208;
    QComboBox *             m_212;
    QLabel *                m_216;
    QComboBox *             m_220;
    QLabel *                m_224;
    QComboBox *             m_228;
    QLabel *                m_232;
    QComboBox *             m_236;
    int                     m_240;
    int                     m_244;
    int                     m_248;
    int                     m_252;
    double                  m_256;
    double                  m_264;
    double                  m_272;
    double                  m_280;
    double                  m_288;
    double                  m_296;
    int                     m_304;
    int                     m_308;    // not seen in use
};

class DMSCircleGuganFrm : public QFrame
{
    Q_OBJECT
public:
    DMSCircleGuganFrm(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSCircleGuganFrm();
    void InitUI();
    void SetRoom(double, double, double);
    double getMin();
    double getMax();
    double getStep();
    double getCurValue();
    void SendGuganClicked();
    int getMoveMode();
    int getShowMode();
    void SetStep(double);
    void SetStepCurrentItem(double);
    void SetShowMode(int);
    void SetMoveMode(int);

private slots:
    void SetRoomClicked(int);
    void SetRoom2Clicked(int);
    void SetCurValClicked(int);
    void SetStepClicked(int);
    void SetMoveClicked(int);
    void InitRoom(bool);

signals:
    void roomclicked(double, double, double, double, int, int);

public:
    QGroupBox *             m_188;
    QLabel *                m_192;
    QComboBox *             m_196;
    QLabel *                m_200;
    QComboBox *             m_204;
    QLabel *                m_208;
    QComboBox *             m_212;
    QLabel *                m_216;
    QComboBox *             m_220;
    QLabel *                m_224;
    QComboBox *             m_228;
    QLabel *                m_232;
    QComboBox *             m_236;
    int                     m_240;    // not seen in use
    int                     m_244;
    int                     m_248;
    int                     m_252;
    int                     m_256;    // not seen in use
    int                     m_260;    // not seen in use
    double                  m_264;
    double                  m_272;
    double                  m_280;
    double                  m_288;
    double                  m_296;
    int                     m_304;
    int                     m_308;
};

class DMSGuganSetDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSGuganSetDlg(int, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSGuganSetDlg();
    void setMinIndex(double);
    void setMaxIndex(double);
    void setCurValIndex(double);
    void setStepIndex(double);
    double getMinIndex();
    double getMaxIndex();
    double getStepIndex();
    double getCurValIndex();
    void SetRoom(double, double, double);
    double getIntervalMinX();
    double getIntervalMaxX();
    double getStep();
    double getCurValue();
    void SetStep(double);
    int getSizeIndex();
    int getMoveIndex();
    int getMoveMode();
    int getShowMode();
    void setSizeIndex(int);
    void setMoveIndex(int);
    void SetShowMode(int);
    void SetMoveMode(int);

public slots:
    void enterBtnClicked();

public:
    QGroupBox *             m_212;
    DMSGuganFrm *           m_216;
    DMSCircleGuganFrm *     m_220;
    QPushButton *           m_224;
    QPushButton *           m_228;
    QWidgetStack *          m_232;
    int                     m_236;
};

#endif
