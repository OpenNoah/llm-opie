#ifndef DMSINTEGRALDLG_H
#define DMSINTEGRALDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qcombobox.h>
#include <qlineedit.h>
#include <qstring.h>

class QComboBox;
class QEvent;
class QLabel;
class QObject;
class QPushButton;
class QWidget;

class DMSIntegralDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSIntegralDlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSIntegralDlg();
    virtual bool eventFilter(QObject *, QEvent *);
    void iniUI();
    void InitFuhao();
    void AddVar();
    // inline in the vendor's header, names ours
    void setFunction(QString str) { m_308 = str; m_224->setText(m_308); }
    void setInput(QString str) { m_224->setText(str); }
    void setMethod(int method) { m_384 = method; m_348->setCurrentItem(m_384); }
    void setLowerLimit(QString str) { m_364->setText(str); }
    void setUpperLimit(QString str) { m_372->setText(str); }
    void setPrecision(QString str) { m_380->setText(str); }

public slots:
    void enterFuhao0Clicked();
    void enterFuhao1Clicked();
    void enterFuhao2Clicked();
    void enterFuhao3Clicked();
    void enterFuhao4Clicked();
    void enterFuhao5Clicked();
    void enterFuhao6Clicked();
    void enterFuhao7Clicked();
    void enterFuhao8Clicked();
    void enterFuhao9Clicked();
    void enterFuhaoxClicked();
    void enterFuhaodotClicked();
    void enterFuhaoaddClicked();
    void enterFuhaodecClicked();
    void enterFuhaomulClicked();
    void enterFuhaodivClicked();
    void enterFuhaocfClicked();
    void enterFuhaolkClicked();
    void enterFuhaorkClicked();
    void enterFuhaodelClicked();
    void enterBtnClicked();
    void InputFunction(int);
    void InputShuzhi(int);
    int isInputSuitable();
    void InputMethord(int);

public:
    QPushButton *           m_212;
    QPushButton *           m_216;
    int                     m_220;    // not seen in use
    QLineEdit *             m_224;
    QPushButton *           m_228;
    QPushButton *           m_232;
    QPushButton *           m_236;
    QPushButton *           m_240;
    QPushButton *           m_244;
    QPushButton *           m_248;
    QPushButton *           m_252;
    QPushButton *           m_256;
    QPushButton *           m_260;
    QPushButton *           m_264;
    QPushButton *           m_268;
    QPushButton *           m_272;
    QPushButton *           m_276;
    QPushButton *           m_280;
    QPushButton *           m_284;
    QPushButton *           m_288;
    QPushButton *           m_292;
    QPushButton *           m_296;
    QPushButton *           m_300;
    QPushButton *           m_304;
    QString                 m_308;
    QLineEdit *             m_312;
    QString                 m_316;
    QString                 m_320;
    QString                 m_324;
    QLabel *                m_328;
    QComboBox *             m_332;
    QLabel *                m_336;
    QLabel *                m_340;
    QLabel *                m_344;
    QComboBox *             m_348;
    QLineEdit *             m_352;
    QComboBox *             m_356;
    QLabel *                m_360;
    QLineEdit *             m_364;
    QLabel *                m_368;
    QLineEdit *             m_372;
    QLabel *                m_376;
    QLineEdit *             m_380;
    int                     m_384;
};

#endif
