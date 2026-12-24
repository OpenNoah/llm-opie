#ifndef DMSDIALOG_H
#define DMSDIALOG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qlineedit.h>
#include <qstring.h>

class QComboBox;
class QEvent;
class QGroupBox;
class QKeyEvent;
class QLabel;
class QObject;
class QPushButton;
class QWidget;

class DMSDialog : public NMQDialog
{
    Q_OBJECT
public:
    DMSDialog(int, QWidget *parent = 0, const char *name = 0);
    DMSDialog(int, QWidget *, const char *, unsigned int, bool);
    virtual ~DMSDialog();
    virtual void keyPressEvent(QKeyEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    void InitWidget(int);
    void PointInitUI();
    void FuncInitUI();
    void DiedaiInitUI();
    void initUI();
    void InitFuhao(int, int);
    void AddVar();
    QString getValueName();
    QString getValueVal();
    void InsertString(QString, bool);
    void SetValue(double, double);
    void SetNumValue(int);
    void setLeftValue(double);
    double getLeftValue();
    void setRightValue(double);
    double getRightValue();
    int getNumValue();
    void SetCoordFunc(bool);
    void ShowFuncEdit(int);
    void VarinitUI();
    void RedirectXBtn(QString);
    QString getCoordFunc();
    void SetVarNameEdit(bool);
    bool getLeftSegment();
    bool getRightSegment();
    void setRightSegment(bool);
    void setLeftSegment(bool);
    void SetSegment(bool, bool);
    void setLabelName(QString);
    void setLabelText(QString);
    // inline in the vendor's header, name ours
    QString valueText() { return m_388; }
    void setValueText(QString text) { m_216->setText(text); }
    void setNameText(QString text) { m_220->setText(text); }
    void setValue(const QString &text) { setValueText(text); }
    void setName(const QString &text) { setNameText(text); }

public slots:
    void enterBtnClicked();
    void InputFunction(int);
    void InputProgram(int);
    void InputShuzhi(int);
    void ChangeShowFuncEdit();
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

public:
    QGroupBox *             m_212;
    QLineEdit *             m_216;
    QLineEdit *             m_220;
    QLabel *                m_224;
    QLabel *                m_228;
    QLabel *                m_232;
    QComboBox *             m_236;
    QLabel *                m_240;
    QComboBox *             m_244;
    QLabel *                m_248;
    QComboBox *             m_252;
    QGroupBox *             m_256;
    QLabel *                m_260;
    QComboBox *             m_264;
    QLineEdit *             m_268;
    QLabel *                m_272;
    QComboBox *             m_276;
    QLineEdit *             m_280;
    QLabel *                m_284;
    QLineEdit *             m_288;
    QPushButton *           m_292;
    QPushButton *           m_296;
    QPushButton *           m_300;
    QPushButton *           m_304;
    QPushButton *           m_308;
    QPushButton *           m_312;
    QPushButton *           m_316;
    QPushButton *           m_320;
    QPushButton *           m_324;
    QPushButton *           m_328;
    QPushButton *           m_332;
    QPushButton *           m_336;
    QPushButton *           m_340;
    QPushButton *           m_344;
    QPushButton *           m_348;
    QPushButton *           m_352;
    QPushButton *           m_356;
    QPushButton *           m_360;
    QPushButton *           m_364;
    QPushButton *           m_368;
    QPushButton *           m_372;
    QPushButton *           m_376;
    QPushButton *           m_380;
    QString                 m_384;
    QString                 m_388;
    QString                 m_392;
    QString                 m_396;
    int                     m_400;
    int                     m_404;
    int                     m_408;
    int                     m_412;
    int                     m_416;
    bool                    m_420;
    int                     m_424;
    QString                 m_428;
};

#endif
