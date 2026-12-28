#ifndef CASCONFIGDLG_H
#define CASCONFIGDLG_H

#include <qstring.h>

#include "nmqdialog.h"

class QButtonGroup;
class QGroupBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QRadioButton;

// The settings of cas: angles in radians or degrees, complex or real numbers, language of the lists of functions,
// kind of school, number of digits.
class CASConfigDlg : public NMQDialog
{
    Q_OBJECT
public:
    CASConfigDlg(QString digits, bool radian, bool complex, int language, int period, QWidget *parent = 0,
                 const char *name = 0);
    ~CASConfigDlg();

    void initUI(QString digits, bool radian, bool complex, int language, int period);
    bool GetRadian();
    bool GetComplex();
    int GetApprox();            // the language: 0 Chinese names for English input, 1 English, 2 Chinese for both
    int GetPeriod();            // 0 primary school, 1 junior, 2 senior middle school, 3 university

    static bool    radianMode;
    static bool    complexMode;
    static bool    configCheck; // the settings go to Giac before the next question
    static QString digitsGIAC;

public slots:
    void enterBtnClicked();
    void DeleteClicked();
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
    bool configIsChanged();

private:
    QGroupBox    *m_box;            // +212
    QGroupBox    *m_digitsBox;      // +216
    QLabel       *m_digitsLabel;    // +220
    QLineEdit    *m_digitsEdit;     // +224
    QRadioButton *m_radian;         // +228
    QRadioButton *m_degree;         // +232
    QRadioButton *m_complex;        // +236
    QRadioButton *m_real;           // +240
    QRadioButton *m_chinese;        // +244, "中英": Chinese names, English input
    QRadioButton *m_english;        // +248, "英英"
    QRadioButton *m_allChinese;     // +252, "中中"
    QRadioButton *m_primary;        // +256
    QRadioButton *m_junior;         // +260
    QRadioButton *m_senior;         // +264
    QRadioButton *m_university;     // +268
    QPushButton  *m_fuhao0;         // +272
    QPushButton  *m_fuhao1;
    QPushButton  *m_fuhao2;
    QPushButton  *m_fuhao3;
    QPushButton  *m_fuhao4;
    QPushButton  *m_fuhao5;
    QPushButton  *m_fuhao6;
    QPushButton  *m_fuhao7;
    QPushButton  *m_fuhao8;
    QPushButton  *m_fuhao9;
    QPushButton  *m_enterBtn;       // +312
    QPushButton  *m_cancelBtn;      // +316
    QPushButton  *m_deleteBtn;      // +320
    QButtonGroup *m_angleGroup;     // +324
    QButtonGroup *m_numberGroup;    // +328
    QButtonGroup *m_group;          // +332, that of the language, then that of the school
    QButtonGroup *m_unused;         // +336
public:
    char          m_digits[4];      // +340, the text of m_digitsEdit
};

#endif // CASCONFIGDLG_H
