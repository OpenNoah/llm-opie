/*
 * myqfiledialog.cpp: MyQfileDialog, MyFileTranslateDialog and MyTextbrowser
 * (see myqfiledialog.h), and the file translation itself.
 *
 * Reconstructed from the vendor binary.
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/vfs.h>
#include <unistd.h>
#include "myqfiledialog.h"
#include <qfileinfo.h>
#include <qimage.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include "formtextdefin.h"
#include "myskinbutton.h"
#include "mytts.h"
#include "nmfilebrowser.h"
#include "nmgui.h"
#include "transengine.h"
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <limits.h>
#include <semaphore.h>

/* The thread that translates, and that it has opened its file: till then
   the window waits, as the path is mapped with QStrings, which two threads
   must not use at a time. */
static pthread_t s_thread;
static sem_t s_opened;
#endif

#define PICS "pics/np1000/translate/"

/* State shared by the windows and the translating thread. */
int fileTranType;               /* 1 English to Chinese, 2 Chinese to English */
int readFileLeng;
QString readFile;               /* the chosen file */
unsigned char *strSave;         /* the translation (GBK) */
unsigned char *strRead;         /* the file's contents */
int prog;                       /* percent done */
int tranState;                  /* 1 while the progress window is open */
QTextCodec *codec = QTextCodec::codecForName("GBK");

/* Copies GBK text, a line end becoming <br>. */
void txtToRichTxt(unsigned char *src, unsigned char *dst)
{
    int i = 0;
    int n = 0;
    while (src[i]) {
        if (src[i] > 0x80) {
            dst[n++] = src[i++];
            dst[n++] = src[i++];
            continue;
        }
        if (src[i] == '\r' && src[++i] != '\n')
            ;
        if (src[i] == '\n') {
            i++;
            strcat((char *)dst, "<br>");
            n += 4;
            continue;
        }
        dst[n++] = src[i++];
    }
}

/* Copies GBK text without its <br> marks. */
void richTxtToTxt(unsigned char *src, unsigned char *dst)
{
    int i = 0;
    while (src[i]) {
        if (src[i] > 0x80) {
            *dst++ = src[i++];
            *dst++ = src[i++];
        } else if (src[i] == '<' && src[i + 1] == 'b' && src[i + 2] == 'r' && src[i + 3] == '>') {
            i += 4;
        } else {
            *dst++ = src[i++];
        }
    }
}

/* Vendor bug: the bytes are counted in an int, a disk with 2 GB free or more
   gives a wrong (often negative) number. */
int GetDiskFreeSize(const char *path)
{
    struct statfs st;
#ifndef NOAH_NO_SYNC            /* host builds: no file system flush */
    sync();
    system("cat /proc/jz/ssfdc");
#endif
    if (statfs(NOAH_PATH_C(path), &st) == 0)
#ifdef NOAH_HOST_PORT
    {
        const double size = (double)st.f_bsize * st.f_bavail;
        return size > INT_MAX ? INT_MAX : (int)size;
    }
#else
        return st.f_bsize * st.f_bfree;
#endif
    return -1;
}

#ifdef NOAH_HOST_PORT
/* Up to 4000 bytes of GBK text: whole lines, if there is none whole sentences. */
static int nextPart(const unsigned char *text, int len)
{
    int line = 0, sentence = 0, i = 0;
    while (i < len && i < 4000) {
        const int c = text[i];
        if (c > 0x80 && i + 1 < len) {
            const int c2 = c << 8 | text[i + 1];
            i += 2;
            if (c2 == 0xa1a3 || c2 == 0xa3a1 || c2 == 0xa3bf || c2 == 0xa3bb)   /* 。！？； */
                sentence = i;
            continue;
        }
        i++;
        if (c == '\n')
            line = i;
        else if (c == ' ' && i > 1 && strchr(".!?;", text[i - 2]))
            sentence = i;
    }
    return i >= len ? len : line ? line : sentence ? sentence : i;
}

