#ifndef MSMESSAGE_H
#define MSMESSAGE_H

#include <qlabel.h>
#include <qpixmap.h>
#include <qstring.h>
#include <iostream>

class QPainter;

class MSMessage : public QLabel
{
    Q_OBJECT
public:
    MSMessage(QWidget *parent = 0, const char *name = 0);
    MSMessage(QString, QWidget *parent = 0, const char *name = 0);
    ~MSMessage();
    virtual void resize(int, int);
    virtual void drawContents(QPainter *);
    QPixmap * getLocalImg(QString);
    void initUI();
    void setShowTime(int);
    int exec();

protected slots:
    virtual void done(int);
    virtual void accept();
    virtual void reject();

public:
    QPixmap *m_pBackground;
    QString m_strText;
    QString m_strCaption;
    int m_iResult;
    bool m_bInLoop;
    int m_iWidth;
    int m_iHeight;
};

#endif
