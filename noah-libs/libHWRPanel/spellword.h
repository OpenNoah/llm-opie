/* libHWRPanel.so: a word to spell letter by letter, for the English course pocketeng. The members' names are ours. */
#ifndef SPELLWORD_H
#define SPELLWORD_H

#include <qwidget.h>
#include <qstring.h>
#include <qtimer.h>

typedef unsigned short WORD;

class spellword : public QWidget
{
    Q_OBJECT
public:
    spellword(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~spellword();

    /* The next word; it starts hidden */
    void wordIntroduction(const char *word);
    /* Gives the next letter away */
    void useTip();
    /* Shows the rest; whether signalEndOfWord() follows */
    void revealAll(bool withSignal);
    void setMargin(int margin);
    /* The letters show in grey from the start */
    void setPrereveal(bool on);
    int getFontSize();
    int getWordSpace();
    int getLineSpace();
    int getWordHeight();
    int getWordWidth();
    int getTimeUsed();          /* milliseconds */
    int getTipsUsed();
    void startTimer();
    void stopTimer();
    void adjustSize();

signals:
    void signalEndOfWord();
    void signalBeginOfWord();

public slots:
    void receiveChar(WORD c);
    void sendEndOfWordSignal();
    void calctime();

protected:
    void paintEvent(QPaintEvent *e);
    void resizeEvent(QResizeEvent *e);

private:
    QRect getContentRect();

    QString m_word;
    unsigned int m_length;
    int m_pos;                  /* letters found */
    bool m_letterOnly;          /* paintEvent() has only one letter to paint */
    int m_tips;
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
    QTimer *m_timer;
    int m_ticks;                /* of 100 ms */
    bool m_begun;
    int m_fontSize;
    int m_wordSpace;
    int m_lineSpace;
    int m_wordHeight;
    int m_wordWidth;
    bool m_reveal;
    bool m_prereveal;
    bool m_withSignal;
};

#endif