/* Translates src into dst, part by part. */
static void translateParts(const unsigned char *src, int len, unsigned char *dst, unsigned int size)
{
    const bool toChinese = fileTranType == 1;
    len = strlen((const char *)src);
    unsigned int n = 0;
    for (int pos = 0; pos < len && tranState == 1;) {
        const int l = nextPart(src + pos, len - pos);
        QCString part((const char *)src + pos, l + 1);
        char *result = noahTranslate(toChinese, part);
        const unsigned int m = result ? strlen(result) : 0;
        if (!result || n + m >= size) {
            free(result);
            return;
        }
        memcpy(dst + n, result, m + 1);
        n += m;
        free(result);
        pos += l;
        if (pos < len)
            prog = (int)(pos * 99.0 / len);
    }
    if (tranState == 1)
        prog = 100;
}
#else
/* Translates src sentence by sentence. Vendor bug: the sentence buffer has no
   limit, 2048 bytes of letters and spaces without a mark run over it. */
int translatefileE2C(unsigned char *src, unsigned long len, unsigned char *dst, unsigned long size)
{
    char path[256];
    strcpy(path, getenv("OPIEDIR"));
    if (path[0] && path[strlen(path) - 1] != '/')
        strcat(path, "/");
    strcat(path, "data/sxfy/dict/");
    if (IniTTranstarEC(path) != 0) {
        if (strRead)
            delete [] strRead;
        strRead = 0;
        if (dst)
            delete [] dst;
        return 0;
    }
    unsigned char in[2048];
    char out[2048];
    unsigned long pos = 0;
    while (pos < len && tranState == 1) {
        memset(in, 0, sizeof(in));
        memset(out, 0, sizeof(out));
        int n = 0;
        while (pos < len && tranState == 1) {
#ifndef __mips__
            if (n + 3 > (int)sizeof(in))
                break;
#endif
            if ((signed char)src[pos] < 0) {
                if (n == 0) {
                    in[n] = src[pos++];
                    in[n + 1] = src[pos++];
                }
                break;
            }
            if (src[pos] == '\r')
                in[n++] = src[pos++];
            in[n] = src[pos++];
            unsigned char c = src[pos - 1];
            if (c >= '0') {
                if ((c > '9' && c < 'A') || (c > 'Z' && c < 'a') || c > 'z')
                    break;
            } else if (c != '\'' && c != '-' && c != ' ' && c != '\r' && c != '\n')
                break;
            n++;
        }
        memset(out, 0, sizeof(out));
        if ((signed char)in[0] < 0)
            strcpy(out, (char *)in);
        else if (TranEtoCTextFlow((char *)in, out, sizeof(out), 13989) == 0)
            break;
        prog = pos * 100 / len;
        if (strlen(out) + strlen((char *)dst) > size)
            break;
        strcat((char *)dst, out);
    }
    FreeTTranstarEC();
    if (tranState == 0)
        return 0;
    if (pos == len) {
        prog = 100;
        return 1;
    }
    return 0;
}

/* Translates src in runs of Chinese (up to a mark) and of ASCII text; the
   latter are copied. */
int translatefileC2E(unsigned char *src, unsigned long len, unsigned char *dst, unsigned long size)
{
    char path[256];
    strcpy(path, getenv("OPIEDIR"));
    if (path[0] && path[strlen(path) - 1] != '/')
        strcat(path, "/");
    strcat(path, "data/sxfy/dict/");
    if (MulTranInit(1, path) < 0) {
        if (strRead)
            delete [] strRead;
        strRead = 0;
        if (dst)
            delete [] dst;
        return 0;
    }
    unsigned char in[2048];
    char out[2048];
    unsigned long pos = 0;
    while (pos < len && tranState == 1) {
        memset(in, 0, 512);
        memset(out, 0, sizeof(out));
        bool chinese = FALSE;
        unsigned int n = 0;
        while (pos < len && tranState == 1) {
            if ((signed char)src[pos] < 0) {
                if (n != 0 && (!chinese || n + 2 >= 512))
                    break;
                in[n] = src[pos];
                pos++;
                in[n + 1] = src[pos];
                pos++;
                if (src[pos - 2] >= 0xa1 && src[pos - 2] <= 0xa9)
                    break;
                n += 2;
                chinese = TRUE;
            } else {
                if (chinese || n + 1 >= 512)
                    break;
                in[n] = src[pos];
                pos++;
                n++;
            }
        }
        memset(out, 0, sizeof(out));
        if (in[0] > 0x80) {
            if (MulTranStr((char *)in, out, 1, 0) < 0)
                break;
        } else {
            strcpy(out, (char *)in);
        }
        prog = pos * 100 / len;
        if (strlen(out) + strlen((char *)dst) > size)
            break;
        strcat((char *)dst, out);
    }
    MulTranExit();
    if (tranState == 0)
        return 0;
    if (pos == len) {
        prog = 100;
        return 1;
    }
    return 0;
}
#endif

