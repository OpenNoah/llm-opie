// YccAnswerEnding: the result: a button with a picture (right, wrong) for every question of the texts.

#ifndef YCCANSWERENDING_H
#define YCCANSWERENDING_H

#include <iostream>
#include <qpixmap.h>
#include <qstring.h>
#include <qbuttongroup.h>
#include <nmqdialog.h>

class QLabel;
class yccButton;

#define YCC_MAX_BUTTONS (300 * 32)

class YccAnswerEnding : public NMQDialog
{
    Q_OBJECT
public:
    YccAnswerEnding(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccAnswerEnding();

public slots:
    void selectOne(int question);
    void afreshAnswerEndFun();

signals:
    void close_signal();

private:
    void addButOneFile(int file, int *num, int *row);

    QPixmap m_normal;               // +212
    QPixmap m_pressed;              // +228
    QPixmap m_pix3;                 // +244
    yccButton *m_buts[YCC_MAX_BUTTONS];     // +260
    QLabel *m_labels[YCC_MAX_BUTTONS];      // +38660
    QButtonGroup m_group;           // +77060
};

#endif
