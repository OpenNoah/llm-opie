/*
 * ReadOperationWnd.cpp: ReadOperationWnd (see ReadOperationWnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <qapplication.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/config.h>
#include <captureword.h>
#include "ReadOperationWnd.h"
#include "BookmarkManageWnd.h"
#include "CSettingWnd.h"
#include "WndController.h"

/* bytes of T_TextRead.rows for a file of len bytes */
static inline int RowsSize(int len)
{
#ifdef __mips__
    int rows = len / 8;
    if (rows == 0)
        rows = 1;
#else                                   // vendor: too few for many short lines
    int rows = (len < 0x300000 ? len : 0x300000) + 1024;
#endif
    return rows * 4;
}

#define MAX_ROWS 0x300000

#ifdef NOAH_HOST_PORT
#include <unistd.h>
#include <qfile.h>
#include <qpe/noahresize.h>

extern int ebWidth, ebHeight;           // commonfuncs.cpp: of the window

#define EB_WAIT() (qApp->processEvents(), usleep(5000))
#define EB_SPEECH 16384                 // a page of a large window

// Texts in UTF-8 (or UTF-16 with its mark) are common on a PC; the vendor's engine only reads GBK.
static QCString ebToGbk(const QByteArray &from)
{
    const unsigned char *p = (const unsigned char *)from.data();
    const int len = from.size();
    QString text;
    if (len >= 2 && ((p[0] == 0xff && p[1] == 0xfe) || (p[0] == 0xfe && p[1] == 0xff))) {
        const int high = p[0] == 0xff;
        QChar *c = new QChar[len / 2];
        for (int i = 2; i + 1 < len; i += 2)
            c[i / 2 - 1] = QChar((ushort)(p[i + high] << 8 | p[i + 1 - high]));
        text = QString(c, len / 2 - 1);
        delete[] c;
    } else {
        int i = 0;
        bool wide = false;
        while (i < len) {               // all of it has to be good UTF-8
            const int n = p[i] < 0x80 ? 0 : p[i] >= 0xc2 && p[i] < 0xe0 ? 1 : (p[i] & 0xf0) == 0xe0 ? 2
                          : p[i] >= 0xf0 && p[i] < 0xf5 ? 3 : -1;
            if (n < 0 || i + n >= len)
                return QCString();
            for (int k = 1; k <= n; k++)
                if ((p[i + k] & 0xc0) != 0x80)
                    return QCString();
            wide = wide || n;
            i += n + 1;
        }
        if (!wide)
            return QCString();
        const int mark = len >= 3 && p[0] == 0xef && p[1] == 0xbb && p[2] == 0xbf ? 3 : 0;
        text = QString::fromUtf8((const char *)p + mark, len - mark);
    }
    return QTextCodec::codecForName("gbk")->fromUnicode(text);
}
#else
#define EB_WAIT() qApp->processEvents()
#define EB_SPEECH 1024
#endif

/* Has the window manager draw the title and its buttons again */
inline void ReadOperationWnd::RepaintTitle()
{
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

QImage ReadOperationWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image((const char **)0);

    if (m_read.cfg.mode == EB_READ_COMMON) {
        switch ((int)b) {
        case 7:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "full_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "full.png");
            break;
        case 6:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "setting_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "setting.png");
            break;
        case 5:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "bookmark_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "bookmark.png");
            break;
        case 4:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "tts_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "tts.png");
            break;
        default:
            image = QImage();
            break;
        }
    } else if (m_read.running == 0) {
        switch ((int)b) {
        case 6:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "setting_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "setting.png");
            break;
        case 5:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "font_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "font.png");
            break;
        case 4:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "play_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "play.png");
            break;
        default:
            image = QImage();
            break;
        }
    } else if (m_read.running == 1) {
        switch ((int)b) {
        case 5:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "pause_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "pause.png");
            break;
        case 4:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "stop_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "stop.png");
            break;
        default:
            image = QImage();
            break;
        }
    } else if (m_read.running == 2) {
        switch ((int)b) {
        case 5:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "play_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "play.png");
            break;
        case 4:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "stop_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "stop.png");
            break;
        default:
            image = QImage();
            break;
        }
    } else {
        switch ((int)b) {
        case 6:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "setting_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "setting.png");
            break;
        case 5:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "font_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "font.png");
            break;
        case 4:
            if ((state & 1) && (state & 2))
                image = QImage(QString(EB_PICTURES) + "bookmark_clk.png");
            else
                image = QImage(QString(EB_PICTURES) + "bookmark.png");
            break;
        default:
            image = QImage();
            break;
        }
    }
    return image;
}

void ReadOperationWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        if (m_read.fullScreen == 1)
            procFullScreen();
        else
            procBack();
        break;
    case Key_Enter:
        procFullScreen();
        break;
    case Key_Up:
        if (m_read.cfg.mode == EB_READ_COMMON)
            goLastLine();
        break;
    case Key_Down:
        if (m_read.cfg.mode == EB_READ_COMMON)
            goNextLine();
        break;
    case Key_Left:
    case Key_Prior:
    case Key_F9:
        if (m_read.cfg.mode == EB_READ_COMMON)
            goPrevPage();
        break;
    case Key_Right:
    case Key_Next:
    case Key_F10:
    case Key_Space:
        if (m_read.cfg.mode == EB_READ_COMMON)
            goNextPage();
        break;
    case Key_F31:
        procVoice();
        break;
    case Key_F6: {
#ifdef NOAH_HOST_PORT           // the windows go in main()
        m_stop = TRUE;
        StopTTS();
        qApp->quit();
#else
        WndController *controller = WndController::Instance();
        if (controller)
            delete controller;
#endif
        break;
    }
    }
}

