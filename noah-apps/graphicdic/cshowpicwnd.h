/*
 * cshowpicwnd.h: CShowPicWnd, a picture on the whole screen. Its objects
 * carry a number; a tap on one shows its name in English and Chinese and
 * speaks it. An object may have a picture of its own (CShowSubPicWnd).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 560); names are ours.
 */
#ifndef CSHOWPICWND_H
#define CSHOWPICWND_H

#include <nmqwidget.h>
#include <qtimer.h>
#include "gdglobal.h"

class CShowSubPicWnd;
class QLabel;
class QPixmap;
class QPushButton;

#define PIC_OBJECTS 15              /* most objects in a picture */
#define PIC_COLS    40              /* the picture in squares of 8 pixels */
#define PIC_ROWS    30

/* One object of the picture (144 bytes). In the file the fields follow each
   other without gaps, 74 bytes (see SetParam). */
struct PicObject {
    int x;                          /* +0 of its number, in squares */
    int y;                          /* +4 */
    unsigned int link;              /* +8 its own picture, 0: none */
    char name[62];                  /* +12 GBK */
    char name2[62];                 /* +74 */
    unsigned int soundOff;          /* +136 */
    unsigned short soundLen;        /* +140 */
};

struct PicParam {
    int num;
    PicObject object[PIC_OBJECTS];  /* +4 */
    unsigned char map[PIC_ROWS][PIC_COLS];  /* +0x874 the object in each square, 0: none */
    QPixmap *pixmap;                /* +0xd24 */
};

class CShowPicWnd : public NMQWidget
{
    Q_OBJECT
public:
    CShowPicWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CShowPicWnd();

public slots:
    void stopTTS();
    void procSound(char *text);
    virtual void show(INT32 classId, INT32 id);
    virtual void close();

protected slots:
    void OnBtnSoundClick();
    void closeEvent(QCloseEvent *e);
    void PlaySoundByTimer();
    void keyReleaseEvent(QKeyEvent *e);

private slots:
    void OnBtnSwitchClick();

protected:
    bool event(QEvent *e);
    bool eventFilter(QObject *o, QEvent *e);
    void paintEvent(QPaintEvent *e);

    void SetParam(unsigned char *data, unsigned int len);
    void DrawSignArea();
    void ShowExplainInfo();
    void ShowExplain(int index);
    void moveButton();
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
    void ShowPic();                 /* a new picture: draws and shows it */
    /* The picture is scaled to the window, centred; the numbers and the box
       keep their size. From the vendor's coordinates to the window's: */
    int PicX(int x) const { return m_picRect.x() + x * m_picRect.width() / 320; }
    int PicY(int y) const { return m_picRect.y() + y * m_picRect.height() / 240; }
    int BoxBottom() const { return m_bottom == 240 ? PicY(240) : PicY(0) + 40; }
    QRect m_picRect;
    class NoahPage *m_pPage;
#endif

    QLabel *m_pLabel;               /* +0xc8 the picture */
    QTimer m_soundTimer;            /* +0xcc PlaySoundByTimer */
    bool m_bTTS;                    /* +0xf8 not initialised, never set to TRUE (vendor) */
    bool m_bSelected;               /* +0xf9 an object is shown */
    int m_unused;                   /* +0xfc never used (vendor) */
    QPushButton *m_pBtnSound;       /* +0x100 */
    QPushButton *m_pBtnSwitch;      /* +0x104 to the object's own picture */
    QPixmap *m_pPixmap;             /* +0x108 the picture with the numbers */
    PicParam *m_pParam;             /* +0x10c */
    QString m_picDir;               /* +0x110 never read (vendor) */
    char m_name[256];               /* +0x114 never read (vendor) */
    int m_bottom;                   /* +0x214 lower edge of the name's box */
    unsigned int m_soundOff;        /* +0x218 */
    unsigned int m_soundLen;        /* +0x21c */
    CShowSubPicWnd *m_pSubPicWnd;   /* +0x220 made when first needed */
    unsigned int m_link;            /* +0x224 */
    unsigned int m_objectNum;       /* +0x228 */
    unsigned int m_curObject;       /* +0x22c from 1 on, 0: none */
};

#endif
