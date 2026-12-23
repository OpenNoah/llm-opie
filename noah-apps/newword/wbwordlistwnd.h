/*
 * wbwordlistwnd.h: WBWordListWnd, the words of one group: eight of them in a
 * list at the left with its own scroll bar, and the entry of the marked word
 * at the right. Enter (or a tap) opens the word in its dictionary.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef WBWORDLISTWND_H
#define WBWORDLISTWND_H

#include <nmqwidget.h>
#include <qlistbox.h>
#include <dictengine.h>

class QLabel;
class QScrollBar;
class WBListBox;
class NMQTextView;
struct WBWordListWndPrivate;

class WBWordListWnd : public NMQWidget
{
    Q_OBJECT
public:
    WBWordListWnd(QWidget *parent = 0, const char *name = 0);
    ~WBWordListWnd();
    /* Show the words of the group (GBK; the string is not copied). */
    void initWordList(char *group);
    QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button button);
    int GetButtonWidth(WindowDecorationInterface::Button button);
    QString GetButtonTip(WindowDecorationInterface::Button button);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);

protected slots:
    void procWordListClicked(QListBoxItem *item);
    void procValueChanged(int value);
    void procDeleteWord();
    void procNextWord();
    void procPrevWord();

private:
    QString getWordFromDicts(unsigned short index) const;
    void getContentFromDicts(unsigned short index);
    void refresh();
    void nextWord();
    void prevWord();

    QLabel *m_title;                /* +0xc8 the group's name */
    WBListBox *m_list;              /* +0xcc */
    NMQTextView *m_view;            /* +0xd0 */
    QLabel *m_count;                /* +0xd4 the number of words */
    QScrollBar *m_scroll;           /* +0xd8 */
    tagWord *m_words;               /* +0xdc malloc, m_total of them */
    unsigned short m_total;         /* +0xe0 */
    unsigned short m_index;         /* +0xe2 the marked word */
    int m_row;                      /* +0xe4 its row in the list */
    char *m_group;                  /* +0xe8 */
    bool m_unused;                  /* +0xec set TRUE only */
    WBWordListWndPrivate *d;        /* +0xf0 never deleted */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
