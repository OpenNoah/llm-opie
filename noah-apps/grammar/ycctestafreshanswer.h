// YccTestAfreshAnswer: a question of the finished exam is answered again.

#ifndef YCCTESTAFRESHANSWER_H
#define YCCTESTAFRESHANSWER_H

#include <qstring.h>
#include <qpixmap.h>
#include <nmqdialog.h>

class QLabel;
class QTextView;
class QVBoxLayout;
class QHBoxLayout;
class QCheckBox;
class QButtonGroup;

class YccTestAfreshAnswer : public NMQDialog
{
    Q_OBJECT
public:
    YccTestAfreshAnswer(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccTestAfreshAnswer();

    int getReturn();                // 1: it was answered

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void accpeAnswerAndGotoNext(int answer);

private:
    void ShowOneQuestionAnswer();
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
};

#endif
