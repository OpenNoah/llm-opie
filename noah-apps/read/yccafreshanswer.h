// YccAfreshAnswer: one question again; closes with the answer.

#ifndef YCCAFRESHANSWER_H
#define YCCAFRESHANSWER_H

#include <iostream>
#include <qpixmap.h>
#include <qstring.h>
#include <nmqdialog.h>
#include <nmqtextview.h>

class QVBoxLayout;
class QHBoxLayout;
class QLabel;
class QCheckBox;
class QButtonGroup;
class yccButton;

class YccAfreshAnswer : public NMQDialog
{
    Q_OBJECT
public:
    YccAfreshAnswer(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccAfreshAnswer();

    int getReturn();                    // 1: answered

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void accpeAnswerAndGotoNext(int answer);
    void click_look();
    void selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos, NMQTextView::TextSelectionMethod method);

private:
    void changeCaption(int question, int num);
    void changeFontSize();
    void ShowOneQuestionAnswer();

    QString m_str1;                 // +212
    QString m_str2;                 // +216
    QPixmap m_back;                 // +220
    QPixmap m_lookPix;              // +236
    QPixmap m_lookClkPix;           // +252
    QPixmap m_pix4;                 // +268
    QVBoxLayout *m_layout;          // +284
    QHBoxLayout *m_barLayout;       // +288
    NMQTextView *m_view;            // +292
    QLabel *m_bar;                  // +296
    QLabel *m_label;                // +300 "请选择:"
    QLabel *m_labA;                 // +304
    QLabel *m_labB;                 // +308
    QLabel *m_labC;                 // +312
    QLabel *m_labD;                 // +316
    yccButton *m_look;              // +320
    QCheckBox *m_boxA;              // +324
    QCheckBox *m_boxB;              // +328
    QCheckBox *m_boxC;              // +332
    QCheckBox *m_boxD;              // +336
    QButtonGroup *m_group;          // +340
    int m_return;                   // +344
};

#endif
