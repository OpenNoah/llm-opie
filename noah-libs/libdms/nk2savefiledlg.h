#ifndef NK2SAVEFILEDLG_H
#define NK2SAVEFILEDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qlineedit.h>
#include <qstring.h>

class MyLineEdit;
class NK2SaveFileDlg;
class QComboBox;
class QKeyEvent;
class QLabel;
class QPushButton;
class QWidget;

class MyLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    MyLineEdit(QString, QWidget *parent = 0, const char *name = 0);
    virtual ~MyLineEdit();
    virtual void keyPressEvent(QKeyEvent *);
};

class NK2SaveFileDlg : public NMQDialog
{
    Q_OBJECT
public:
    NK2SaveFileDlg(QString &, QWidget *parent = 0, const char *name = 0);
    virtual ~NK2SaveFileDlg();
    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual void keyPressEvent(QKeyEvent *);
    void initUI();
    void initFileNameComboBox(QString, QString);

public slots:
    void enterBtnClicked();

private slots:
    void PathDirChanged(int);

signals:
    void renameFile(QString &);

public:
    QLabel *                m_212;
    QString                 m_216;
    QLabel *                m_220;
    QComboBox *             m_224;
    QLabel *                m_228;
    QComboBox *             m_232;
    int                     m_236;
    QPushButton *           m_240;
    QPushButton *           m_244;
    QComboBox *             m_248;
};

#endif
