/*
 * hrmainwindow.h: HRMainWindow, the window of 回顾 (lsjl): ten words of the
 * history in a list at the left, a scroll bar over the whole history and the
 * entry of the marked word at the right. Enter (or a tap) opens the word in
 * its dictionary.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef HRMAINWINDOW_H
#define HRMAINWINDOW_H

#include <nmqwidget.h>
#include <qlistbox.h>
#include <dictengine.h>

class QScrollBar;
class NMQTextView;

class HRMainWindow : public NMQWidget
{
    Q_OBJECT
public:
    HRMainWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~HRMainWindow();

    int GetButtonWidth(WindowDecorationInterface::Button button);
    QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button button);
    int GetButtonIntervalWidth(WindowDecorationInterface::Button button);
    QString GetButtonTip(WindowDecorationInterface::Button button);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    bool eventFilter(QObject *o, QEvent *e);

private:
    void displayWordList();
    void displayWordContent();
    QString getWordFromDicts(unsigned short row) const;
    void getContentFromDicts(unsigned short row);
    void nextWord();
    void prevWord();
    void nextPage();
    void prevPage();
    void refresh();
    void reload();
    void procDeleteAll();

public slots:
    void procValueChanged(int value);
    void procSliderReleased();
    void procNextLine();
    void procPrevLine();
    void procNextPage();
    void procPrevPage();
    void procReceiveMessage(const QString &word);
    void procSelectionChanged();
    void procPressed(QListBoxItem *item);

private:
    QListBox *m_list;               /* +0xc8 */
    NMQTextView *m_view;            /* +0xcc */
    QScrollBar *m_scroll;           /* +0xd0 */
    unsigned short m_total;         /* +0xd4 number of words in the history */
    HRWord *m_words;                /* +0xd8 malloc, the words shown (ROWS) */
    unsigned short m_first;         /* +0xdc index of the first word shown */
    short m_row;                    /* +0xde the marked row */
    QString m_unused;               /* +0xe0 */
    bool m_ready;                   /* +0xe4 FALSE while nextWord or prevWord runs */
#ifdef NOAH_HOST_RESIZE
    int rows() const;
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
