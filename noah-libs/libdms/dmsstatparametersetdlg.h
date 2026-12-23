#ifndef DMSSTATPARAMETERSETDLG_H
#define DMSSTATPARAMETERSETDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include "nmqdialog.h"
#include <qframe.h>
#include <qlist.h>
#include <qstring.h>

class DMSStatPermDlg;
class DMSStatPowerRegressionDlg;
class DMSStatSpinBox;
class DMSStatWeightedAverageDlg;
class DMSStatlogarithmRegressionDlg;
class QCheckBox;
class QCloseEvent;
class QComboBox;
class QEvent;
class QGridLayout;
class QLabel;
class QLineEdit;
class QObject;
class QPushButton;
class QWidget;
class QWidgetStack;

class DMSStatBinomialDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatBinomialDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatBinomialDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    DMSStatSpinBox *        m_196;
    QLineEdit *             m_200;
    QLabel *                m_204;
    QLabel *                m_208;
    QLineEdit *             m_212;
    QLineEdit *             m_216;
};

class DMSStatBoxWhiskerDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatBoxWhiskerDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatBoxWhiskerDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    DMSStatSpinBox *        m_196;
    QLineEdit *             m_200;
};

class DMSStatCollectivityDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatCollectivityDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatCollectivityDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    QComboBox *             m_196;
    DMSStatSpinBox *        m_200;
    DMSStatSpinBox *        m_204;
    QLineEdit *             m_208;
    QLineEdit *             m_212;
};

class DMSStatCombDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatCombDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatCombDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    QComboBox *             m_196;
    DMSStatSpinBox *        m_200;
    DMSStatSpinBox *        m_204;
    QLineEdit *             m_208;
    QLineEdit *             m_212;
};

class DMSStatCorrelationDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatCorrelationDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatCorrelationDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    QComboBox *             m_196;
    DMSStatSpinBox *        m_200;
    DMSStatSpinBox *        m_204;
    QLineEdit *             m_208;
    QLineEdit *             m_212;
    QCheckBox *             m_216;
};

class DMSStatCovarianceDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatCovarianceDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatCovarianceDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    QComboBox *             m_196;
    DMSStatSpinBox *        m_200;
    DMSStatSpinBox *        m_204;
    QLineEdit *             m_208;
    QLineEdit *             m_212;
};

class DMSStatDispersePointDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatDispersePointDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatDispersePointDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QLabel *                m_192;
    QComboBox *             m_196;
    QComboBox *             m_200;
    QComboBox *             m_204;
    DMSStatSpinBox *        m_208;
    DMSStatSpinBox *        m_212;
    QLineEdit *             m_216;
    QLineEdit *             m_220;
    QCheckBox *             m_224;
};

class DMSStatExpectationDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatExpectationDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatExpectationDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    QComboBox *             m_196;
    DMSStatSpinBox *        m_200;
    DMSStatSpinBox *        m_204;
    QLineEdit *             m_208;
    QLineEdit *             m_212;
};

class DMSStatExplainDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatExplainDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatExplainDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QLabel *                m_192;
};

class DMSStatExponentRegressionDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatExponentRegressionDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatExponentRegressionDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QCheckBox *             m_192;
    QComboBox *             m_196;
    QComboBox *             m_200;
    DMSStatSpinBox *        m_204;
    DMSStatSpinBox *        m_208;
    QLineEdit *             m_212;
    QLineEdit *             m_216;
};

class DMSStatLinearRegressionDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatLinearRegressionDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatLinearRegressionDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QCheckBox *             m_192;
    QComboBox *             m_196;
    QComboBox *             m_200;
    DMSStatSpinBox *        m_204;
    DMSStatSpinBox *        m_208;
    QLineEdit *             m_212;
    QLineEdit *             m_216;
    QCheckBox *             m_220;
};

class DMSStatModuleDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatModuleDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatModuleDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    QComboBox *             m_196;
    DMSStatSpinBox *        m_200;
    DMSStatSpinBox *        m_204;
    QLineEdit *             m_208;
    QLineEdit *             m_212;
};

class DMSStatMultinomialRegressionDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatMultinomialRegressionDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatMultinomialRegressionDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QCheckBox *             m_192;
    QLabel *                m_196;
    QComboBox *             m_200;
    QComboBox *             m_204;
    QComboBox *             m_208;
    DMSStatSpinBox *        m_212;
    DMSStatSpinBox *        m_216;
    QLineEdit *             m_220;
    QLineEdit *             m_224;
};

class DMSStatNormalDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatNormalDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatNormalDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    DMSStatSpinBox *        m_196;
    QLineEdit *             m_200;
    QLabel *                m_204;
    QLabel *                m_208;
    QLineEdit *             m_212;
    QLineEdit *             m_216;
};

class DMSStatOneDimensionDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatOneDimensionDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatOneDimensionDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QCheckBox *             m_192;
};

class DMSStatOperationDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatOperationDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatOperationDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QLabel *                m_192;
    QLabel *                m_196;
    QLabel *                m_200;
    QLabel *                m_204;
    QComboBox *             m_208;
    QComboBox *             m_212;
    QComboBox *             m_216;
    QLineEdit *             m_220;
    QLineEdit *             m_224;
    QLineEdit *             m_228;
    QLineEdit *             m_232;
    DMSStatSpinBox *        m_236;
    DMSStatSpinBox *        m_240;
};

class DMSStatParametersetdlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatParametersetdlg(tag_TableSelected, QList<tag_RowInfo>, QWidget *parent = 0);
    virtual ~DMSStatParametersetdlg();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void closeEvent(QCloseEvent *);
    void ComputeLinearRegression();
    void ComputeNormal();
    void ComputeModule();
    void ComputePoisson();
    void ComputeBinomial();
    void ComputeLogarithm();
    void ComputeExponent();
    void ComputePower();
    void ComputePolynomial();
    void ComputePerm();
    void ComputeComb();
    void ComputeCorrelation();
    void ComputeCovariance();
    void ComputeOperation();
    void ComputeBoxWhisker();
    void ComputeExpectation();
    void ComputeCollectivity();
    void ComputeWeightedAverage();
    void ComputeDispersePoint();
    void oneCompages(int, double *);
    void twoCompages(double *);
    void ComputeRowData(int, double *);
    void ComputeColData(int, double *);
    QString changeValue(QString);
    void UpdateDataOneColTitle(QString);
    void UpdateDataTwoColTitle(QString);
    void statHelp();
    void initUI();
    void hideFrame();
    void showFrame();
    void initSpinBox();
    void getTableSelectInfo();
    void getRowInfo();
    void clewInformation(QString, QString, double *, double *);
    void clewOneInformation(QString, QString, double *);
    void setPalette(double *, double *, int);
    QString getSign(int);
    double bigValue(double *, double);
    int dimensionArray();

private slots:
    void distributingSelected(int);
    void oneDimensionSelected(int);
    void twoDimensionSelected(int);
    void constructSelected(int);
    void getCheckChange(bool);
    void confirm();
    void cancel();
    void typeSelected(int);
    void timeSelected(int);
    void dataOneSelected(int);
    void dataTwoSelected(int);
    void dataOneCurrentColChange(int);
    void dataTwoCurrentColChange(int);
    void signSelected(int);
    void signOneSelected(int);
    void signTwoSelected(int);