/* The thread. Vendor quirks: the last byte of strRead stays unset, and the file
   is read without checking fopen. */
void *translatefile(void *)
{
    if (strRead) {
        delete [] strRead;
        strRead = 0;
    }
    if (strSave) {
        delete [] strSave;
        strSave = 0;
    }
    strRead = new unsigned char[readFileLeng + 1];
#ifdef NOAH_HOST_PORT
    memset(strRead, 0, readFileLeng + 1);
#else
    memset(strRead, 0, readFileLeng);
#endif
    FILE *fp = fopen(NOAH_PATH_C(readFile.latin1()), "rb");
#ifdef NOAH_HOST_PORT
    if (!fp) {
        tranState = 0;
        sem_post(&s_opened);
        return 0;
    }
#endif
    fread(strRead, readFileLeng, 1, fp);
    fclose(fp);
#ifdef NOAH_HOST_PORT
    sem_post(&s_opened);
#endif
    unsigned int size = readFileLeng * 10 + 100;
#ifdef NOAH_HOST_PORT
    strSave = new unsigned char[size + 4];
#else
    strSave = new unsigned char[size];
#endif
    if (strSave) {
        memset(strSave, 0, size);
#ifdef NOAH_HOST_PORT
        translateParts(strRead, readFileLeng, strSave, size);
#else
        if (fileTranType == 1)
            translatefileE2C(strRead, readFileLeng, strSave, size);
        else
            translatefileC2E(strRead, readFileLeng, strSave, size);
#endif
    }
#ifdef NOAH_HOST_PORT
    if (prog != 100)
        tranState = 0;          /* failed: close the window */
#endif
#if __GNUC__ > 4 || defined(__clang__)
    return 0;                   /* not set on the device; the thread is not joined */
#endif
}

MyFileTranslateDialog::MyFileTranslateDialog(int w, int h, QWidget *parent, const char *name,
                                             bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    QPixmap pm;                 /* vendor: not used */
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    tranState = 1;
    strSave = 0;
    prog = 0;
    formTextDefin text(1);
    setCaption(text.title);
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(0, QRect((320 - w) / 2, (220 - h) / 2, w, h)));
#else
    setGeometry((320 - w) / 2, (220 - h) / 2, w, h);
#endif
    m_label = new QLabel(this);
    m_label->setGeometry(w / 10, h / 7 * 3, w / 2, h / 5);
    m_label->setText(codec->toUnicode("翻译进度"));
    m_percent = new QLabel(this);
    m_percent->setGeometry(w / 10 + w / 2, h / 7 * 3, 40, h / 5);
#ifdef NOAH_HOST_PORT
    m_timer = new QTimer(this);
    sem_init(&s_opened, 0, 0);
    m_running = pthread_create(&s_thread, 0, translatefile, 0) == 0;
    if (m_running) {
        while (sem_wait(&s_opened) != 0)
            ;
        connect(m_timer, SIGNAL(timeout()), this, SLOT(perform()));
        m_timer->start(50);
    }
#else
    pthread_t thread;
    if (pthread_create(&thread, 0, translatefile, 0) == 0) {
        m_timer = new QTimer(this);
        connect(m_timer, SIGNAL(timeout()), this, SLOT(perform()));
        m_timer->start(0);
    }
