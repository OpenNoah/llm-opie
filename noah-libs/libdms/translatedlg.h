#ifndef TRANSLATEDLG_H
#define TRANSLATEDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "nmqdialog.h"
#include <qlist.h>
#include <qcheckbox.h>
#include <qlineedit.h>
#include <qstring.h>

class DMSBaseAttribute;
class DMSVariables;
class QDataStream;
class QPushButton;
class QWidget;

class TranslateDlg : public NMQDialog
{
    Q_OBJECT
public:
    TranslateDlg(QWidget *, const char *, bool, WFlags f = 0);
    virtual ~TranslateDlg();
    double ShowMe(QString, QString, int, QString);
    void setSender(QString);
    void setRefer(QString);
    double CheckValue(QString, int);
    // inline in the vendor's header, names ours
    void setChecked(bool on) { m_248->setChecked(on); }
    void setValueText(QString str) { m_244->setText(str); }
    void setValueName(QString str) { m_256 = str; }

public slots:
    void SetRotateArg();
    void Cancel();
    void Apply();

public:
    QPushButton *           m_212;
    QPushButton *           m_216;
    QPushButton *           m_220;
    QLineEdit *             m_224;
    QLineEdit *             m_228;
    QLineEdit *             m_232;
    QLineEdit *             m_236;
    QLineEdit *             m_240;
    QLineEdit *             m_244;
    QCheckBox *             m_248;
    QString                 m_252;
    QString                 m_256;
    int                     m_260;    // not seen in use
    int                     m_264;
    int                     m_268;
    int                     m_272;
    int                     m_276;    // not seen in use
};

#endif
