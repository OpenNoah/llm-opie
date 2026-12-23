#ifndef DMSSETRATIODLG_H
#define DMSSETRATIODLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qlineedit.h>
#include <qstring.h>

class ImeDigit;
class QKeyEvent;
class QLabel;
class QPushButton;
class QWidget;

class DMSLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    DMSLineEdit(QString, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSLineEdit();
    virtual void keyPressEvent(QKeyEvent *);
};

class DMSSetPiontDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSSetPiontDlg(double, double, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSSetPiontDlg();
    void initUI(double, double);

public slots:
    void enterBtnClicked();
    void InputDigit(char *);

public:
    int                     m_212;    // not seen in use
    QLabel *                m_216;
    QWidget *               m_220;
    QLabel *                m_224;
    QWidget *               m_228;
    ImeDigit *              m_232;
    QPushButton *           m_236;
    QPushButton *           m_240;
    int                     m_244;    // not seen in use
    double                  m_248;
    double                  m_256;
};

class DMSSetRatioDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSSetRatioDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSSetRatioDlg();
    void initUI();
    int isSuitable(char);

public slots:
    void enterBtnClicked();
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
    void enterFuhaodotClicked();
    void enterFuhaodecClicked();

public:
    QLabel *                m_212;
    QLineEdit *             m_216;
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
    int                     m_276;    // not seen in use
    double                  m_280;
};

#endif
