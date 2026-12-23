#ifndef DMSEDITTTSTEXTDLG_H
#define DMSEDITTTSTEXTDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qaction.h>
#include <qlist.h>
#include <qmap.h>
#include <qlineedit.h>
#include <qstring.h>
#include <qtextview.h>

class DMSRecordItem;
class MyQLineEdit;
class MyTextView;
class QComboBox;
class QIconSet;
class QLineEdit;
class QMouseEvent;
class QMultiLineEdit;
class QObject;
class QPushButton;
class QScrollView;
class QVBox;
class QWidget;

class DMSEditTTStextDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSEditTTStextDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSEditTTStextDlg();
    void initUI();
    void displayCurrStepWidget(int);
    QString getOptName(DMSRecordItem *);
    void addObjectCombox();

public slots:
    void enterBtnClicked();
    void clickAddBtn();
    void clickDeleteBtn();
    void editTtsText(MyTextView *, DMSRecordItem *);
    void addObjectName(const QString &);

public:
    int                     m_212[5];    // not seen in use
    QScrollView *           m_232;
    QComboBox *             m_236;
    QPushButton *           m_240;
    int                     m_244;    // not seen in use
    QPushButton *           m_248;
    QPushButton *           m_252;
    QLineEdit *             m_256;
    QLineEdit *             m_260;
    QVBox *                 m_264;
    QList<QWidget>          m_268;
    int                     m_300;
    QMap<MyTextView*, MyQLineEdit*> m_304;
    QList<QLineEdit>        m_308;
};

class MyMulLineEditDlg : public NMQDialog
{
    Q_OBJECT
public:
    MyMulLineEditDlg(QString, QWidget *parent = 0, const char *name = 0);
    virtual ~MyMulLineEditDlg();

public:
    QMultiLineEdit *        m_212;
    QPushButton *           m_216;
    QPushButton *           m_220;
};

class MyQLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    MyQLineEdit(int, DMSRecordItem *, QWidget *parent = 0, const char *name = 0);
    virtual ~MyQLineEdit();

public slots:
    void changeText();

public:
    DMSRecordItem *         m_204;
    int                     m_208;
};

class MyTextView : public QTextView
{
    Q_OBJECT
public:
    MyTextView(DMSRecordItem *, QWidget *parent = 0, const char *name = 0);
    virtual ~MyTextView();
    virtual void viewportMousePressEvent(QMouseEvent *);

signals:
    void emitClick(MyTextView *, DMSRecordItem *);

public:
    DMSRecordItem *         m_196;
};

#endif
