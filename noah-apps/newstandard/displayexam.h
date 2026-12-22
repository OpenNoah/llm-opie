/*
 * displayexam.h: NKBDisplayExam, the test window of newstandard (新课标):
 * a question with four answers; title buttons for the next and the previous
 * test and the analysis.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0x104); names are ours.
 */
#ifndef DISPLAYEXAM_H
#define DISPLAYEXAM_H

#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nkbengine.h"

class QTextView;
class QScrollView;
class NKBLabalButton;
class NKBAnswerResult;
class NKBDisplayText;

class NKBDisplayExam : public NMQWidget
{
    Q_OBJECT
public:
    NKBDisplayExam(tagNkbAttr *list, int count, QWidget *parent = 0, const char *name = 0);
    ~NKBDisplayExam();

    void createWidget();
    void DisplayContext();
    QString parseString(QString text);
    void DisplayAnalyse(QString text);
    void JudgeAnswer(QString answer);
    void repaintTitleBar();
    void doChangeHeight();
    QString loadBtnPic(WindowDecorationInterface::Button b, QString next, QString prev,
                       QString analyse) const;

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);

private slots:
    void ButtonAClick();
    void ButtonBClick();
    void ButtonCClick();
    void ButtonDClick();

private:
    QString m_unusedC8;             /* +0xc8 never used (vendor) */
    QTextView *m_pQuestion;         /* +0xcc */
    NKBLabalButton *m_pA;           /* +0xd0 */
    NKBLabalButton *m_pB;           /* +0xd4 */
    NKBLabalButton *m_pC;           /* +0xd8 */
    NKBLabalButton *m_pD;           /* +0xdc */
    NKBAnswerResult *m_pResult;     /* +0xe0 */
    NKBDisplayText *m_pAnalyse;     /* +0xe4 the analysis window */
    QScrollView *m_pScroll;         /* +0xe8 */
    QWidget *m_pContent;            /* +0xec the question and the answers, in m_pScroll */
    QString m_answer;               /* +0xf0 "A" to "D" */
    QString m_analyse;              /* +0xf4 the test's analysis */
    tagNkbAttr *m_pList;            /* +0xf8 a copy of the tests */
    int m_count;                    /* +0xfc */
    int m_index;                    /* +0x100 the test shown */
};

#endif
