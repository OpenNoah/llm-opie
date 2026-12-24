#ifndef NK2NUMBER_H
#define NK2NUMBER_H

#include <qbuttongroup.h>
#include <qwidget.h>

class NK2Button;

// The bar with the digits.
class NK2Number : public QWidget
{
    Q_OBJECT
public:
    NK2Number(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NK2Number();

public slots:
    void dealNumberKey(int id);

signals:
    void clicked(QString &text);        // not used
    void num_clicked(int id);           // not used

private:
    void initUI();

    NK2Button *m_button0;
    NK2Button *m_button1;
    NK2Button *m_button2;
    NK2Button *m_button3;
    NK2Button *m_button4;
    NK2Button *m_button5;
    NK2Button *m_button6;
    NK2Button *m_button7;
    NK2Button *m_button8;
    NK2Button *m_button9;
    NK2Button *m_buttonPoint;
    NK2Button *m_buttonDel;
    NK2Button *m_buttonEnter;
    QButtonGroup m_group;
};

#endif
