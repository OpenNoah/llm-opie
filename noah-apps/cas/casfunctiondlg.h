#ifndef CASFUNCTIONDLG_H
#define CASFUNCTIONDLG_H

#include "nk2dialog.h"

#include <qstring.h>

class CASFunction;
class CASFunctionChn;
class CASFunctionChnChn;
class JuniorCASFunction;
class JuniorCASFunctionChn;
class JuniorCASFunctionChnChn;
class NK2SkinButton;
class PrimaryCASFunction;
class PrimaryCASFunctionChn;
class PrimaryCASFunctionChnChn;
class QButtonGroup;
class QComboBox;
class QLineEdit;
class QPushButton;
class SeniorCASFunction;
class SeniorCASFunctionChn;
class SeniorCASFunctionChnChn;

// The window in which a question is written: a line, digits and signs, and either the lists with the functions or
// eight buttons with formulas.
class CASFunctionDlg : public NK2Dialog
{
    Q_OBJECT
public:
    CASFunctionDlg(QString text, QWidget *parent = 0, const char *name = 0, int language = 0, int period = 0);
    ~CASFunctionDlg();

    void initUI(QString text, int language, int period);
    void initTitleWidgets();
    void InsertLineEdit(QString);
    bool IsCharAlpha1(char c);
    bool IsCharDigit1(char c);

    static int perHideOrShow;           // the kind of school and
    static int gLanguage;               // the language of the lists that are shown

public slots:
    void enterBtnClicked();
    void procTitleButtonClicked();
    void InputFunction(QString);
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
    void enterFuhaoDotClicked();
    void enterFuhaoaddClicked();
    void enterFuhaoDecClicked();
    void enterFuhaomulClicked();
    void enterFuhaoDivClicked();
    void enterFuhaoSpaceClicked();
    void enterFuhaolkClicked();
    void enterFuhaorkClicked();
    void enterFuhaoDelClicked();
    void enterFuhaoMlkClicked();
    void enterFuhaoMrkClicked();
    void enterFuhaoDhClicked();
    void enterFuhaoxClicked();
    void enterFuhaoyClicked();
    void enterFuhaozClicked();
    void enterSqrtClicked();
    void enterSqrtNClicked();
    void enterAnClicked();
    void enterLogabClicked();
    void enterAbsClicked();
    void enterVectorClicked();
    void enterMatrixClicked();
    void enterEquationClicked();
    void InputPrimaryOtherFuhao(int);
    void InputOtherFuhao(int);
    void InputOtherPhoto(int);

protected:
    void keyPressEvent(QKeyEvent *);

public:
    QLineEdit *m_edit;                          // +236

private:
    CASFunction *m_function;                    // +240, the lists: one of these twelve is made
    CASFunctionChn *m_functionChn;              // +244
    CASFunctionChnChn *m_functionChnChn;        // +248
    PrimaryCASFunction *m_primary;              // +252
    PrimaryCASFunctionChn *m_primaryChn;        // +256
    PrimaryCASFunctionChnChn *m_primaryChnChn;  // +260
    JuniorCASFunction *m_junior;                // +264
    JuniorCASFunctionChn *m_juniorChn;          // +268
    JuniorCASFunctionChnChn *m_juniorChnChn;    // +272
    SeniorCASFunction *m_senior;                // +276
    SeniorCASFunctionChn *m_seniorChn;          // +280
    SeniorCASFunctionChnChn *m_seniorChnChn;    // +284
    bool m_showsFunctions;                      // +288, else the buttons of m_formulas
    QButtonGroup *m_formulas;                   // +292
    NK2SkinButton *m_sqrt;                      // +296
    NK2SkinButton *m_sqrtN;                     // +300
    NK2SkinButton *m_an;                        // +304
    NK2SkinButton *m_logab;                     // +308
    NK2SkinButton *m_abs;                       // +312
    NK2SkinButton *m_vector;                    // +316
    NK2SkinButton *m_matrix;                    // +320
    NK2SkinButton *m_equation;                  // +324
    QComboBox *m_other;                         // +328, other signs
    QComboBox *m_photo;                         // +332, other letters
    QPushButton *m_enterBtn;                    // +336
    QPushButton *m_cancelBtn;                   // +340
    QPushButton *m_deleteBtn;                   // +344
    QPushButton *m_fuhao0;                      // +348
    QPushButton *m_fuhao1;                      // +352
    QPushButton *m_fuhao2;                      // +356
    QPushButton *m_fuhao3;                      // +360
    QPushButton *m_fuhao4;                      // +364
    QPushButton *m_fuhao5;                      // +368
    QPushButton *m_fuhao6;                      // +372
    QPushButton *m_fuhao7;                      // +376
    QPushButton *m_fuhao8;                      // +380
    QPushButton *m_fuhao9;                      // +384
    QPushButton *m_fuhaoDot;                    // +388
    QPushButton *m_fuhaoDh;                     // +392
    QPushButton *m_fuhaox;                      // +396
    QPushButton *m_fuhaoy;                      // +400
    QPushButton *m_fuhaoz;                      // +404
    QPushButton *m_fuhaoadd;                    // +408
    QPushButton *m_fuhaoDec;                    // +412
    QPushButton *m_fuhaomul;                    // +416
    QPushButton *m_fuhaoDiv;                    // +420
    QPushButton *m_fuhaoSpace;                  // +424
    QPushButton *m_fuhaolk;                     // +428
    QPushButton *m_fuhaork;                     // +432
    QPushButton *m_fuhaoMlk;                    // +436
    QPushButton *m_fuhaoMrk;                    // +440
    int m_unused;                               // +444
    NK2SkinButton *m_titleButtons[2];           // +448, help, formulas
    char m_text[100];                           // +456, the question while the help is looked for
};

#endif // CASFUNCTIONDLG_H
