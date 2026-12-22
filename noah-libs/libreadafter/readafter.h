/*
 * readafter.h: libreadafter, the read-after dialog (speak a word, record the
 * user, play the recording back) that newecdic and gradedic open. The library
 * ships without a header: the class follows the library's symbols, vtable,
 * metaobject and code (sizeof 264 from the vendor's operator new); the names
 * of members, parameters and enumerators are ours.
 *
 * The apps see only the part they use (the constructor, destructor, setMode
 * and readWord(QString)) and the object's size; the full class is declared
 * when READAFTER_LIBRARY is defined (the library's Makefile). The extra
 * declarations add no virtual functions, so the layout and vtable are the
 * same either way. Declaring everything to the apps changed newtech's
 * NTDisplay::GetButtonImage (notes 21, "Declaration-count effect").
 */
#ifndef READAFTER_H
#define READAFTER_H

#include <nmqdialog.h>

class QTimer;
class QGridLayout;
class QLabel;
class ColorProcessBar;

/* How speakword() finds the recording (names ours; newecdic and gradedic
   set MODE_2). */
enum Mode {
    MODE_0,                         /* SpeakwordByHeadword(word) */
    MODE_1,                         /* SpeakwordByLongmanIndex(index); readWord(uint) sets it */
    MODE_2                          /* SpeakwordByMp3Name(word in GBK) */
};

class ReadAfter : public NMQDialog
{
    Q_OBJECT
public:
    ReadAfter(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~ReadAfter();
    void setMode(Mode mode);
    void readWord(const QString &word);
#ifdef READAFTER_LIBRARY
    void readWord(unsigned int index);
    void cancel();
    void redo();
    void score();
    void askAction();
    void stopPlayRecord();

protected:
    virtual bool event(QEvent *e);
    void init();
    void speakword();
    void record();
    void stopRecord();
    void playTape();
    void playRecord();

protected slots:
    void accept();
    void procSpeakwordCheck();
    void procRecordTimeout();
    void procPlaywaveCheck();
    void progProgressChanged();
    void procAppQuit();

private:
    uchar m_speakInit;              /* +0xd2 Speakword_Init succeeded (never read); a uchar,
                                       not bool: the byte-store scheduling needs it */
    QString m_word;                 /* +0xd4 */
    unsigned int m_index;           /* +0xd8 Longman index (MODE_1) */
    unsigned int m_time;            /* +0xdc 3 x the last play time (ms): recording length */
    uchar m_cancelled;              /* +0xe0 (uchar, as m_speakInit) */
    Mode m_mode;                    /* +0xe4 */
    QTimer *m_recordTimer;          /* +0xe8 recording length -> procRecordTimeout */
    QTimer *m_speakTimer;           /* +0xec 100 ms -> procSpeakwordCheck */
    QTimer *m_playTimer;            /* +0xf0 200 ms -> procPlaywaveCheck */
    QTimer *m_progressTimer;        /* +0xf4 m_time/30 -> progProgressChanged */
    int m_state;                    /* +0xf8 0 speaking, 1 recording, 2 speaking again,
                                       3 playing the recording, 4 done */
    QGridLayout *m_layout;          /* +0xfc */
    ColorProcessBar *m_bar;         /* +0x100 */
    QLabel *m_label;                /* +0x104 */
#else
private:
    char m_priv[264 / 4 * sizeof(void *) - sizeof(NMQDialog)];
#endif
};

#endif
