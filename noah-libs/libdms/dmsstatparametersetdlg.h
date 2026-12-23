#ifndef DMSSTATPARAMETERSETDLG_H
#define DMSSTATPARAMETERSETDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include "nmqdialog.h"
#include <qframe.h>
#include <qlist.h>
#include <qstring.h>

class DMSStatPoissonDlg;
class QGroupBox;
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
    int oneCompages(int, double *);
    int twoCompages(double *);
    int ComputeRowData(int, double *);
    int ComputeColData(int, double *);
    QString changeValue(QString);
    void UpdateDataOneColTitle(QString);
    void UpdateDataTwoColTitle(QString);
    void statHelp();
    void initUI();
    void hideFrame();
    void showFrame();
    void initSpinBox();
    tag_TableSelected getTableSelectInfo();
    QList<tag_RowInfo> getRowInfo();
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
    tag_StatShow            m_212;
    tag_StatPalette         m_264;
    tag_StatResult          m_16384;
    DMSStatWeightedAverageDlg *m_24416;
    DMSStatLinearRegressionDlg *m_24420;
    DMSStatModuleDlg *      m_24424;
    DMSStatPoissonDlg *     m_24428;
    DMSStatNormalDlg *      m_24432;
    DMSStatBinomialDlg *    m_24436;
    DMSStatlogarithmRegressionDlg *m_24440;
    DMSStatExponentRegressionDlg *m_24444;
    DMSStatMultinomialRegressionDlg *m_24448;
    DMSStatPowerRegressionDlg *m_24452;
    DMSStatPermDlg *        m_24456;
    DMSStatCombDlg *        m_24460;
    DMSStatCorrelationDlg * m_24464;
    DMSStatCovarianceDlg *  m_24468;
    DMSStatExplainDlg *     m_24472;
    DMSStatOperationDlg *   m_24476;
    DMSStatBoxWhiskerDlg *  m_24480;
    DMSStatExpectationDlg * m_24484;
    DMSStatCollectivityDlg *m_24488;
    DMSStatDispersePointDlg *m_24492;
    DMSStatOneDimensionDlg *m_24496;
    QWidgetStack *          m_24500;
    QGridLayout *           m_24504;
    QGridLayout *           m_24508;
    QGridLayout *           m_24512;
    QGroupBox *             m_24516;
    QGroupBox *             m_24520;
    QPushButton *           m_24524;
    QPushButton *           m_24528;
    int                     m_24532;    // not seen in use
    QComboBox *             m_24536;
    QComboBox *             m_24540;
    QComboBox *             m_24544;
    QComboBox *             m_24548;
    int                     m_24552;    // not seen in use
    int                     m_24556;    // not seen in use
    tag_TableSelected       m_24560;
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
