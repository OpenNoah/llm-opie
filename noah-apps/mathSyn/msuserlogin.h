#ifndef MSUSERLOGIN_H
#define MSUSERLOGIN_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qstring.h>
#include <qlabel.h>
#include <iostream>

class MSButton;
class QCloseEvent;
class QKeyEvent;
class QLabel;
class QLineEdit;
class QWidget;
class QMouseEvent;
class QPaintEvent;
class PressLabel;

class MSUserLogin : public NMQDialog
{
    Q_OBJECT
public:
    MSUserLogin(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSUserLogin();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual void keyPressEvent(QKeyEvent *);
    virtual void closeEvent(QCloseEvent *);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    void initUI();

public slots:
    void onNameTextChanged(const QString &);
    void loginInfoOKClicked();
    void womanPicClicked();
    void manPicClicked();
    void setUserInfo();

public:
    QLabel *m_pReserved1;
    QLabel *m_pReserved2;
    QLabel *m_pNameLabel;
    QLineEdit *m_pNameEdit;
    QLabel *m_pSexLabel;
    PressLabel *m_pWomanPic;
    PressLabel *m_pManPic;
    MSButton *m_pOKBtn;
    QString m_strName;
    int m_iSex;
    int m_iReserved;
};

class PressLabel : public QLabel
{
    Q_OBJECT
public:
    PressLabel(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    PressLabel(const QString &, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    PressLabel(QWidget *buddy, const QString &, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual void mouseReleaseEvent(QMouseEvent *);
    void setPixmapState(int);
    bool setOwnerPixmap(QString, int);
    virtual void paintEvent(QPaintEvent *);

signals:
    void clicked();

public:
    int m_iState;
    QString m_strPixmap[2];
};

#endif