#ifdef NOAH_HOST_RESIZE
// The page for the window's size.  New rows for another width come a little later (timerEvent).
void ReadOperationWnd::noahResized()
{
    ebWidth = width();
    ebHeight = height();
    m_scroll->setGeometry(ebWidth - 16, 0, 16, ebHeight - 20);
    m_bar->setGeometry(0, ebHeight - 20, ebWidth, 20);
    if (!m_read.dc || !m_read.memDC)
        return;
    EB_InitTextRead(&m_read);
    m_rect.right = m_read.w - 1;
    m_rect.bottom = m_read.h;
    if (m_read.cfg.mode != EB_READ_CLOSE_CURTAIN)
        m_read.last = m_read.first + m_read.pageRows - 1;
    m_scroll->setPageStep(m_read.pageRows);
    ShowTotalPage();
    ShowCurrentPage();
    if (m_rowsWidth != ebWidth) {
        if (m_resizeTimer)
            killTimer(m_resizeTimer);
        m_resizeTimer = startTimer(150);
    }
}

void ReadOperationWnd::resizeEvent(QResizeEvent *e)
{
    AbstractWnd::resizeEvent(e);
    noahResized();
    update();
}

void ReadOperationWnd::timerEvent(QTimerEvent *e)
{
    if (e->timerId() != m_resizeTimer) {
        AbstractWnd::timerEvent(e);
        return;
    }
    killTimer(m_resizeTimer);
    m_resizeTimer = 0;
    if (m_rowsWidth == ebWidth || !m_read.memDC || m_read.running == 1)
        return;
    if (!m_newRows)                 // else it is already on its way, for the same place
        m_offset = m_read.rows[m_read.first];
    m_newRows++;
    ChangFontLoad();
    m_newRows--;
    update();
}
#endif

E_WndFlag ReadOperationWnd::Flag()
{
    return WND_READ;
}

void ReadOperationWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (m_read.cfg.mode == EB_READ_COMMON) {
        switch ((int)b) {
        case 4:
            procVoice();
            break;
        case 5:
            if (!m_speaking)
                procBookbookSet();
            break;
        case 6:
            if (!m_speaking)
                procModeSet();
            break;
        case 7:
            if (!m_speaking)
                procFullScreen();
            break;
        }
    } else if (m_read.running == 0) {
        switch ((int)b) {
        case 4:
            procStop();
            break;
        case 5:
            procPause();
            break;
        case 6:
            procModeSet();
            break;
        }
    } else if (m_read.running == 1) {
        switch ((int)b) {
        case 4:
            procStop();
            break;
        case 5:
            procPause();
            break;
        }
    } else {
        switch ((int)b) {
        case 4:
            procStop();
            break;
        case 5:
            procPlay();
            break;
        }
    }
}

void ReadOperationWnd::procVoice()
{
    if (TTS_GetCurrentState() == 1) {
        StopTTS();
        SetCustomButtons(4);
        RepaintTitle();
        showMaximized();
        return;
    }
    SetCustomButtons(1);
    RepaintTitle();
    showMaximized();
    PlayTTS();
}

/* Speaks the text page by page to its end, or this page only */
void ReadOperationWnd::PlayTTS()
{
    TTSParam param;
    char text[EB_SPEECH];

    m_speaking = TRUE;
    memset(&param, 0, sizeof(param));
    Config config("tts");
    config.setGroup("config");
    param.volume = config.readNumEntry("Volume", 0);
    param.speed = config.readNumEntry("VoiceSpeed", 0);
    param.tone = config.readNumEntry("VoiceTone", 0);
    param.language = config.readNumEntry("Language", 2);
    param.role = config.readNumEntry("Role", 19);
    memset(text, 0, sizeof(text));
    if (m_voiceMode) {
        char page[EB_SPEECH];
        memset(page, 0, sizeof(page));
        int last = m_read.first + m_read.pageRows;
        int from = m_read.rows[m_read.first];
        if (last > m_read.rowCount)
            last = m_read.rowCount;
        int to = m_read.rows[last];
        unsigned char *p = m_read.buf + (from - m_read.bufPos);
        memset(page, 0, sizeof(page));
        memmove(page, p, QMIN(to - from, EB_SPEECH - 1));
        TTS_PlaySound(&param, page);
        while (TTS_GetCurrentState())
            EB_WAIT();
        m_speaking = FALSE;
    } else {
        int skip = 0;
        int first = m_read.first;
        int row = first;
        while (row < m_read.rowCount) {
            qApp->processEvents();
            if (!m_speaking)
                break;
            int last = m_read.first + m_read.pageRows;
            if (last > m_read.rowCount)
                last = m_read.rowCount;
            int from = m_read.rows[skip + m_read.first];
            int to = m_read.rows[last];
            unsigned char *p = m_read.buf + (from - m_read.bufPos);
            memset(text, 0, sizeof(text));
            memmove(text, p, QMIN(to - from, EB_SPEECH - 1));
#ifndef __mips__                // vendor: an empty page ends it with "sound device busy"
            const bool empty = QString::fromLatin1(text).stripWhiteSpace().isEmpty();
            if (!empty)
#endif
            if (TTS_PlaySound(&param, text) == 0xffff)
                return;
#ifndef __mips__
            if (!empty)
#endif
            if (!TTS_GetCurrentState()) {
                m_speaking = FALSE;
                QMessageBox::information(0, QObject::tr("ErrorInfo"),
                                         QObject::tr("SoundDeviceBusy") + "\n" + QObject::tr("PleaseCloseMusic"),
                                         QObject::tr("Comfirm"));
                SetCustomButtons(4);
                RepaintTitle();
                return;
            }
            while (TTS_GetCurrentState()) {
                EB_WAIT();
                if (!m_speaking)
                    return;
            }
            last += m_read.pageRows;
            row += m_read.pageRows;
            if (last > m_read.rowCount)
                skip = last - m_read.rowCount;
            if (row < m_read.rowCount && row != m_scroll->value())
                m_scroll->setValue(row);
        }
        if (row != first) {
            m_scroll->setValue(first);
            SetCustomButtons(4);
            RepaintTitle();
        }
    }
    m_speaking = FALSE;
}

