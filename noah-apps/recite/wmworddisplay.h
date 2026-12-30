/*
 * wmworddisplay.h: WMWordDisplay, the words of a group one after the other. Title bar buttons: next, previous, sound.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef WMWORDDISPLAY_H
#define WMWORDDISPLAY_H

#include <nmqwidget.h>

class NMQTextView;
class QLineEdit;
class QTimer;
struct T_ZNBDC_Entry;
struct tagWord;

class WMWordDisplay : public NMQWidget
{
    Q_OBJECT
public:
    WMWordDisplay(QWidget *parent = 0, const char *name = 0, WFlags f = WType_TopLevel | WStyle_Dialog, bool hasTaskBar = TRUE);
    ~WMWordDisplay();
    int init();
    void initWindow();
    void display(unsigned short method);
    void getWord(unsigned char grade, unsigned short group, int index, T_ZNBDC_Entry *entry);
    void procPrevWord();
    void procNextWord();
    QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button button);
    int GetButtonIntervalWidth(WindowDecorationInterface::Button button);
    QString GetButtonTip(WindowDecorationInterface::Button button);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void paintEvent(QPaintEvent *e);

public slots:
    void procTimeout();
    void procSound();

private:
    int m_index;                    /* +0xc8 the word, from 1 on */
    T_ZNBDC_Entry *m_entry;         /* +0xcc */
    tagWord *m_word;                /* +0xd0 its place in a dictionary (word book) */
    QString m_sound;                /* +0xd4 the word or the name of its sound; what has to be typed in */
    NMQTextView *m_view;            /* +0xd8 */
    QLineEdit *m_edit;              /* +0xdc WM_WORD only */
    QTimer *m_timer;                /* +0xe0 to the next word */
    QTimer *m_soundTimer;           /* +0xe4 reads the word aloud */
    unsigned char m_shown;          /* +0xe8 WM_EXPLAIN: the explanation is shown */
    int m_ticks;                    /* +0xec number of 300 ms for a word */
    int m_tick;                     /* +0xf0 */
#ifdef NOAH_HOST_PORT
    QString m_answer;               /* what has to be typed in: the word */
    bool m_learnt;                  /* the group is in the history */
#endif
};

#endif
