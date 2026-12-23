/*
 * myqfiledialog.h: the file translation of 双向翻译 (translate):
 * MyQfileDialog asks for the direction and the text file,
 * MyFileTranslateDialog shows the progress while a thread translates, and
 * MyTextbrowser shows (and saves) the result.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * member names are ours.
 */
#ifndef MYQFILEDIALOG_H
#define MYQFILEDIALOG_H

#include <qpixmap.h>
#include <qstring.h>
#include "nmqdialog.h"
#include <iostream>

class QLabel;
class QTimer;
class NMQTextView;
class NMFileBrowser;
class MySkinButton;
class nkMyTTS;

/* The progress window (sizeof 224). */
class MyFileTranslateDialog : public NMQDialog
{
    Q_OBJECT
public:
    MyFileTranslateDialog(int w, int h, QWidget *parent = 0, const char *name = 0,
                          bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~MyFileTranslateDialog();

protected:
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    QLabel *m_label;            /* +0xd4 */
    QLabel *m_percent;          /* +0xd8 */
    QTimer *m_timer;            /* +0xdc */
#ifdef NOAH_HOST_PORT
    bool m_running;             /* the thread was started */
#endif

public slots:
    void perform();
};

/* The result window (sizeof 232). */
class MyTextbrowser : public NMQDialog
{
    Q_OBJECT
public:
    MyTextbrowser(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0,
                  bool hasTaskBar = FALSE);
    ~MyTextbrowser();

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    void checkForSound();

    char *m_speech;             /* +0xd4 the text being read aloud */
    nkMyTTS *m_tts;             /* +0xd8 */
    NMQTextView *m_view;        /* +0xdc */
    void *m_unused[2];          /* +0xe0 */

signals:
    void clickClose();
};

/* The window with the direction buttons (sizeof 368). */
class MyQfileDialog : public NMQDialog
{
    Q_OBJECT
public:
    MyQfileDialog(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0,
                  bool hasTaskBar = FALSE);
    ~MyQfileDialog();

    enum Choice { E2C = 1, C2E = 2, Quit = 3 };

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void toDrawXiahHua(int button, bool normal);
    void choiceFile();
    void checkForTran();
    void seeTranslateResult();

    MySkinButton *m_btnE2C;     /* +0xd4 */
    MySkinButton *m_btnC2E;     /* +0xd8 */
    MySkinButton *m_btnQuit;    /* +0xdc */
    int m_progressW;            /* +0xe0 */
    int m_progressH;            /* +0xe4 */
    unsigned int m_w;           /* +0xe8 200 */
    unsigned int m_h;           /* +0xec 130 */
    NMFileBrowser *m_browser;   /* +0xf0 */
    MyTextbrowser *m_result;    /* +0xf4 */
    QPixmap m_pmDisabled;       /* +0xf8 never loaded */
    QPixmap m_pmE2C;            /* +0x108 ecf.png */
    QPixmap m_pmE2CSel;         /* +0x118 ecf_click.png */
    QPixmap m_pmC2E;            /* +0x128 cef.png */
    QPixmap m_pmC2ESel;         /* +0x138 cef_click.png */
    QPixmap m_pmQuit;           /* +0x148 quit.png */
    QPixmap m_pmQuitSel;        /* +0x158 quit_click.png */
    int m_current;              /* +0x168 Choice */
    int m_rest;                 /* +0x16c height left below the buttons, not used */

public slots:
    void choice_e2c();
    void choice_c2e();
    void choice_exit();
    void endOpenFile();
    void closeSelf();
};

#endif