QString ReadOperationWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip = "";

    if (m_read.cfg.mode == EB_READ_COMMON) {
        switch ((int)b) {
        case 7:
            tip = QObject::tr("Show Full Screen");
            break;
        case 6:
            tip = QObject::tr("Setting");
            break;
        case 5:
            tip = QObject::tr("BookMark Manager");
            break;
        case 4:
            tip = QObject::tr("Audio TTS");
            break;
        }
    }
    return tip;
}

int ReadOperationWnd::Activate()
{
    QString name = QString::null;
    InitActivateData();
    if (m_bookmark) {
        m_backup.background = m_bookmark->background;
        m_read.cfg.background = m_bookmark->background;
        m_backup.color = m_bookmark->color;
        m_read.cfg.color = m_bookmark->color;
        if (m_backup.fontSize == m_bookmark->fontSize)
            m_scroll->setValue(m_bookmark->row);
        else {
            m_backup.fontSize = m_bookmark->fontSize;
            m_read.cfg.fontSize = m_bookmark->fontSize;
            ChangeBookMark(m_bookmark->row);
        }
        m_bookmark = 0;
    }
    if (m_newFile) {
        char file[256];
        memset(file, 0, 255);
        memset(file, 0, 255);
        strcpy(file, m_info->path);
        if (file[strlen(file) - 1] != '/')
            strcat(file, "/");
        strcat(file, m_info->name);
        LoadFile(file);
    }
    if (m_newFont) {
        m_newFont = FALSE;
        ChangFontLoad();
        SetTitleVisible(TRUE);
    }
    if (m_read.fullScreen == 1) {
        m_scroll->hide();
        m_bar->hide();
        SetTitleVisible(FALSE);
    } else {
        if (m_newFile) {
            int max = m_read.rowCount - m_read.pageRows;
            if (max < 0)
                max = 0;
            m_scroll->setMaxValue(max);
            m_scroll->setPageStep(m_read.pageRows);
            if (m_scroll->value() == 0)
                ShowCurrentPage();
            else
                m_scroll->setValue(0);
        }
        SetTitleVisible(TRUE);
    }
    if (m_play) {
        m_play = FALSE;
        procPlay();
    }
    if (m_read.cfg.mode == EB_READ_COMMON)
        SetCustomButtons(4);
    else {
        if (m_read.running == 0)
            SetCustomButtons(3);
        else if (m_read.running == 1)
            SetCustomButtons(2);
        else if (m_read.running == 2)
            SetCustomButtons(2);
        else
            SetCustomButtons(3);
    }
    showMaximized();
    if (m_newFile) {
        m_newFile = FALSE;
        if (!m_read.end)
            QTimer::singleShot(0, this, SLOT(procTextTimeOut()));
    }
    if (m_read.end) {
        ShowTotalPage();
        ShowCurrentPage();
    }
    return 1;
}

void ReadOperationWnd::ChangFontLoad()
{
    if (EB_InitTextRead(&m_read))
        return;
#ifdef NOAH_HOST_RESIZE
    m_rowsWidth = ebWidth;
#endif
    m_scroll->setPageStep(m_read.pageRows);
    m_read.end = 0;
    m_read.rowCount = 0;
    int size = RowsSize(m_read.len);
    memset(m_read.rows, 0, size);
    while (!m_read.end) {
        qApp->processEvents();
        CheckBuffer(&m_read, 0xa000);
    }
    int max = m_read.rowCount - m_read.pageRows;
    if (max < 0)
        max = 0;
    m_scroll->setMaxValue(max);
    int row = 0;
    for (int i = 0; i <= m_read.rowCount; i++) {
        if (m_read.rows[i] == m_offset) {
            row = i;
            break;
        }
        if (m_read.rows[i] > m_offset) {
            row = i - 1;
            break;
        }
    }
    if (row < 0)
        row = 0;
    m_scroll->setValue(row);
}

void ReadOperationWnd::ChangeBookMark(UINT32 row)
{
    if (EB_InitTextRead(&m_read))
        return;
#ifdef NOAH_HOST_RESIZE
    m_rowsWidth = ebWidth;
#endif
    m_scroll->setPageStep(m_read.pageRows);
    m_read.end = 0;
    m_read.rowCount = 0;
    int size = RowsSize(m_read.len);
    memset(m_read.rows, 0, size);
    while (!m_read.end) {
        qApp->processEvents();
        CheckBuffer(&m_read, 0xa000);
    }
    int max = m_read.rowCount - m_read.pageRows;
    if (max < 0)
        max = 0;
    m_scroll->setMaxValue(max);
    m_scroll->setValue(row);
}

