/*
 * cbanswerresult.h: CBAnswerResult, the box that says for a second
 * whether an exam answer was right (236 bytes). An older version of
 * libStudyEngine's StudyAnswerResult.
 */
#ifndef CBANSWERRESULT_H
#define CBANSWERRESULT_H

#include <nmqdialog.h>

class QLabel;

class CBAnswerResult : public NMQDialog
{
    Q_OBJECT
public:
    enum { Right = 0, Wrong = 1 };

    /* seconds and flag are stored but not used. */
    CBAnswerResult(int result, int seconds, bool flag, QWidget *parent = 0,
                      const char *name = 0);
    ~CBAnswerResult();

protected slots:
    void procTimeOut();
    void initUIForShow();

private:
    int m_unused;                   /* +0xd4 */
    int m_result;                   /* +0xd8 */
    int m_seconds;                  /* +0xdc */
    bool m_flag;                    /* +0xe0 */
    QLabel *m_picture;              /* +0xe4 */
    QLabel *m_text;                 /* +0xe8 */
};

#endif
