/*
 * ReadOperationWnd.h: ReadOperationWnd, the reader: a page of the book, reading by itself,
 * the voice, bookmarks and the dictionary for a selected word.
 *
 * Reconstructed from the vendor binary (4956 bytes); member names are ours.
 */
#ifndef READOPERATIONWND_H
#define READOPERATIONWND_H

#include <qpoint.h>
#include <tts.h>
#include <dictmmap.h>
#include "AbstractWnd.h"
#include "CBottomBar.h"
#include "commonfuncs.h"

class QTimer;

typedef struct T_Speed {
    int words;
    unsigned int speed;
} T_Speed;

class ReadOperationWnd : public AbstractWnd
{
    Q_OBJECT
public:
    ReadOperationWnd(QWidget *parent = 0);
    ~ReadOperationWnd();
    E_WndFlag Flag();
    int Activate();
    int Unactivate();
    int GetCurrentPage();
    int GetReadMode();
    int GetFontSize();
    void Refresh();
    T_Speed GetSpeed();
    void SetReadProcess(int running);
    int GetReadProcess();
    int TransferFileName(T_FileInfo *info);
    void SetBookmark(T_Bookmark *bookmark);
    void SetFont(E_FontType size, INT32 color, INT32 background);
    void SetReadMode(E_ReadMode mode);
    void SetSpeedType(UINT32 speed, UINT32 words);
    void SaveBackCFG();
    void RestoreBackCFG();
    void ShowSettingWnd(T_TextRead *read);
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    QString GetButtonTip(WindowDecorationInterface::Button b);
    void ButtonClicked(WindowDecorationInterface::Button b);

public slots:
    void procBack();
    void procScrollBar(int value);
    void SetVoiceMode(INT32 mode);
    void procTextTimeOut();

private slots:
    void procFullScreen();
    void procModeSet();
    void procBookbookSet();
    void procVoiceSet();
    void procPlay();
    void procPause();
    void procStop();
    void procTimeOut();
    void procVoice();
    void BottomBarButtonClicked(E_BUTTONTYPE type);
    void SettingWndSettingChanged(int);
    void NMScrollBarValueChanged(int value);

protected:
    int InitConstructData();
    int FreeConstructData();
    void paintEvent(QPaintEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
    void timerEvent(QTimerEvent *e);
    void noahResized();
#endif
    void keyPressEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mouseDoubleClickEvent(QMouseEvent *e);
    void closeEvent(QCloseEvent *e)
    {
#ifdef NOAH_HOST_PORT             // the vendor hides the title then
        if (m_read.fullScreen == 1) {
            procFullScreen();
            return;
        }
#endif
        if (m_read.fullScreen == 1)
            return;
        procBack();
        e->accept();
    }
    void ReturnFileSelectWnd();
    void ShowBookmarkWnd(T_Bookmark *bookmarks);
    void LoadBookmark(UINT32 id, T_Bookmark *bookmarks);
    void LoadFile(char *name);
    void CheckBuffer(T_TextRead *read, int len);
    void ChangeBookMark(UINT32 row);
    void ChangFontLoad();
    bool IsRegionValid(const QPoint &p);
    void ShowCurrentPage();
    void ShowTotalPage();
    void goStartPage();
    void goEndPage();
    void goPrevPage();
    void goNextPage();
    void goTopLine();
    void goLastLine();
    void goNextLine();
    void PlayTTS();
    void StopTTS();
    void RepaintTitle();

private:
    int m_unusedC8[4];
    bool m_pressed;
    bool m_speaking;
    bool m_doubleClicked;
    INT32 m_voiceMode;                  /* 0: to the end, else this page only */
    TTSParam m_voice;                   /* never used */
    QPoint m_unusedF4;
    QPoint m_press;
    char *m_start;                      /* of the word selected */
    int m_startX;
    int m_startY;
    QPoint m_release;
    unsigned char *m_end;
    int m_endX;
    int m_endY;
    NM_RECT m_rect;
    int m_pressTime;
    int m_pressed_ms;
    bool m_newFile;
    bool m_newFont;
    bool m_stop;                        /* reading the rest of the file */
    T_FileInfo *m_info;
    T_TextRead m_read;
    T_Bookmark m_bookmarks[EB_BOOKMARKS];
    T_Bookmark *m_bookmark;             /* the one to go to */
    T_ReadCfg m_backup;
    int m_unusedF38;
    int m_unusedF3C;
    DictMap *m_map;                     /* the file */
    NMScrollBar *m_scroll;
    QTimer *m_timer;
    char m_word[1024];
    bool m_play;                        /* the settings changed */
    int m_unused1350;
    int m_offset;                       /* of the first row before the settings */
    CBottomBar *m_bar;
#ifdef NOAH_HOST_RESIZE
    int m_rowsWidth;                    /* the window's when the rows were made */
    int m_resizeTimer;
    int m_newRows;
#endif
};

#endif