void ReadOperationWnd::LoadFile(char *name)
{
#ifndef NOAH_HOST_PORT
    if (m_map)
        _UnmapDict(m_map);
#endif
#ifdef NOAH_HOST_PORT
    // The whole file with zeros behind it, not mapped: it can get shorter.  A .noh book is made
    // readable here; the vendor's writes it as .wzz beside the book each time.
    QByteArray file;
    QFile f(QTextCodec::codecForName("gbk")->toUnicode(name));
    if (f.open(IO_ReadOnly)) {
        file = f.readAll();
        f.close();
    }
    if (qstricmp(name + strlen(name) - 3, "noh") == 0 && file.size() > 1) {
        const char key = file[0];
        for (uint i = 1; i < file.size(); i++)
            file[i - 1] = file[i] ^ key;
        file.resize(file.size() - 1);
    }
    const QCString gbk = ebToGbk(file);
    const char *from = gbk.isEmpty() ? file.data() : gbk.data();
    const int size1 = gbk.isEmpty() ? file.size() : gbk.length();
    free(m_map->data);
    m_map->length = QMAX(size1, 1);
    m_map->data = calloc(m_map->length + EB_ROW_BYTES, 1);
    memcpy(m_map->data, from, size1);
    EB_DestroyTextRead(&m_read);
    m_read.buf = (unsigned char *)m_map->data;
    m_read.len = m_map->length;
#else
    int len = strlen(name);
    if (strncmp("noh", name + len - 3, 3) == 0) {
        if (EB_DecryptNohFile(name))
            return;
        name[len - 1] = 'z';
        name[len - 2] = 'z';
        name[len - 3] = 'w';
    }
    _DictMMap(name, m_map);
    if (!m_map->base)
        return;
    EB_DestroyTextRead(&m_read);
    m_read.buf = (unsigned char *)m_map->data;
    m_read.len = m_map->length;
#endif
    m_read.dc = NM_GetDC(this);
    m_read.offset = 0;
    int rows = m_read.len / 8;
    if (rows < 1024)
        rows = 1024;
    if (rows > MAX_ROWS)
        rows = MAX_ROWS;
#ifdef __mips__
    int size = rows * 4;
#else
    int size = RowsSize(m_read.len);
#endif
    m_read.rows = (int *)Malloc(size);
    memset(m_read.rows, 0, size);
    RestoreBackCFG();
    if (EB_InitTextRead(&m_read))
        return;
    m_read.cfg.backColor = colorGroup().background().pixel();
    m_read.first = 0;
    m_read.last = m_read.pageRows - 1;
#ifdef NOAH_HOST_RESIZE
    m_rowsWidth = ebWidth;
#endif
    CheckBuffer(&m_read, 0x2000);
}

/* Vendor: starts with the window's own messages in between, so it can run twice */
void ReadOperationWnd::procTextTimeOut()
{
    while (!m_read.end) {
        qApp->processEvents();
        if (m_stop) {
            m_stop = FALSE;
            break;
        }
        CheckBuffer(&m_read, 0xa000);
    }
    int max = m_read.rowCount - m_read.pageRows;
    if (max < 0)
        max = 0;
    m_scroll->setMaxValue(max);
}

/* Finds the rows of the next len bytes */
void ReadOperationWnd::CheckBuffer(T_TextRead *read, int len)
{
    char text[EB_ROW_BYTES + 1];
    int fit;

    if (read->end)
        return;
    unsigned int start = read->rowCount;
    int *rows = read->rows;
    unsigned char *buf = read->buf;
    int from = rows[start];
    read->bufLen = read->len - from > len ? len : read->len - from;
    if (read->bufLen <= 0)
        return;
    memset(text, 0, sizeof(text));
    unsigned int row = start;
    while (1) {
        fit = 0;
        if (row >= MAX_ROWS) {
            QMessageBox::information(this, QObject::tr("Hint"), QObject::tr("Too many rows, not read all!"),
                                     QObject::tr("Yes"));
            read->end = 1;
            break;
        }
        if (rows[row] >= from + read->bufLen)
            break;
        int n = from + read->bufLen - rows[row];
        n = (unsigned int)n < EB_ROW_BYTES ? n : EB_ROW_BYTES;
        memmove(text, buf + rows[row], n);
        text[n] = 0;
#ifdef NOAH_HOST_RESIZE         // the rows stay the same in full screen
        const int width = ebWidth - 18;
#else
        const int width = read->w - 2;
#endif
        int error = EB_TypeSet(read->memDC, width, (unsigned char *)text, n, 0, &fit);
        if (!fit)
            error = EB_TypeSet(read->memDC, width, (unsigned char *)text, n, 1, &fit);
#ifndef __mips__                // vendor: reads no further, again and again
        if ((error || !fit) && (error != EB_CUT_CHAR || from + read->bufLen >= read->len)) {
            fit = 1;
            error = 0;
        }
#endif
        if (error)
            break;
        rows[row + 1] = rows[row] + (short)fit;
        row++;
        read->rowCount = row;
    }

    if ( from + read->bufLen < read->len ) {
        if ( !read->end ) {
            rows[read->rowCount] = 0;
            read->rowCount--;
        }
        else {
            read->end = 1;
            EB_DealTailEmptyLine(read);
        }
    }
    else {
        read->end = 1;
        EB_DealTailEmptyLine(read);
    }
    ShowTotalPage();
}