#endif
    qt_vendor_reserved = TRUE;
}

MyFileTranslateDialog::~MyFileTranslateDialog()
{
#ifdef NOAH_HOST_PORT
    if (m_running) {            /* the engines can do one text at a time */
        tranState = 0;
        pthread_join(s_thread, 0);
    }
#endif
}

/* Closing the window early makes the thread stop after its sentence. */
void MyFileTranslateDialog::closeEvent(QCloseEvent *e)
{
    tranState = 0;
    QDialog::closeEvent(e);
}

void MyFileTranslateDialog::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape)
        close();
    else
        QDialog::keyPressEvent(e);
}

void MyFileTranslateDialog::perform()
{
    m_percent->setText(QString::number(prog) + "%");
    if (tranState != 0) {
        if (prog != 100)
            return;
    } else if (prog != 100) {
        m_timer->stop();
        close();
        return;
    }
    m_percent->setText(QString::number(100) + "%");
    tranState = 0;
    m_timer->stop();
    close();
}

/* Writes the translation next to the source file, as <name>.noah.txt. */
void saveTranslateResult()
{
    QString message;
    QString file = readFile;
    file = file.insert(readFile.length() - 4, ".noah");
    formTextDefin text(1);
    if ((unsigned int)GetDiskFreeSize("/mnt/UsrDisk/") < 0x100000) {
        QMessageBox box(text.title, text.noSpace, QMessageBox::Warning,
                        QMessageBox::Yes | QMessageBox::Default, 0, 0);
        box.setTextFormat(Qt::RichText);
        box.exec();
        return;
    }
    bool isNew = TRUE;
    FILE *fp = fopen(NOAH_PATH_C(file.latin1()), "r");
    if (fp) {
        fclose(fp);
        message = file;
        message.replace(0, 12, QString("我的磁盘"));
        message += QString("\n");
        message = codec->toUnicode(message.latin1());
        message += text.exists;
        QMessageBox box(text.title, message, QMessageBox::Warning,
                        QMessageBox::Yes | QMessageBox::Default, QMessageBox::No, 0);
        box.setTextFormat(Qt::RichText);
        if (box.exec() == QMessageBox::No)
            return;
        isNew = FALSE;
    }
    fp = fopen(NOAH_PATH_C(file.latin1()), "w");
    if (fp) {
        fputs((char *)strSave, fp);
        fclose(fp);
        if (isNew) {
            message = file;
            message.replace(0, 12, QString("我的磁盘"));
            message += QString("\n");
            message = codec->toUnicode(message.latin1());
            message += text.saved;
            QMessageBox box(text.title, message, QMessageBox::Warning,
                            QMessageBox::Yes | QMessageBox::Default, 0, 0);
            box.setTextFormat(Qt::RichText);
            box.exec();
        }
    } else {
        QMessageBox box(text.title, text.cannotWrite, QMessageBox::Warning,
                        QMessageBox::Ok | QMessageBox::Default, 0, 0);
        box.setTextFormat(Qt::RichText);
        box.exec();
    }
}

