// YccTestAnswerEnding: the result of a mock exam: a sign for each question.

#ifndef YCCTESTANSWERENDING_H
#define YCCTESTANSWERENDING_H

#include <qstring.h>
#include <qpixmap.h>
#include <qbuttongroup.h>
#include <nmqdialog.h>

class QLabel;
class yccButton;

class YccTestAnswerEnding : public NMQDialog
{
    Q_OBJECT
public:
    YccTestAnswerEnding(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccTestAnswerEnding();

public slots:
    void selectOne(int index);          // shows the question
    void afreshAnswerEndFun();          // the question was answered again

private:
    void addButOneFile();

    QPixmap m_normal;               // +212
    QPixmap m_pressed;              // +228
    QPixmap m_pix3;                 // +244
    yccButton *m_button[128];       // +260
    QLabel *m_label[128];           // +772
    QButtonGroup m_group;           // +1284
};

#endif