ReadOperationWnd::ReadOperationWnd(QWidget *parent) : AbstractWnd(parent)
{
    setCaption(QObject::tr("Noah EBook"));
    m_info = 0;
    m_bookmark = 0;
    m_timer = 0;
    m_scroll = 0;
    m_bar = 0;
    m_unusedF3C = 0;
    m_map = 0;
    m_map = (DictMap *)malloc(sizeof(DictMap));
    memset(m_map, 0, sizeof(DictMap));
    m_unusedF38 = 0;
    m_speaking = FALSE;
    m_voiceMode = 0;
    m_doubleClicked = FALSE;
    m_voice.volume = 0;
    m_voice.speed = 0;
    m_voice.tone = 0;
    m_voice.language = 0;
    m_voice.role = 0;
    m_newFile = FALSE;
    m_newFont = FALSE;
    m_stop = FALSE;
    m_play = FALSE;
#ifdef NOAH_HOST_RESIZE
    m_rowsWidth = 0;
    m_resizeTimer = 0;
    m_newRows = 0;
    noahOwnLayout(this);
#endif
    InitConstructData();
}

int ReadOperationWnd::InitConstructData()
{
    setBackgroundMode(NoBackground);
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    setName("ReadOperationWnd");
    QFont font("times", 16);
    setFont(font);
    EB_InitTextReadVariable(&m_read);
    memset(&m_backup, 0, sizeof(m_backup));
    m_backup.fontSize = EB_FONT_16;
    m_backup.speed = 100;
    m_backup.words = 1;
    m_backup.mode = EB_READ_COMMON;
    if (!m_scroll) {
        m_scroll = new NMScrollBar(this);
        m_scroll->setTracking(FALSE);
        connect(m_scroll, SIGNAL(valueChanged(int)), this, SLOT(NMScrollBarValueChanged(int)));
    }
#line 258 "src/ReadOperationWnd.cpp"             /* the vendor's place, in the message */
    CHECK_PTR(m_scroll);
#line 665 "ReadOperationWnd.cpp"
    m_scroll->setMinValue(0);
    if (!m_bar) {
        m_bar = new CBottomBar(this, 0, 194, 320, 20);
        connect(m_bar, SIGNAL(ButtonClicked(E_BUTTONTYPE)), this, SLOT(BottomBarButtonClicked(E_BUTTONTYPE)));
    }
    m_rect.left = 0;
    m_rect.top = 0;
    m_rect.right = 303;
    m_rect.bottom = 194;
    QString resource = (QString(getenv("OPIEDIR")) += QString("/")) += QString("data/tts/Resource.dat");
    TTS_Init(resource.latin1());
    SetCustomButtons(6);
    SetTitleVisible(TRUE);
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    return 0;
}

void ReadOperationWnd::mouseReleaseEvent(QMouseEvent *e)
{
    if (!m_read.end)
        return;
    if (m_doubleClicked) {
        m_doubleClicked = FALSE;
        return;
    }
    m_pressed = FALSE;
    if (m_read.cfg.mode != EB_READ_COMMON && m_read.running != 2)
        return;
    if (!m_pressTime || !m_start)
        return;
    m_pressed_ms = EB_GetTickCount() - m_pressTime;
    if ((unsigned int)m_pressed_ms <= 250)
        return;
    m_release = e->pos();
    if (!IsRegionValid(m_release))
        return;
    QString text(m_start);
    text = text.stripWhiteSpace();
    int type = EB_GetWordType(text.ascii());
    if (type == EB_OTHER)
        return;
    m_endY = m_release.y() - 3;
    m_endX = m_release.x();
    int row = m_endY / m_read.rowH + m_read.first;
#ifndef __mips__
    if (row >= m_read.rowCount)
        return;
#endif
    char *end = EB_ScreenPoint2DispUnit((char *)m_read.buf + (m_read.rows[row] - m_read.bufPos), m_read.memDC, &m_rect,
                                        m_read.rowH, &m_endX, &m_endY);
    if (!end)
        return;
    if (end < m_start) {
        char *start = m_start;
        m_start = end;
        end = start;
        int x = m_endX;
        m_endX = m_startX;
        m_startX = x;
        int y = m_endY;
        m_endY = m_startY;
        m_startY = y;
    }
    m_end = 0;
    if (EB_GetOneWordfromScreen(m_read.memDC, (unsigned char *)end, &m_end, type, m_read.rowH, &m_endX, &m_endY) ==
            EB_BAD_PARAM ||
        !m_end)
        return;
    int len = (char *)m_end - m_start;
    if (len > 1023)
        len = 1023;
    memmove(m_word, m_start, len);
    m_word[len] = 0;
    EB_SetColorforWordSelected(&m_read, m_startX, m_startY, m_endX, m_endY, 0xff0000, (unsigned char *)m_start,
                               (char *)m_end - m_start);
    QString word = QTextCodec::codecForName("gbk")->toUnicode(m_word);
    QRect rect(QPoint(m_startX, m_startY), QPoint(m_endX, m_endY));
    QPoint pos(m_endX, m_endY);
    CaptureWord dialog(word, rect, pos, this, "CaptureWord", TRUE);
    dialog.exec(FALSE);
}

void ReadOperationWnd::procStop()
{
    if (m_read.cfg.mode == EB_READ_COMMON || !m_timer)
        return;
    m_timer->stop();
    m_read.running = 0;
    m_read.cfg.mode = EB_READ_COMMON;
    goTopLine();
    repaint();
    SetCustomButtons(4);
    RepaintTitle();
    showMaximized();
}

