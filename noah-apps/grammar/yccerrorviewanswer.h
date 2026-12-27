// YccErrorViewAnswer: a question of the list of errors is answered again.

#ifndef YCCERRORVIEWANSWER_H
#define YCCERRORVIEWANSWER_H

#include <qstring.h>
#include <qpixmap.h>
#include <nmqdialog.h>

class QLabel;
class QTextView;
class QVBoxLayout;
class QHBoxLayout;
class QCheckBox;
class QButtonGroup;

class YccErrorViewAnswer : public NMQDialog
{
    Q_OBJECT
public:
    /* ans: the right answer; question index of num */
    YccErrorViewAnswer(int ans, int index, int num, QString question, QWidget *parent = 0, QString title = QString::null,
                       bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccErrorViewAnswer();

    int getReturn();                // the last answer, 0: none

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void accpeAnswerAndGotoNext(int answer);
    void accp(int answer);          // before the new one is set

private:
    void changeFontSize();

    QPixmap m_back;                 // +212
    QPixmap m_pix2;                 // +228
    QPixmap m_pix3;                 // +244
    QPixmap m_pix4;                 // +260
    QVBoxLayout *m_layout;          // +276
    QHBoxLayout *m_barLayout;       // +280
    QTextView *m_view;              // +284
    QLabel *m_bar;                  // +288
    QLabel *m_label;                // +292
    QLabel *m_labA;                 // +296
    QLabel *m_labB;                 // +300
    QLabel *m_labC;                 // +304
    QLabel *m_labD;                 // +308
    QCheckBox *m_boxA;              // +312
    QCheckBox *m_boxB;              // +316
    QCheckBox *m_boxC;              // +320
    QCheckBox *m_boxD;              // +324
    QButtonGroup *m_group;          // +328
    int m_return;                   // +332
    int m_ans;                      // +336 the right answer
    int m_index;                    // +340
    QString m_question;             // +344
};

#endif
