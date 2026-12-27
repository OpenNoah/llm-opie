// YccEndingLookQustion: a question opened from the result; from here its explanation, or answer again.

#ifndef YCCENDINGLOOKQUSTION_H
#define YCCENDINGLOOKQUSTION_H

#include <iostream>
#include <qpixmap.h>
#include <qstring.h>
#include <nmqdialog.h>
#include <nmqtextview.h>

class QVBoxLayout;
class QLabel;
class yccButton;

class YccEndingLookQustion : public NMQDialog
{
    Q_OBJECT
public:
    YccEndingLookQustion(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccEndingLookQustion();

    int getReturn();                    // 1: the question was answered again

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void click_redo();
    void click_look();
    void changeFontSize();
    void selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos, NMQTextView::TextSelectionMethod method);

signals:
    void afreshAnswerEnd();

private:
    void readAndShowOneQuestion();

    yccButton *m_redo;              // +212
    yccButton *m_look;              // +216
    QVBoxLayout *m_layout;          // +220
    NMQTextView *m_view;            // +224
    QLabel *m_bar;                  // +228
    QPixmap m_back;                 // +232
    QPixmap m_normal;               // +248
    QPixmap m_pressed;              // +264
    QPixmap m_pix4;                 // +280
    int m_return;                   // +296
};

#endif
