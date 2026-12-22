/*
 * answerresult.h: NKBAnswerResult, the box newstandard (新课标) shows for a
 * second after an answer in the test window: right or wrong.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0xec); names are ours.
 */
#ifndef ANSWERRESULT_H
#define ANSWERRESULT_H

#include <nmqdialog.h>
#include "nmcommonwidget.h"

class QLabel;

class NKBAnswerResult : public NMQDialog
{
    Q_OBJECT
public:
    NKBAnswerResult(int result, int n, bool b, QWidget *parent = 0, const char *name = 0);
    ~NKBAnswerResult();

protected slots:
    void procTimeOut();
    void initUIForShow();

private:
    int m_unusedD4;                 /* +0xd4 zeroed, never read (vendor) */
    int m_result;                   /* +0xd8 0: right, 1: wrong */
    int m_unusedDC;                 /* +0xdc the second and third argument, never read */
    bool m_unusedE0;                /* +0xe0 (vendor) */
    QLabel *m_pPicture;             /* +0xe4 */
    QLabel *m_pText;                /* +0xe8 */
};

#endif
