#ifndef CASFUNCTIONDLG_H
#define CASFUNCTIONDLG_H

#include "nk2dialog.h"

#include <qstring.h>

class CASFunction;
class NK2SkinButton;
class QComboBox;
class QGroupBox;
class QLineEdit;
class QPushButton;

// The window in which a question is written: a line, digits and signs, and the lists with the functions
class CASFunctionDlg : public NK2Dialog
{
    Q_OBJECT
public:
    CASFunctionDlg(QString text, QWidget *parent = 0, const char *name = 0, bool chinese = false);
    ~CASFunctionDlg();

    void initUI(QString text, bool chinese);
    void initTitleWidgets();
    void InsertLineEdit(QString);
    bool IsCharAlpha1(char c);
    bool IsCharDigit1(char c);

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
    void InputOtherFuhao(int);
    void InputOtherPhoto(int);

private:
    QGroupBox     *m_box;           // +236

public:
    QLineEdit     *m_edit;          // +240

private:
    CASFunction   *m_function;      // +244, not with the names in Chinese, which this version does not have
    QComboBox     *m_other;         // +248, other signs
    QComboBox     *m_photo;         // +252, other letters
    QPushButton   *m_enterBtn;      // +256
    QPushButton   *m_cancelBtn;     // +260
    QPushButton   *m_deleteBtn;     // +264
    QPushButton   *m_fuhao0;      // +268
    QPushButton   *m_fuhao1;      // +272
    QPushButton   *m_fuhao2;      // +276
    QPushButton   *m_fuhao3;      // +280
    QPushButton   *m_fuhao4;      // +284
    QPushButton   *m_fuhao5;      // +288
    QPushButton   *m_fuhao6;      // +292
    QPushButton   *m_fuhao7;      // +296
    QPushButton   *m_fuhao8;      // +300
    QPushButton   *m_fuhao9;      // +304
    QPushButton   *m_fuhaoDot;    // +308
    QPushButton   *m_fuhaoDh;     // +312
    QPushButton   *m_fuhaox;      // +316
    QPushButton   *m_fuhaoy;      // +320
    QPushButton   *m_fuhaoz;      // +324
    QPushButton   *m_fuhaoadd;    // +328
    QPushButton   *m_fuhaoDec;    // +332
    QPushButton   *m_fuhaomul;    // +336
    QPushButton   *m_fuhaoDiv;    // +340
    QPushButton   *m_fuhaoSpace;  // +344
    QPushButton   *m_fuhaolk;     // +348
    QPushButton   *m_fuhaork;     // +352
    QPushButton   *m_fuhaoMlk;    // +356
    QPushButton   *m_fuhaoMrk;    // +360
    int            m_unused;        // +364
    NK2SkinButton *m_titleButtons[1]; // +368, help
    char           m_text[100];     // +372, the question while the help is looked for
};

#endif // CASFUNCTIONDLG_H
