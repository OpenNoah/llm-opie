// YccAnswerError: small windows with a text and two buttons.

#ifndef YCCANSWERERROR_H
#define YCCANSWERERROR_H

#include <qstring.h>
#include <nmqdialog.h>

class yccButton;

class YccAnswerError : public NMQDialog
{
    Q_OBJECT
public:
    YccAnswerError(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccAnswerError();

    /* One of the three fills the window */
    void ifRedoOrLookParse();       // wrong answer
    void ifPutin();                 // the time of the exam is over
    void deleteAsk(QString text);

    int getReturn();                // 1: the second button, 2: the first

public slots:
    void click_redo();
    void click_look();

private:
    yccButton *m_redo;              // +212
    yccButton *m_look;              // +216
    int m_return;                   // +220
};

#endif