MyTextbrowser::MyTextbrowser(QWidget *parent, const char *name, bool modal, WFlags f,
                             bool hasTaskBar)
    : NMQDialog(parent, name, modal, f | WType_TopLevel | WStyle_NoBorderEx | WRepaintNoErase,
                hasTaskBar)
{
    setWFlags(WStyle_ContextHelp);
    SetCustomButtons(1);
    int lines = 0;
    int i = 0;
    while (strSave[i]) {
        if (strSave[i] == '\n')
            lines++;
        i++;
    }
    int len = i + 100;
    len += lines * 4;
    unsigned char *rich = new unsigned char[len];
    memset(rich, 0, len);
    txtToRichTxt(strSave, rich);
    formTextDefin text(1);
    setCaption(text.resultTitle);
    clearWFlags(WStyle_Minimize);
    prog = 0;
    qt_vendor_reserved = TRUE;
    QFont font;
    font.setPointSize(16);
    setGeometry(0, 0, 320, 214);
    setBackgroundMode(PaletteBase);
    QLabel *back = new QLabel(this);
    back->setFrameStyle(0);
    QPalette backPal = back->palette();
    backPal.setColor(QColorGroup::Foreground, QColor(49, 87, 191));
    back->setPalette(backPal);
    back->setGeometry(0, 0, 320, 214);
    m_view = new NMQTextView(back);
    m_view->setGeometry(0, 0, back->width(), back->height());
    m_view->setTextFormat(RichText);
    m_view->setFrameStyle(0);
    m_view->setFont(font);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setText(codec->toUnicode((char *)rich));
    QPalette pal = m_view->palette();
    pal.setColor(QColorGroup::Highlight, m_view->colorGroup().base());
    pal.setColor(QColorGroup::HighlightedText, m_view->colorGroup().text());
    m_view->setPalette(pal);
#ifdef NOAH_HOST_RESIZE
    NoahPage *page = new NoahPage(this);
    page->add(back, 0, 0, NoahPage::End, NoahPage::End);
    page->add(m_view, 0, 0, NoahPage::End, NoahPage::End);
    noahShowPage(this);
#else
    QWidget::showMaximized();
#endif
    if (rich)
        delete [] rich;
    m_tts = new nkMyTTS;
    m_speech = 0;
    saveTranslateResult();
}

MyTextbrowser::~MyTextbrowser()
{
    if (m_tts)
        delete m_tts;
    m_tts = 0;
    if (m_speech) {
        delete [] m_speech;
        m_speech = 0;
    }
    if (strRead) {
        delete [] strRead;
        strRead = 0;
    }
    if (strSave) {
        delete [] strSave;
        strSave = 0;
    }
}

void MyTextbrowser::closeEvent(QCloseEvent *e)
{
    m_tts->soundStop();
    emit clickClose();
    QDialog::closeEvent(e);
}

bool MyTextbrowser::event(QEvent *e)
{
    if (e->type() == QEvent::WindowDeactivate)
        m_tts->soundStop();
    else
        NMQDialog::event(e);
    return TRUE;
}

/* Reads the visible part of the translation aloud, or stops. */
void MyTextbrowser::checkForSound()
{
    if (m_tts->m_playing) {
        m_tts->soundStop();
        return;
    }
    QString s;
    m_tts->soundStop();
    s = m_view->visibleText();
    unsigned int n = s.length();
    if (n == 0)
        return;
    if (m_speech) {
        delete [] m_speech;
        m_speech = 0;
    }
    unsigned int len = n * 2 + 1;
    unsigned char *tmp = new unsigned char[len];
    memset(tmp, 0, len);
    m_speech = new char[len];
    memset(m_speech, 0, len);
    strcpy((char *)tmp, codec->fromUnicode(s));
    richTxtToTxt(tmp, (unsigned char *)m_speech);
    if (tmp)
        delete [] tmp;
    m_tts->soundStart(m_speech);
}

void MyTextbrowser::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case 0x104e:                /* the device's read aloud key */
        checkForSound();
        break;
    case Key_Escape:
        m_tts->soundStop();
        close();
        break;
    default:
        QDialog::keyPressEvent(e);
        break;
    }
}

void MyTextbrowser::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (b == 4)
        checkForSound();
}

QImage MyTextbrowser::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString file;
    bool clicked = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    if (b == 4)
        file += QString(clicked ? "tts_clk.png" : "tts.png");
    return QImage(QPEApplication::qpeDir() + PICS + file);
}

MyQfileDialog::MyQfileDialog(QWidget *parent, const char *name, bool modal, WFlags f,
                             bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    formTextDefin text(1);
    clearWFlags(WStyle_Minimize);
    setWFlags(WStyle_ContextHelp);
    m_pmE2C.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + "ecf.png"));
    m_pmE2CSel.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + "ecf_click.png"));
    m_pmC2E.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + "cef.png"));
    m_pmC2ESel.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + "cef_click.png"));
    m_pmQuit.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + "quit.png"));
    m_pmQuitSel.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + "quit_click.png"));
    m_w = 200;
    m_h = 130;
    setCaption(text.title);
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parent, QRect((320 - m_w) / 2, (220 - m_h) / 2, m_w, m_h)));
#else
    setGeometry((320 - m_w) / 2, (220 - m_h) / 2, m_w, m_h);
