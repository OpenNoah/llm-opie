#ifndef CDINPUTDIALOG_H
#define CDINPUTDIALOG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qmultilineedit.h>
#include <qstring.h>

class QBoxLayout;
class QComboBox;
class QHBoxLayout;
class QKeyEvent;
class QLabel;
class QPushButton;
class QWidget;

class CDInputDialog : public NMQDialog
{
    Q_OBJECT
public:
    CDInputDialog(QString, int, QWidget *, const char *, bool, WFlags f = 0);
    virtual ~CDInputDialog();
    virtual void keyPressEvent(QKeyEvent *);
    void SetLabel(const QString &);
    void setIm(unsigned short, unsigned short);
    void SetCaption(const QString &);
    // inline in the vendor's header, name ours
    void setInputText(QString str) { m_220->setText(str); }

public slots:
    void EnterBtnClicked();

private slots:
    void SetPhoto1Clicked(int);
    void SetPhoto2Clicked(int);

public:
    int                     m_212;    // not seen in use
    QLabel *                m_216;
    QMultiLineEdit *        m_220;
    QComboBox *             m_224;
    QComboBox *             m_228;
    QPushButton *           m_232;
    QPushButton *           m_236;
    QBoxLayout *            m_240;
    QBoxLayout *            m_244;
    QBoxLayout *            m_248;
    QHBoxLayout *           m_252;
    int                     m_256;
};

#endif
