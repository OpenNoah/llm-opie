#ifndef DMSTHERMOMETERDLG_H
#define DMSTHERMOMETERDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"

class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QWidget;

class DMSThermometerDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSThermometerDlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSThermometerDlg();
    void InitUI();
    int getTheUnit();
    float getTheValue();
    void getTheRange(int *, int *);

private slots:
    void OKButtonClicked();
    void cancelButtonClicked();

public:
    QLabel *                m_212;
    QLabel *                m_216;
    QLabel *                m_220;
    QComboBox *             m_224;
    QComboBox *             m_228;
    QLineEdit *             m_232;
    QPushButton *           m_236;
    QPushButton *           m_240;
};

#endif
