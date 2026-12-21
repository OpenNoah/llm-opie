/*
 * captureword.h: libCaptureWord, the popup that looks up a selected word
 * (新英汉 for English, 成语 or 现代汉语 for Chinese) and shows the entry, with
 * title-bar buttons to search all dictionaries, search sentences, save the word
 * to the word book and speak it. The library ships without a header: the class
 * follows the library's symbols, vtable and code (248 bytes), the member and
 * parameter names are ours.
 */
#ifndef CAPTUREWORD_H
#define CAPTUREWORD_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqdialog.h>

class NMQTextView;
struct CaptureWordInfo;

class CaptureWord : public NMQDialog
{
    Q_OBJECT
public:
    /* word: the selection (cut to 32 characters). pos: where it was selected;
       the popup goes below it, or above it near the bottom of the screen.
       rect is stored but not used. */
    CaptureWord(const QString &word, const QRect &rect, const QPoint &pos,
                QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~CaptureWord();

    /* Title-bar buttons 4..7: search all (souci), search sentences (souju),
       save to the word book, speak. */
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    virtual void keyPressEvent(QKeyEvent *e);       /* F5: speak */

protected slots:
    void procAppQuit();                             /* closes the engines */

private:
    void showWordDetail();
    void addToWorkbook();

    NMQTextView *m_view;            /* +0xd4 the entry */
    QString m_word;                 /* +0xd8 */
    QRect m_rect;                   /* +0xdc */
    QPoint m_pos;                   /* +0xec */
    CaptureWordInfo *m_info;        /* +0xf4 the entry found (never freed) */
};

#endif
