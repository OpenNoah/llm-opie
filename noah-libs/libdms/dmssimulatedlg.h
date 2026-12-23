#ifndef DMSSIMULATEDLG_H
#define DMSSIMULATEDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qlist.h>

class DMSPoint;
class QCanvas;
class QComboBox;
class QLabel;
class QListBox;
class QPushButton;
class QWidget;

class DMSSimulateDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSSimulateDlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~DMSSimulateDlg();
    void FillData(QCanvas *);

public slots:
    void MoveLeft();
    void MoveRight();

public:
    QListBox *              m_212;
    QListBox *              m_216;
    QPushButton *           m_220;
    QPushButton *           m_224;
    QPushButton *           m_228;
    QPushButton *           m_232;
    QLabel *                m_236;
    QComboBox *             m_240;
    QList<DMSPoint>         m_244;
    QList<DMSPoint>         m_276;
};

#endif