void ReadOperationWnd::procTimeOut()
{
    m_timer->stop();
    T_TextRead *read = &m_read;
    if (m_read.running) {
        EB_CountTimerInterval(&m_read);
        EB_OnScrollTimer(&m_read);
        m_scroll->setValue(m_read.first);
        m_timer->start(m_read.interval);
    } else {
        read->cfg.mode = EB_READ_COMMON;
        m_backup.mode = EB_READ_COMMON;
        read->first = 0;
        read->last = read->pageRows - 1;
        goTopLine();
        SetCustomButtons(4);
        RepaintTitle();
        showMaximized();
    }
}

void ReadOperationWnd::procPlay()
{
    if (m_read.cfg.mode == EB_READ_COMMON)
        return;
    T_TextRead *read = &m_read;
    if (!m_timer) {
        m_timer = new QTimer(this);
        connect(m_timer, SIGNAL(timeout()), this, SLOT(procTimeOut()));
    }
    switch (read->cfg.mode) {
    case EB_READ_SCROLL:
        if (read->running != 2) {
            read->first = 0;
            read->last = read->pageRows - 1;
        }
        read->running = 1;
        break;
    case EB_READ_JUMP:
        if (read->running != 2) {
            read->last = read->pageRows - 1;
            read->curtain = 1;
            read->first = 0;
            read->text = read->buf;
        }
        read->running = 1;
        break;
    case EB_READ_OPEN_CURTAIN:
        if (read->running != 2) {
            read->first = 0;
            read->last = read->pageRows - 1;
            read->curtain = 0;
        }
        read->running = 1;
        break;
    case EB_READ_CLOSE_CURTAIN:
        if (read->running != 2) {
            read->first = 0;
            read->last = 0;
            read->curtain = 0;
        }
        read->running = 1;
        break;
    }
#ifndef __mips__                 // vendor: EB_CheckBuf() writes the words of the rows to a NULL table
    while (!read->end)
        CheckBuffer(read, 0xa000);
#endif
    EB_DrawScreen(read);
    if (!read->cfg.speed) {
        read->cfg.speed = 100;
        m_backup.speed = 100;
    }
    if (!read->cfg.words) {
        read->cfg.words = 1;
        m_backup.words = 1;
    }
    EB_CountTimerInterval(read);
    m_timer->start(m_read.interval);
    SetCustomButtons(2);
    RepaintTitle();
    showMaximized();
}


ReadOperationWnd::~ReadOperationWnd()
{
    StopTTS();
    TTS_Uninit();
    if (m_map) {
#ifdef NOAH_HOST_PORT
        free(m_map->data);
#else
        _UnmapDict(m_map);
#endif
        free(m_map);
        m_map = 0;
    }
    EB_DestroyTextRead(&m_read);
}

void ReadOperationWnd::SettingWndSettingChanged(int)
{
    SetFont((E_FontType)m_read.cfg.fontSize, m_read.cfg.color, m_read.cfg.background);
    SetReadMode((E_ReadMode)m_read.cfg.mode);
    Activate();
    repaint();
}

int ReadOperationWnd::Unactivate()
{
    hide();
    SaveBackCFG();
    FreeActivateData();
    m_bar->Clear();
    return 0;
}

void ReadOperationWnd::mouseDoubleClickEvent(QMouseEvent *)
{
    if (m_read.cfg.mode != EB_READ_COMMON && m_read.running != 2)
        return;
    if (m_read.fullScreen == 1) {
        m_doubleClicked = TRUE;
        procFullScreen();
    }
}

void ReadOperationWnd::procFullScreen()
{
#ifdef NOAH_HOST_RESIZE
    extern bool noah_qws_rootless();
#define SetTitleVisible(on) SetTitleVisible((on) || noah_qws_rootless())        // a host window keeps its title
#endif
    if (m_read.fullScreen == 1) {
        m_read.fullScreen = 0;
        m_read.h = 194;
        m_read.w = 304;
    } else {
        m_read.fullScreen = 1;
        m_read.h = 240;
        m_read.w = 320;
    }
    int first = m_read.first;
    if (EB_InitTextRead(&m_read))
        return;
    ShowTotalPage();
    ShowCurrentPage();
    if (m_read.fullScreen == 1) {
        m_rect.left = 0;
        m_rect.top = 0;
        m_rect.right = 319;
        m_rect.bottom = 240;
        m_scroll->hide();
        m_bar->hide();
        SetTitleVisible(FALSE);
        showMaximized();
#ifdef NOAH_HOST_RESIZE
        noahResized();
#endif
        EB_DrawScreen(&m_read);
    } else {
        m_rect.left = 0;
        m_rect.top = 0;
        m_rect.right = 303;
        m_rect.bottom = 194;
        m_scroll->setValue(first);
        m_scroll->show();
        m_bar->show();
        SetTitleVisible(TRUE);
        showMaximized();
#ifdef NOAH_HOST_RESIZE
        noahResized();
#endif
    }
}

#undef SetTitleVisible
void ReadOperationWnd::procModeSet()
{
    switch (GetReadProcess()) {
    case 0:
        ShowSettingWnd(&m_read);
        break;
    case 1:
        procPause();
        ShowSettingWnd(&m_read);
        break;
    case 2:
        ShowSettingWnd(&m_read);
        break;
    }
}