#endif
    m_btnE2C = 0;
    m_btnC2E = 0;
    m_btnQuit = 0;

    m_btnE2C = new MySkinButton("E2C", this, m_pmE2C, m_pmE2CSel, m_pmDisabled);
    connect(m_btnE2C, SIGNAL(pressed()), this, SLOT(choice_e2c()));
    m_btnE2C->setFocusPolicy(NoFocus);
    m_btnE2C->setGeometry(m_w / 2 - m_pmE2C.width() / 2, 10, m_pmE2C.width(), m_pmE2C.height());
    m_btnC2E = new MySkinButton("C2E", this, m_pmC2E, m_pmC2ESel, m_pmDisabled);
    connect(m_btnC2E, SIGNAL(pressed()), this, SLOT(choice_c2e()));
    m_btnC2E->setFocusPolicy(NoFocus);
    m_btnC2E->setGeometry(m_w / 2 - m_pmC2E.width() / 2, m_pmE2C.height() + 20,
                          m_pmC2E.width(), m_pmC2E.height());
    m_btnQuit = new MySkinButton("f2f", this, m_pmQuit, m_pmQuitSel, m_pmDisabled);
    connect(m_btnQuit, SIGNAL(pressed()), this, SLOT(choice_exit()));
    m_btnQuit->setFocusPolicy(NoFocus);
    m_btnQuit->setGeometry(m_w / 2 - m_pmQuit.width() / 2, m_pmE2C.height() + m_pmC2E.height() + 30,
                           m_pmQuit.width(), m_pmQuit.height());

    toDrawXiahHua(E2C, FALSE);
    toDrawXiahHua(C2E, TRUE);
    toDrawXiahHua(Quit, TRUE);
    m_current = E2C;
    qt_vendor_reserved = TRUE;
    m_rest = m_h - 20 - m_pmE2C.height() * 3;
    m_progressW = m_w;
    m_progressH = m_h;
    m_browser = 0;
    m_result = 0;
}

MyQfileDialog::~MyQfileDialog()
{
    if (m_browser) {
        delete m_browser;
        m_browser = 0;
    }
}

/* As MainWindow::toDrawXiahHua. */
void MyQfileDialog::toDrawXiahHua(int button, bool normal)
{
    switch (button) {
    case E2C:
        if (normal)
            m_btnE2C->m_normal = m_pmE2C;
        else
            m_btnE2C->m_normal = m_pmE2CSel;
        m_btnE2C->repaint();
        m_current = E2C;
        break;
    case C2E:
        if (normal)
            m_btnC2E->m_normal = m_pmC2E;
        else
            m_btnC2E->m_normal = m_pmC2ESel;
        m_btnC2E->repaint();
        m_current = C2E;
        break;
    case Quit:
        if (normal)
            m_btnQuit->m_normal = m_pmQuit;
        else
            m_btnQuit->m_normal = m_pmQuitSel;
        m_btnQuit->repaint();
        m_current = Quit;
        break;
    }
}

void MyQfileDialog::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Left:
    case Key_Up:
        toDrawXiahHua(m_current, TRUE);
        m_current--;
        if (m_current == 0)
            m_current = Quit;
        toDrawXiahHua(m_current, FALSE);
        break;
    case Key_Right:
    case Key_Down:
        toDrawXiahHua(m_current, TRUE);
        m_current++;
        if (m_current > Quit)
            m_current = E2C;
        toDrawXiahHua(m_current, FALSE);
        break;
    case Key_Enter:
        switch (m_current) {
        case E2C:
            choice_e2c();
            return;
        case C2E:
            choice_c2e();
            return;
        case Quit:
            choice_exit();
            return;
        }
    default:
        QDialog::keyPressEvent(e);
    }
}

