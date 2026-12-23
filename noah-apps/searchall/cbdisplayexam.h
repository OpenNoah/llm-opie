/*
 * cbdisplayexam.h: CBDisplayExam, the window with the exam questions of
 * an entry (0x5110 bytes). An older version of libStudyEngine's
 * StudyDisplayExam.
 */
#ifndef CBDISPLAYEXAM_H
#define CBDISPLAYEXAM_H

#include <nmqwidget.h>
#include "ksglobal.h"

class QLabel;
class QFrame;
class QHBoxLayout;
class MyNMQTextView;
class MyButton;
class CBAnswerResult;

class CBDisplayExam : public NMQWidget
{
    Q_OBJECT
public:
    /* attr: the attribute's index. hasTaskBar is not used. */
    CBDisplayExam(int attr, QWidget *parent = 0, const char *name = 0, WFlags f = 0,
                  bool hasTaskBar = FALSE);
    ~CBDisplayExam();

    /* Title-bar buttons 4 (next), 5 (previous) and 6 (analysis). */
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

    void createWidget();
    void DisplayContext();
    void DisplayAnalyse(QString text);
    void JudgeAnswer(QString answer);
    QString parseString(QString s);
    void repaintTitleBar();

private slots:
    void ButtonAClick();
    void ButtonBClick();
    void ButtonCClick();
    void ButtonDClick();
    bool isFirstAttrFlag() const;
    bool isLastAttrFlag() const;
    void keyPressEvent(QKeyEvent *e);

private:
    QString m_unused1;              /* +0xc8 */
    MyNMQTextView *m_view;          /* +0xcc */
    MyButton *m_buttonA;         /* +0xd0 */
    MyButton *m_buttonB;         /* +0xd4 */
    MyButton *m_buttonC;         /* +0xd8 */
    MyButton *m_buttonD;         /* +0xdc */
    CBAnswerResult *m_result;    /* +0xe0 */
    QFrame *m_frame;                /* +0xe4 */
    QString m_answer;               /* +0xe8 "A".."D" */
    QString m_analysis;             /* +0xec */
    QString m_title;                /* +0xf0 */
    QString m_unused2;              /* +0xf4 */
    int m_attr;                     /* +0xf8 */
    QLabel *m_label;                /* +0xfc */
    bool m_hasAnalysis;             /* +0x100 */
    QHBoxLayout *m_layout;          /* +0x104 */
    int m_count;                    /* +0x108 number of questions */
    int m_current;                  /* +0x10c */
    char m_buf[CB_TEXT_SIZE];       /* +0x110 */
};

#endif
