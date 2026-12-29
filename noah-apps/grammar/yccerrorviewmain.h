// YccErrorViewMain: a question of the list of errors: answer it again or see the explanation.

#ifndef YCCERRORVIEWMAIN_H
#define YCCERRORVIEWMAIN_H

#include <iostream>
#include <qstring.h>
#include <qpixmap.h>
#include "yccfileread.h"
#include <nmqdialog.h>

class QLabel;
class QTextView;
class QVBoxLayout;
class yccButton;

class YccErrorViewMain : public NMQDialog
{
    Q_OBJECT
public:
    /* index: of the question in the list, from 1 */
    YccErrorViewMain(int index, QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0,
                     bool hasTaskBar = FALSE);
    ~YccErrorViewMain();

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void click_redo();
    void click_look();
    void changeFontSize();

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
    unsigned char m_question[YCC_MAX_LEN];  // +296
    unsigned char m_parse[YCC_MAX_LEN];     // +102696
    int m_index;                    // +205096
    bool m_showParse;               // +205100
};

#endif
