// YccTestEndingLookQustion: a question of the finished exam: answer it again or see the explanation.

#ifndef YCCTESTENDINGLOOKQUSTION_H
#define YCCTESTENDINGLOOKQUSTION_H

#include <iostream>
#include <qstring.h>
#include <qpixmap.h>
#include <nmqdialog.h>

class QLabel;
class QTextView;
class QVBoxLayout;
class yccButton;

class YccTestEndingLookQustion : public NMQDialog
{
    Q_OBJECT
public:
    YccTestEndingLookQustion(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccTestEndingLookQustion();

    int getReturn();                // 1: it was answered again

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void click_redo();
    void click_look();
    void changeFontSize();

signals:
    void afreshAnswerEnd();

private:
    void readAndShowOneQuestion();

    yccButton *m_redo;              // +212
    yccButton *m_look;              // +216
    QVBoxLayout *m_layout;          // +220
    QTextView *m_view;              // +224
    QLabel *m_bar;                  // +228
    QPixmap m_back;                 // +232
    QPixmap m_normal;               // +248
    QPixmap m_pressed;              // +264
    QPixmap m_pix4;                 // +280
    int m_return;                   // +296
};

#endif