void MyQfileDialog::closeSelf()
{
    close();
}

void MyQfileDialog::choice_e2c()
{
    if (m_current != E2C) {
        toDrawXiahHua(m_current, TRUE);
        m_current = E2C;
        toDrawXiahHua(m_current, FALSE);
    }
    fileTranType = 1;
    choiceFile();
}

void MyQfileDialog::choice_c2e()
{
    if (m_current != C2E) {
        toDrawXiahHua(m_current, TRUE);
        m_current = C2E;
        toDrawXiahHua(m_current, FALSE);
    }
    fileTranType = 2;
    choiceFile();
}

void MyQfileDialog::choice_exit()
{
    if (m_current != Quit) {
        toDrawXiahHua(m_current, TRUE);
        m_current = Quit;
        toDrawXiahHua(m_current, FALSE);
    }
    fileTranType = 0;
    close();
}

/* Opens the file browser; endOpenFile goes on when it closes. */
void MyQfileDialog::choiceFile()
{
    readFile = "";
    QString filter;
    QString dir;
    formTextDefin text(1);
    filter = "*.txt";
    char path[256];
    strcpy(path, "/mnt/UsrDisk/娱乐/诺亚书苑");
    dir = codec->toUnicode(path);
    if (m_browser) {
        delete m_browser;
        m_browser = 0;
    }
    m_browser = new NMFileBrowser(this, "SelectFile", FALSE, 0);
    connect(m_browser, SIGNAL(lostFocus()), this, SLOT(endOpenFile()));
    m_browser->setMultiSelection(FALSE);
    m_browser->changeCaption(text.title);
    m_browser->setDir(dir);
    m_browser->setNameFilter(filter);
    m_browser->showMaximized();
}

/* Forgets the file (readFile = "") when it cannot be read or is over 5 KB. */
void MyQfileDialog::checkForTran()
{
    QString unused;             /* vendor: never used */
    formTextDefin text(1);
    FILE *fp = fopen(NOAH_PATH_C(readFile.latin1()), "rb");
    if (!fp) {
        QMessageBox box(text.title, text.cannotRead, QMessageBox::Warning,
                        QMessageBox::Ok | QMessageBox::Default, 0, 0);
        box.exec();
        readFile = "";
        return;
    }
    fseek(fp, 0, SEEK_END);
    readFileLeng = ftell(fp);
    rewind(fp);
#ifdef NOAH_HOST_PORT
    if (readFileLeng > 200 * 1024) {
#else
    if (readFileLeng > 5 * 1024) {
#endif
        fclose(fp);
        readFileLeng = 0;
        readFile = "";
        QMessageBox box(text.title, text.tooBig, QMessageBox::Warning,
                        QMessageBox::Ok | QMessageBox::Default, 0, 0);
        box.exec();
        return;
    }
    fclose(fp);
}

void MyQfileDialog::endOpenFile()
{
    if (m_browser->result() == QDialog::Accepted)
        readFile = m_browser->selectedItem()->getFilePath();
    readFile = codec->fromUnicode(readFile);
    if (readFile != "")
        checkForTran();
    if (readFile != "") {
#ifdef NOAH_HOST_PORT
        if (!noahTranslateInit(fileTranType == 1)) {
            noahNotSupported(this);
            return;
        }
#endif
        MyFileTranslateDialog *dlg = new MyFileTranslateDialog(m_progressW, m_progressH, 0, 0, TRUE,
                                                               WType_TopLevel, TRUE);
        dlg->show();
        dlg->exec(FALSE);
        delete dlg;
        if (prog == 100)
            seeTranslateResult();
    }
}

void MyQfileDialog::seeTranslateResult()
{
    if (m_result) {
        delete m_result;
        m_result = 0;
    }
    m_result = new MyTextbrowser(this, "FileTranslated", FALSE, 0, TRUE);
    connect(m_result, SIGNAL(clickClose ()), this, SLOT(closeSelf()));
}
