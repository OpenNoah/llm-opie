/*
 * zjgsanswerresult.h: ZJGSAnswerResult, a message with a picture that closes itself after a second.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef ZJGSANSWERRESULT_H
#define ZJGSANSWERRESULT_H

#include <nmqdialog.h>

class QLabel;

enum T_Dlg_Type { DLG_RIGHT, DLG_ERROR, DLG_PROMPT, DLG_QUERY, DLG_CHINESE };

class ZJGSAnswerResult : public NMQDialog
{
    Q_OBJECT
public:
    /* score: the points won or lost; ok: FALSE if there are no points left for the help. */
    ZJGSAnswerResult(T_Dlg_Type type, int score, bool ok, QWidget *parent = 0, const char *name = 0);
    ~ZJGSAnswerResult();

protected slots:
    void procTimeOut();
    void initUIForShow(const T_Dlg_Type type);

private:
    int m_unused;                           /* +212 */
    int m_score;                            /* +216 */
    bool m_ok;                              /* +220 */
    QLabel *m_pPicture;                     /* +224 */
    QLabel *m_pText;                        /* +228 */
};

#endif
