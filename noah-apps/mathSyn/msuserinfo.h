#ifndef MSUSERINFO_H
#define MSUSERINFO_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qpixmap.h>
#include <qstring.h>
#include <iostream>

class MSButton;
class QLabel;
class QResizeEvent;
class QTextView;
class QWidget;

class MSUserInfo : public NMQDialog
{
    Q_OBJECT
public:
    MSUserInfo(QWidget *parent = 0, const char *name = 0);
    ~MSUserInfo();
    void getUserInfo(QString &name, int &sex, QString &step, int &glory, int &special);
    virtual void resizeEvent(QResizeEvent *);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);

private slots:
    virtual void languageChange();

private slots:
    void init();
    void deleteUserInfo();
    QPixmap getPixmap(QString);
    void deleteUser();

public:
    QTextView *m_pUserView;
    QLabel *m_pHeadPics;
    QLabel *m_pHeadImage;
    MSButton *m_pDeleteBtn;
};

#endif
