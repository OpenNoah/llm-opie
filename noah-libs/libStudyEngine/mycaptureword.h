/*
 * mycaptureword.h: MyCaptureWord, the popup that looks up a word selected in
 * StudyDisplay (新英汉 for English, 现代汉语 for Chinese), with title-bar buttons
 * to save the word to the word book and speak it. A changed copy of
 * libCaptureWord's CaptureWord (248 bytes): no 成语 lookup, the two search
 * buttons are disabled. The member and parameter names are ours.
 */
#ifndef MYCAPTUREWORD_H
#define MYCAPTUREWORD_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqdialog.h>

class NMQTextView;
struct MyCaptureWordInfo;

class MyCaptureWord : public NMQDialog
{
    Q_OBJECT
public:
    /* word: the selection (cut to 32 characters). pos: where it was selected;
       the popup goes below it, or above it near the bottom of the screen.
       rect is stored but not used. */
    MyCaptureWord(const QString &word, const QRect &rect, const QPoint &pos,
                  QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~MyCaptureWord();

    /* Title-bar buttons 4..7: search all (souci, disabled), search sentences
       (souju, disabled), save to the word book, speak. */
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected slots:
    void procAppQuit();                             /* closes the engines */

private:
    void showWordDetail();
    void addToWorkbook();

    NMQTextView *m_view;            /* +0xd4 the entry */
    QString m_word;                 /* +0xd8 */
    QRect m_rect;                   /* +0xdc */
    QPoint m_pos;                   /* +0xec */
    MyCaptureWordInfo *m_info;        /* +0xf4 the entry found (never freed) */
};

#endif