public:
    int                     m_212;
    int                     m_216;
    int                     m_220;
    int                     m_224;
    QString                 m_228;
    QString                 m_232;
    int                     m_236;
    int                     m_240;
    int                     m_244;
    int                     m_248;
    QString                 m_252;
    QString                 m_256;
    int                     m_260;
    int                     m_264;
    int                     m_268;
    int                     m_272;
    int                     m_276;
    int                     m_280;
    int                     m_284;    // not seen in use
    double                  m_288;
    double                  m_296;
    double                  m_304;
    QString                 m_312;
    QString                 m_316;
    QString                 m_320;
    int                     m_324;    // not seen in use
    double                  m_328;
    double                  m_336;
    double                  m_344;
    double                  m_352;
    double                  m_360;
    int                     m_368[4000];    // not seen in use
    QString                 m_16368;
    QString                 m_16372;
    QString                 m_16376;
    int                     m_16380;    // not seen in use
    QString                 m_16384;
    QString                 m_16388;
    QString                 m_16392;
    QString                 m_16396;
    QString                 m_16400;
    QString                 m_16404;
    double                  m_16408;
    int                     m_16416[2000];    // not seen in use
    DMSStatWeightedAverageDlg *m_24416;
    DMSStatLinearRegressionDlg *m_24420;
    DMSStatModuleDlg *      m_24424;
    QWidget *               m_24428;
    QWidget *               m_24432;
    QWidget *               m_24436;
    DMSStatlogarithmRegressionDlg *m_24440;
    DMSStatExponentRegressionDlg *m_24444;
    DMSStatMultinomialRegressionDlg *m_24448;
    DMSStatPowerRegressionDlg *m_24452;
    DMSStatPermDlg *        m_24456;
    DMSStatCombDlg *        m_24460;
    DMSStatCorrelationDlg * m_24464;
    DMSStatCovarianceDlg *  m_24468;
    QWidget *               m_24472;
    DMSStatOperationDlg *   m_24476;
    QWidget *               m_24480;
    DMSStatExpectationDlg * m_24484;
    DMSStatCollectivityDlg *m_24488;
    QWidget *               m_24492;
    QWidget *               m_24496;
    QWidgetStack *          m_24500;
    QGridLayout *           m_24504;
    QGridLayout *           m_24508;
    QGridLayout *           m_24512;
    QWidget *               m_24516;
    QWidget *               m_24520;
    QPushButton *           m_24524;
    QPushButton *           m_24528;
    int                     m_24532;    // not seen in use
    QComboBox *             m_24536;
    QComboBox *             m_24540;
    QComboBox *             m_24544;
    QComboBox *             m_24548;
    int                     m_24552;    // not seen in use
    int                     m_24556;    // not seen in use
    int                     m_24560;
    int                     m_24564;
    int                     m_24568;
    int                     m_24572;
    QList<tag_tableList>    m_24576;
    QList<tag_RowInfo>      m_24608;
    bool                    m_24640;
    int                     m_24644;    // not seen in use
};

class DMSStatPermDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatPermDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatPermDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    QComboBox *             m_196;
    DMSStatSpinBox *        m_200;
    DMSStatSpinBox *        m_204;
    QLineEdit *             m_208;
    QLineEdit *             m_212;
};

class DMSStatPoissonDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatPoissonDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatPoissonDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QLabel *                m_192;
    QLineEdit *             m_196;
    QComboBox *             m_200;
    DMSStatSpinBox *        m_204;
    QLineEdit *             m_208;
};

class DMSStatPowerRegressionDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatPowerRegressionDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatPowerRegressionDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    QComboBox *             m_196;
    DMSStatSpinBox *        m_200;
    DMSStatSpinBox *        m_204;
    QLineEdit *             m_208;
    QLineEdit *             m_212;
};

class DMSStatWeightedAverageDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatWeightedAverageDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatWeightedAverageDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QComboBox *             m_192;
    QComboBox *             m_196;
    DMSStatSpinBox *        m_200;
    DMSStatSpinBox *        m_204;
    QLineEdit *             m_208;
    QLineEdit *             m_212;
};

class DMSStatlogarithmRegressionDlg : public QFrame
{
    Q_OBJECT
public:
    DMSStatlogarithmRegressionDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatlogarithmRegressionDlg();
    void InitUI();

public:
    QGridLayout *           m_188;
    QCheckBox *             m_192;
    QComboBox *             m_196;
    QComboBox *             m_200;
    DMSStatSpinBox *        m_204;
    DMSStatSpinBox *        m_208;
    QLineEdit *             m_212;
    QLineEdit *             m_216;
};

#endif
