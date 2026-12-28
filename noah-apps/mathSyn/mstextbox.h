#ifndef MSTEXTBOX_H
#define MSTEXTBOX_H

#include <qwidget.h>
#include <qlist.h>
#include <qstring.h>

class NK2PushButton;
class QLabel;
class QResizeEvent;

class MSTextBox : public QWidget
{
    Q_OBJECT
public:
    MSTextBox(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSTextBox();
    void setCurrentItem(int);
    virtual void resizeEvent(QResizeEvent *);
    void AddItem(QString);

public slots:
    void onLeft();
    void onRight();

protected slots:
    virtual void languageChange();

signals:
    void click();

public:
    NK2PushButton *m_pLeftBtn;
    QLabel *m_pText;
    NK2PushButton *m_pRightBtn;
    QList<QString> m_items;
    int m_iCurrent;
};

#endif
