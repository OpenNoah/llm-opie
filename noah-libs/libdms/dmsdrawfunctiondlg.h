#ifndef DMSDRAWFUNCTIONDLG_H
#define DMSDRAWFUNCTIONDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qdialog.h>
#include <qstring.h>

class QCanvasItemList;
class QComboBox;
class QLineEdit;
class QListBox;
class QPushButton;
class QWidget;

class DMSDrawFunctionDlg : public QDialog
{
    Q_OBJECT
public:
    DMSDrawFunctionDlg(QCanvasItemList, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSDrawFunctionDlg();
    void initUI(QCanvasItemList);
    void InputFunction(int);
    bool IsCharAlpha(char);

private slots:
    void enterBtnClicked();
    void InputLine(int);
    void InputPoint(int);
    void InputAngle(int);
    void InputConic(int);
    void InputPolygon(int);
    void InputOther(int);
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
    void enterFuhaoDouhaoClicked();
    void enterFuhaodotClicked();
    void enterFuhaolkClicked();
    void enterFuhaorkClicked();
    void enterFuhaodelClicked();
    void enterObjectselected(const QString &);
    void HelpBtnClicked();

public:
    QLineEdit *             m_168;
    QComboBox *             m_172;
    QComboBox *             m_176;
    QComboBox *             m_180;
    QComboBox *             m_184;
    QComboBox *             m_188;
    QComboBox *             m_192;
    QListBox *              m_196;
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
    char                    m_272[200];
    char                    m_472[200];
};

#endif
