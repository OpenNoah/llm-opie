// The bar with the digits. Reconstructed from the vendor's binary.
#include <iostream>
#include <qapplication.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qpe/qpeapplication.h>
#include "nk2number.h"
#include "nk2button.h"

NK2Number::NK2Number(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    setFocusPolicy(NoFocus);
    QPixmap background;
    background.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "numeric.png"));
    setBackgroundPixmap(background);
    setFixedSize(background.width(), background.height() + 1);
    initUI();
}

NK2Number::~NK2Number()
{
    delete m_button0;
    m_button0 = 0;
    delete m_button1;
    m_button1 = 0;
    delete m_button2;
    m_button2 = 0;
    delete m_button3;
    m_button3 = 0;
    delete m_button4;
    m_button4 = 0;
    delete m_button5;
    m_button5 = 0;
    delete m_button6;
    m_button6 = 0;
    delete m_button7;
    m_button7 = 0;
    delete m_button8;
    m_button8 = 0;
    delete m_button9;
    m_button9 = 0;
    delete m_buttonPoint;
    m_buttonPoint = 0;
    delete m_buttonDel;
    m_buttonDel = 0;
    delete m_buttonEnter;
    m_buttonEnter = 0;
}

void NK2Number::initUI()
{
    QPixmap number1;
    QPixmap number1Pressed;
    number1.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number1.png"));
    number1Pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number1_clk.png"));
    int width = number1.width();
    int height = number1.height();
    m_button1 = new NK2Button(number1, number1Pressed, QString::null, this, "mainWindow");
    m_button1->setGeometry(3, 5, width, height);
    QPixmap number2;
    QPixmap number2Pressed;
    number2.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number2.png"));
    number2Pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number2_clk.png"));
    m_button2 = new NK2Button(number2, number2Pressed, QString::null, this, "mainWindow");
    m_button2->setGeometry(width + 4, 5, width, height);
    QPixmap number3;
    QPixmap number3Pressed;
    number3.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number3.png"));
    number3Pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number3_clk.png"));
    m_button3 = new NK2Button(number3, number3Pressed, QString::null, this, "mainWindow");
    m_button3->setGeometry(width * 2 + 5, 5, width, height);
    QPixmap number4;
    QPixmap number4Pressed;
    number4.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number4.png"));
    number4Pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number4_clk.png"));
    m_button4 = new NK2Button(number4, number4Pressed, QString::null, this, "mainWindow");
    m_button4->setGeometry(width * 3 + 6, 5, width, height);
    QPixmap number5;
    QPixmap number5Pressed;
    number5.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number5.png"));
    number5Pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number5_clk.png"));
    m_button5 = new NK2Button(number5, number5Pressed, QString::null, this, "mainWindow");
    m_button5->setGeometry(width * 4 + 7, 5, width, height);
    QPixmap number6;
    QPixmap number6Pressed;
    number6.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number6.png"));
    number6Pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number6_clk.png"));
    m_button6 = new NK2Button(number6, number6Pressed, QString::null, this, "mainWindow");
    m_button6->setGeometry(width * 5 + 8, 5, width, height);
    QPixmap number7;
    QPixmap number7Pressed;
    number7.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number7.png"));
    number7Pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number7_clk.png"));
    m_button7 = new NK2Button(number7, number7Pressed, QString::null, this, "mainWindow");
    m_button7->setGeometry(width * 6 + 9, 5, width, height);
    QPixmap number8;
    QPixmap number8Pressed;
    number8.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number8.png"));
    number8Pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number8_clk.png"));
    m_button8 = new NK2Button(number8, number8Pressed, QString::null, this, "mainWindow");
    m_button8->setGeometry(width * 7 + 10, 5, width, height);
    QPixmap number9;
    QPixmap number9Pressed;
    number9.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number9.png"));
    number9Pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number9_clk.png"));
    m_button9 = new NK2Button(number9, number9Pressed, QString::null, this, "mainWindow");
    m_button9->setGeometry(width * 8 + 11, 5, width, height);
    QPixmap number0;
    QPixmap number0Pressed;
    number0.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number0.png"));
    number0Pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "number0_clk.png"));
    m_button0 = new NK2Button(number0, number0Pressed, QString::null, this, "mainWindow");
    m_button0->setGeometry(width * 9 + 12, 5, width, height);
    QPixmap point;
    QPixmap pointPressed;
    point.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "piont.png"));
    pointPressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "piont_clk.png"));
    m_buttonPoint = new NK2Button(point, pointPressed, QString::null, this, "mainWindow");
    m_buttonPoint->setGeometry(width * 10 + 13, 5, point.width(), point.height());
    QPixmap del_;
    QPixmap delPressed;
    del_.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "del.png"));
    delPressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "del_clk.png"));
    m_buttonDel = new NK2Button(del_, delPressed, QString::null, this, "mainWindow");
    m_buttonDel->setGeometry(width * 10 + point.width() + 14, 5, del_.width(), del_.height());
    QPixmap enter;
    QPixmap enterPressed;
    enter.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "enter.png"));
    enterPressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + "enter_clk.png"));
    m_buttonEnter = new NK2Button(enter, enterPressed, QString::null, this, "mainWindow");
    m_buttonEnter->setGeometry(width * 10 + point.width() + del_.width() + 15, 5, enter.width(), enter.height());
    m_group.insert(m_button0);
    m_group.insert(m_button1);
    m_group.insert(m_button2);
    m_group.insert(m_button3);
    m_group.insert(m_button4);
    m_group.insert(m_button5);
    m_group.insert(m_button6);
    m_group.insert(m_button7);
    m_group.insert(m_button8);
    m_group.insert(m_button9);
    m_group.insert(m_buttonPoint);
    m_group.insert(m_buttonDel);
    m_group.insert(m_buttonEnter);
    connect(&m_group, SIGNAL(clicked(int)), this, SLOT(dealNumberKey(int)));
}

// A button was pressed: it goes to the number as a key. The events are never deleted.
void NK2Number::dealNumberKey(int id)
{
    char text[2];
    text[1] = 0;
    if (id >= 0 && id <= 9) {
        text[0] = '0' + id;
        QApplication::sendEvent(qApp->focusWidget(), new QKeyEvent(QEvent::KeyPress, '0' + id, '0' + id, 0, text));
    } else {
        switch (id) {
        case 10:
            QApplication::sendEvent(qApp->focusWidget(), new QKeyEvent(QEvent::KeyPress, '.', '.', 0, "."));
            break;
        case 11:
            QApplication::sendEvent(qApp->focusWidget(), new QKeyEvent(QEvent::KeyPress, Key_Delete, 16, 0));
            break;
        case 12:
            QApplication::sendEvent(qApp->focusWidget(), new QKeyEvent(QEvent::KeyPress, Key_Enter, 13, 0));
            break;
        }
    }
}
