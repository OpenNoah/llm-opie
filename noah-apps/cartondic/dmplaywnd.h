/*
 * dmplaywnd.h: DMPlayWnd, the player of a word's cartoon: shows its pictures
 * one after the other (every 500 ms, from the start again at the end) with
 * its background music (mp3).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 188); names are ours.
 */
#ifndef DMPLAYWND_H
#define DMPLAYWND_H

#include <qevent.h>
#include <qpixmap.h>
#include <qwidget.h>

/* A picture (a file of a format Qt reads), in a list. Packed in the vendor's
   code (unaligned loads), as is DMSound. */
struct DMPic {
    int index;
    char *data;
    unsigned int len;
    DMPic *prev;
    DMPic *next;
} __attribute__((packed));

struct DMSound {
    unsigned char *data;
    unsigned int len;
} __attribute__((packed));

/* Carries the next picture from PlayVideo to customEvent. */
class PlayFlashEvent : public QCustomEvent
{
public:
    enum { Id = 1115 };
    PlayFlashEvent(QPixmap pix) : QCustomEvent(Id), m_pix(pix) {}
    QPixmap m_pix;                  /* +0x10 */
};

class DMPlayWnd : public QWidget
{
    Q_OBJECT
public:
    DMPlayWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~DMPlayWnd();

    void Play(unsigned int index);
    void Stop();
    void Pause();                   /* unused (vendor); name ours */
    void Resume();                  /* unused (vendor); name ours */
    void SetBGMusic(unsigned char on);
    void StartFlash();
    void GetPicListByIndex(unsigned int index);
    void GetSoundDataByIndex(unsigned int index);
    void PushOnePicStruct(char *data, unsigned int len);
    void FreePicStruct();

protected:
    bool event(QEvent *e);
    void timerEvent(QTimerEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);
    void customEvent(QCustomEvent *e);

private slots:
    void PlayAudio();
    void PlayVideo();

private:
    int m_videoTimer;               /* +0x9c 500 ms: PlayVideo */
    int m_audioTimer;               /* +0xa0 60 ms: PlayAudio */
    int m_flashTimer;               /* +0xa4 10 ms: StartFlash */
    unsigned char m_bMusic;         /* +0xa8 */
    bool m_bVideo;                  /* +0xa9 m_videoTimer runs */
    bool m_bAudio;                  /* +0xaa m_audioTimer runs */
    bool m_bFirst;                  /* +0xab the next picture is the first */
    DMPic *m_pHead_node;            /* +0xac (the vendor's name, from a message) */
    DMPic *m_pCur_node;             /* +0xb0 */
    DMPic *m_pTmp_node;             /* +0xb4 */
    DMSound *m_pSound;              /* +0xb8 */
};

#endif
