#ifndef DMSFUNCTIONDLG_H
#define DMSFUNCTIONDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qdialog.h>

class QComboBox;
class QGroupBox;
class QLineEdit;
class QPushButton;
class QWidget;

class DMSFunctionDlg : public QDialog
{
    Q_OBJECT
public:
    DMSFunctionDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSFunctionDlg();
    void initUI();
    void setParameter();
    bool IsCharAlpha(char);

public slots:
    void enterBtnClicked();
    void InputFunction(int);
    void InputProgram(int);
    void InputShuzhi(int);
    void ShowFuncEdit();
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

public:
    QGroupBox *             m_168;
    QLineEdit *             m_172;
    QLineEdit *             m_176;
    QComboBox *             m_180;
    QComboBox *             m_184;
    QComboBox *             m_188;
    QPushButton *           m_192;
    QPushButton *           m_196;
    QPushButton *           m_200;
    QPushButton *           m_204;
    QPushButton *           m_208;
    QPushButton *           m_212;
    QPushButton *           m_216;
    QPushButton *           m_220;
    QPushButton *           m_224;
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
    int                     m_280[50];    // not seen in use
    int                     m_480;
};

#endif
