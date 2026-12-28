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

// The settings of prg: angles in radians or degrees, complex or real numbers, names of the functions in Chinese or
// English, number of digits.
class CASConfigDlg : public NMQDialog
{
    Q_OBJECT
public:
    CASConfigDlg(QString digits, bool radian, bool complex, bool approx, QWidget *parent = 0, const char *name = 0);
    ~CASConfigDlg();

    void initUI(QString digits, bool radian, bool complex, bool approx);
    bool GetRadian();
    bool GetComplex();
    bool GetApprox();           // in prg: Chinese names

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

private:
    QGroupBox    *m_box;            // +212
    QGroupBox    *m_digitsBox;      // +216
    QLabel       *m_digitsLabel;    // +220
    QLineEdit    *m_digitsEdit;     // +224
    QRadioButton *m_radian;         // +228
    QRadioButton *m_complex;        // +232
    QRadioButton *m_approx;         // +236
    QRadioButton *m_degree;         // +240
    QRadioButton *m_real;           // +244
    QRadioButton *m_exact;          // +248
    QPushButton  *m_fuhao0;         // +252
    QPushButton  *m_fuhao1;
    QPushButton  *m_fuhao2;
    QPushButton  *m_fuhao3;
    QPushButton  *m_fuhao4;
    QPushButton  *m_fuhao5;
    QPushButton  *m_fuhao6;
    QPushButton  *m_fuhao7;
    QPushButton  *m_fuhao8;
    QPushButton  *m_fuhao9;
    QPushButton  *m_enterBtn;       // +292
    QPushButton  *m_cancelBtn;      // +296
    QPushButton  *m_deleteBtn;      // +300
    QButtonGroup *m_angleGroup;     // +304
    QButtonGroup *m_numberGroup;    // +308
    QButtonGroup *m_approxGroup;    // +312
public:
    char          m_digits[4];      // +316, the text of m_digitsEdit
};

#endif // CASCONFIGDLG_H
