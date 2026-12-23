#ifndef DMSGRAPHICWIZARD_H
#define DMSGRAPHICWIZARD_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <string.h>

#include "nmqdialog.h"

class DMSStatSpinBox;
class QButtonGroup;
class QCheckBox;
class QFrame;
class QLabel;
class QLineEdit;
class QPushButton;
class QRadioButton;
class QWidget;
class QWidgetStack;

class DMSGraphicWizard : public NMQDialog
{
    Q_OBJECT
public:
#ifndef __mips__
    // The vendor's constructor leaves members unset that are read later. They are 0 here.
    static void *operator new(size_t size) { return memset(::operator new(size), 0, size); }
#endif
    DMSGraphicWizard(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSGraphicWizard();

public:
    void PageChange(int);
    double getTeamStart();
    double getTeamStep();
    void setDataInfo(int, int);
    int getTeamNum();
    int getDrawType();
    int getDataType();
    bool getAxesParameter();

public slots:
    virtual void ShowNext();
    virtual void ShowPre();
    void AutoTeam(int);

protected slots:
    virtual void languageChange();

public:
    int                     m_212;    // not seen in use
    QPushButton *           m_216;
    QPushButton *           m_220;
    QFrame *                m_224;
    QWidgetStack *          m_228;
    QWidget *               m_232;
    QButtonGroup *          m_236;
    QButtonGroup *          m_240;
    QRadioButton *          m_244;
    QRadioButton *          m_248;
    QRadioButton *          m_252;
    QLabel *                m_256;
    QWidget *               m_260;
    QButtonGroup *          m_264;
    DMSStatSpinBox *        m_268;
    QLabel *                m_272;
    QLabel *                m_276;
    QLabel *                m_280;
    QLineEdit *             m_284;
    QLineEdit *             m_288;
    QCheckBox *             m_292;
    QCheckBox *             m_296;
    QWidget *               m_300;
    QButtonGroup *          m_304;
    int                     m_308;    // not seen in use
    QLabel *                m_312;
    QLabel *                m_316;
    QLabel *                m_320;
    QRadioButton *          m_324;
    QRadioButton *          m_328;
    QRadioButton *          m_332;
    int                     m_336;    // not seen in use
    QWidget *               m_340;
    QButtonGroup *          m_344;
    QLabel *                m_348;
    int                     m_352;
    int                     m_356;
    int                     m_360;
    int                     m_364;
};

#endif