int ReadOperationWnd::FreeConstructData()
{
    return 0;
}

void ReadOperationWnd::ShowSettingWnd(T_TextRead *read)
{
    m_offset = m_read.rows[m_read.first];
    CSettingWnd *w = new CSettingWnd(read);
    connect(w, SIGNAL(SettingChanged(int)), this, SLOT(SettingWndSettingChanged(int)));
}

void ReadOperationWnd::procBookbookSet()
{
    ShowBookmarkWnd(m_bookmarks);
}

void ReadOperationWnd::ShowBookmarkWnd(T_Bookmark *bookmarks)
{
    BookmarkManageWnd *w = (BookmarkManageWnd *)WndController::Instance()->GetWnd(WND_BOOKMARK);
    if (!w)
        return;
    LoadBookmark(m_info->id, bookmarks);
    m_bookmark = 0;
    w->SetBookmarkOperationType(m_info, bookmarks, &m_read);
    WndController::Instance()->SetActiveWndAndBackupSelf(WND_BOOKMARK);
}

void ReadOperationWnd::procBack()
{
    m_stop = TRUE;
    ReturnFileSelectWnd();
}

void ReadOperationWnd::ReturnFileSelectWnd()
{
    if (m_timer && m_timer->isActive())
        m_timer->stop();
    StopTTS();
    WndController::Instance()->returnWnd();
}

void ReadOperationWnd::procPause()
{
    if (m_read.cfg.mode == EB_READ_COMMON || !m_timer)
        return;
    m_read.running = 2;
    m_timer->stop();
    SetCustomButtons(2);
    RepaintTitle();
    showMaximized();
}

void ReadOperationWnd::LoadBookmark(UINT32 id, T_Bookmark *bookmarks)
{
    char *file = 0;

    memset(bookmarks, 0, sizeof(T_Bookmark) * EB_BOOKMARKS);
    if (!id) {
        file = (char *)malloc(256);
        strcpy(file, m_info->path);
        if (file[strlen(file) - 1] != '/')
            strcat(file, "/");
        strcat(file, m_info->name);
    }
    if (EB_GetBookmarkList(id, bookmarks, file))
        memset(bookmarks, 0, sizeof(T_Bookmark) * EB_BOOKMARKS);
    if (file)
        free(file);
}

void ReadOperationWnd::mousePressEvent(QMouseEvent *e)
{
    m_start = 0;
    if (m_doubleClicked) {
        m_doubleClicked = FALSE;
        return;
    }
    if (m_read.cfg.mode != EB_READ_COMMON && m_read.running != 2)
        return;
    m_pressed = TRUE;
    m_pressTime = EB_GetTickCount();
    m_press = e->pos();
    if (!IsRegionValid(m_press)) {
        m_pressTime = 0;
        return;
    }
    m_startY = m_press.y() - 3;
    m_startX = m_press.x();
    if (m_startY < 0)
        return;
    int row = m_startY / m_read.rowH + m_read.first;
#ifdef __mips__
    if (row < RowsSize(m_read.len))
#else
    if (row < m_read.rowCount)
#endif
        m_start = EB_ScreenPoint2DispUnit((char *)m_read.buf + (m_read.rows[row] - m_read.bufPos), m_read.memDC, &m_rect,
                                          m_read.rowH, &m_startX, &m_startY);
}


void ReadOperationWnd::paintEvent(QPaintEvent *)
{
    EB_DrawScreen(&m_read);
}

void ReadOperationWnd::procScrollBar(int value)
{
    if (m_read.cfg.mode == EB_READ_COMMON) {
        m_read.first = value;
        m_read.last = value + m_read.pageRows;
        EB_DrawScreen(&m_read);
    }
}

void ReadOperationWnd::ShowTotalPage()
{
    unsigned int pages = m_read.rowCount / m_read.pageRows;
    if (m_read.rowCount % m_read.pageRows > 0)
        pages++;
    if (pages > (unsigned int)m_read.pages) {
        m_bar->SetButton(BTN_NEXT, TRUE);
        m_bar->SetButton(BTN_END, TRUE);
    }
    int max = m_read.rowCount - m_read.pageRows;
    if (max < 0)
        max = 0;
    m_scroll->setMaxValue(max);
    m_read.pages = pages;
    m_bar->ShowTotalPage(pages);
}

void ReadOperationWnd::NMScrollBarValueChanged(int)
{
    ShowCurrentPage();
}

void ReadOperationWnd::ShowCurrentPage()
{
    int cur = m_read.first / m_read.pageRows + 1;
    int page = cur;
    if (!cur)
        page = 1;
    else if (m_read.first % m_read.pageRows > 0)
        page = cur + 1;
    m_read.page = page;
    m_bar->ShowCurrentPage(page);
    if (page == 1) {
        m_bar->SetButton(BTN_START, FALSE);
        m_bar->SetButton(BTN_PREV, FALSE);
        if ((unsigned int)m_read.pages > 1) {
            m_bar->SetButton(BTN_NEXT, TRUE);
            m_bar->SetButton(BTN_END, TRUE);
        } else {
            m_bar->SetButton(BTN_NEXT, FALSE);
            m_bar->SetButton(BTN_END, FALSE);
        }
    } else if (page == m_read.pages) {
        m_bar->SetButton(BTN_NEXT, FALSE);
        m_bar->SetButton(BTN_END, FALSE);
        if ((unsigned int)m_read.pages > 1) {
            m_bar->SetButton(BTN_START, TRUE);
            m_bar->SetButton(BTN_PREV, TRUE);
        } else {
            m_bar->SetButton(BTN_START, FALSE);
            m_bar->SetButton(BTN_PREV, FALSE);
        }
    } else
        m_bar->SetButton(BTN_ALL, TRUE);
}

