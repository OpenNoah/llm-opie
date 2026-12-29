#ifndef DMSFUNTABLEDLG_H
#define DMSFUNTABLEDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsnames.h"

#include <vector>

#include "nmqdialog.h"
#include <qstring.h>

class QCheckBox;
class DMSBaseAttribute;
class DMSFunction;
class QGroupBox;
class QLabel;
class QLineEdit;
class QListBox;
class QPushButton;
class QTable;
class QWidget;

class DMSFunTableDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSFunTableDlg(QWidget *parent = 0, char *name = 0);
    DMSFunTableDlg(int, QWidget *parent = 0, char *name = 0);
    virtual ~DMSFunTableDlg();
    QString replace(QString, double);
    void initUI();

public slots:
    void showItem(int);
    void loadObjList();
    void calCurrentShow();
    void showTable();

public:
    QGroupBox *             m_212;
    QGroupBox *             m_216;
    QListBox *              m_220;
    QLabel *                m_224;
    QLineEdit *             m_228;
    QLabel *                m_232;
    QLineEdit *             m_236;
    QLabel *                m_240;
    QLineEdit *             m_244;
    QLabel *                m_248;
    QLineEdit *             m_252;
    QPushButton *           m_256;
    int                     m_260;    // not seen in use
    QTable *                m_264;
    std::vector<DMSBaseAttribute *> m_268;
    DMSFunction *           m_280;
    int                     m_284;
    QCheckBox *             m_288;
};

#endif
