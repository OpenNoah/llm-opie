#ifndef DMSMULDOCDIALOG_H
#define DMSMULDOCDIALOG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qmap.h>
#include <qstring.h>

class QLineEdit;
class QListBox;
class QPushButton;
class QWidget;

class DMSMulDocDialog : public NMQDialog
{
    Q_OBJECT
public:
    DMSMulDocDialog(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~DMSMulDocDialog();
    void loadDoc(QMap<QString, QString> &);
    void initUI();

public slots:
    void setLineEdit(const QString &);
    void renameItem();
    void addItem();
    void delItem();

public:
    QLineEdit *             m_212;
    QListBox *              m_216;
    QPushButton *           m_220;
    int                     m_224;    // not seen in use
    QPushButton *           m_228;
    QPushButton *           m_232;
    QPushButton *           m_236;
    QString                 m_240;
    int                     m_244;
};

#endif