void ReadOperationWnd::goNextLine()
{
    int value = m_scroll->value() + 1;
    if (value >= m_scroll->maxValue()) {
        m_read.running = 0;
        value = m_scroll->maxValue();
    }
    m_scroll->setValue(value);
}

void ReadOperationWnd::BottomBarButtonClicked(E_BUTTONTYPE type)
{
    switch (type) {
    case BTN_START:
        goStartPage();
        break;
    case BTN_PREV:
        goPrevPage();
        break;
    case BTN_NEXT:
        goNextPage();
        break;
    case BTN_END:
        goEndPage();
        break;
    default:
        break;
    }
}

void ReadOperationWnd::goNextPage()
{
    int value = m_scroll->value() + m_read.pageRows;
    if (value >= m_scroll->maxValue()) {
        m_read.running = 0;
        value = m_scroll->maxValue();
    }
    m_scroll->setValue(value);
}

void ReadOperationWnd::goLastLine()
{
    int value = m_scroll->value() - 1;
    if (value <= m_scroll->minValue())
        value = m_scroll->minValue();
    m_scroll->setValue(value);
}

void ReadOperationWnd::goPrevPage()
{
    int value = m_scroll->value() - m_read.pageRows;
    if (value <= m_scroll->minValue())
        value = m_scroll->minValue();
    m_scroll->setValue(value);
}

void ReadOperationWnd::goTopLine()
{
    m_scroll->setValue(0);
}

void ReadOperationWnd::goStartPage()
{
    m_scroll->setValue(0);
}

void ReadOperationWnd::goEndPage()
{
    int value = m_read.rowCount - m_read.pageRows;
    if (value < 0)
        value = 0;
    m_scroll->setValue(value);
}

/* A new book is always opened for reading by hand */
void ReadOperationWnd::RestoreBackCFG()
{
    m_backup.mode = EB_READ_COMMON;
    memmove(&m_read.cfg, &m_backup, sizeof(m_backup));
}

void ReadOperationWnd::SaveBackCFG()
{
    memmove(&m_backup, &m_read.cfg, sizeof(m_backup));
}

void ReadOperationWnd::StopTTS()
{
    if (m_speaking) {
        m_speaking = FALSE;
        TTS_PlayStop();
    }
}

void ReadOperationWnd::SetSpeedType(UINT32 speed, UINT32 words)
{
    if (speed) {
        m_backup.speed = speed;
        m_read.cfg.speed = speed;
    }
    if (words) {
        m_backup.words = words;
        m_read.cfg.words = words;
    }
}

void ReadOperationWnd::SetVoiceMode(INT32 mode)
{
    m_voiceMode = mode;
}

void ReadOperationWnd::SetReadMode(E_ReadMode mode)
{
    m_backup.mode = mode;
    m_read.cfg.mode = mode;
    m_play = TRUE;
}

void ReadOperationWnd::SetFont(E_FontType size, INT32 color, INT32 background)
{
    if (m_backup.fontSize != size) {
        m_backup.fontSize = size;
        m_read.cfg.fontSize = size;
        m_newFont = TRUE;
        m_stop = TRUE;
    }
    m_backup.color = color;
    m_read.cfg.color = color;
    m_backup.background = background;
    m_read.cfg.background = background;
}

/* Inside the text (and not too near to the top) */
bool ReadOperationWnd::IsRegionValid(const QPoint &p)
{
    if (m_read.fullScreen == 1) {
#ifdef NOAH_HOST_RESIZE
        if (p.y() > 2 && p.y() <= m_read.h && p.x() < m_read.w)
            return TRUE;
    } else {
        if (p.y() > 2 && p.y() <= m_read.h && p.x() < m_read.w)
#else
        if (p.y() > 2 && p.y() <= 240 && p.x() < 320)
            return TRUE;
    } else {
        if (p.y() > 2 && p.y() <= 194 && p.x() < 304)
#endif
            return TRUE;
    }
    return FALSE;
}

void ReadOperationWnd::SetBookmark(T_Bookmark *bookmark)
{
    m_bookmark = bookmark;
}

int ReadOperationWnd::TransferFileName(T_FileInfo *info)
{
    if (!info)
        return 0;
    m_info = info;
    m_newFont = FALSE;
    m_stop = FALSE;
    m_bookmark = 0;
    m_newFile = TRUE;
    return 1;
}

int ReadOperationWnd::GetReadProcess()
{
    return m_read.running;
}

T_Speed ReadOperationWnd::GetSpeed()
{
    T_Speed speed;
    speed.words = m_read.cfg.words;
    speed.speed = m_read.cfg.speed;
    return speed;
}

void ReadOperationWnd::SetReadProcess(int running)
{
    m_read.running = running;
}

void ReadOperationWnd::procVoiceSet()
{
}

/* Not called: GetCurrentPage() to SetReadProcess() */
int ReadOperationWnd::GetCurrentPage()
{
    return m_read.first / m_read.pageRows + 1;
}

void ReadOperationWnd::Refresh()
{
}

int ReadOperationWnd::GetReadMode()
{
    return m_read.cfg.mode;
}

int ReadOperationWnd::GetFontSize()
{
    return m_read.cfg.fontSize;
}
