#ifndef DMSFUNCTIONCONICDLG_H
#define DMSFUNCTIONCONICDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qlineedit.h>
#include <qstring.h>

class QComboBox;
class QEvent;
class QLabel;
class QObject;
class QPushButton;
class QWidget;

class DMSFunctionConicDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSFunctionConicDlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSFunctionConicDlg();
    virtual bool eventFilter(QObject *, QEvent *);
    void iniUI();
    void InitFuhao();
    void AddVar();
    // inline in the vendor's header, name ours
    void setFunction(QString str) { m_212 = str; m_228->setText(m_212); }
    void setInput(QString str) { m_228->setText(str); }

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
    void enterFuhaoyClicked();
    void enterBtnClicked();
    void InputShuzhi(int);

public:
    QString                 m_212;
    QPushButton *           m_216;
    QPushButton *           m_220;
    QLabel *                m_224;
    QLineEdit *             m_228;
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
    QPushButton *           m_308;
    QPushButton *           m_312;
    QLabel *                m_316;
    QLabel *                m_320;
    QLineEdit *             m_324;
    QComboBox *             m_328;
};

#endif
