/*
 * listwindow.cpp: CListWindow (see listwindow.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <vector>
#include <qlist.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qmessagebox.h>
#include <qwsmanager_qws.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "tts.h"
#include "listview.h"
#include "xzgltextbrowser.h"
#include "readbin.h"
#include "policy.h"
#include "listwindow.h"

#define ICON(name) (PICSPATH + "/pics/np1000/xzgl/" + name)

CCatalogListItem::CCatalogListItem(CReadBin *bin, int offset, QString title, QListView *parent)
    : QListViewItem(parent)
{
    m_offset = offset;
    m_bin = bin;
    setText(0, title);
}

CListWindow::CListWindow(CReadBin *bin, int offset, QWidget *parent, const char *name, bool main, WFlags f)
    : NMQDialog(parent, name, TRUE, f | WType_TopLevel), m_main(main)
{
    m_bin = bin;
    m_offset = offset;
    m_fontSize = 1;
    m_autoScreen = 0;
    m_view = 0;
    m_list = 0;
    m_plainText = 0;
    m_busy = FALSE;
    m_autoScreen = new AutoScreen;
    CreateTTSHandle();
    clearWFlags(WStyle_Minimize);
    initUI();
}

CListWindow::~CListWindow()
{
    if (m_plainText) {
        delete[] m_plainText;
        m_plainText = 0;
    }
}

void CListWindow::initUI()
{
    setCaption(tr("写作攻略"));
    m_layout = new QVBoxLayout(this);
    loadData();
}

void CListWindow::loadData()
{
    if (m_bin->error() != 0)
        return;
    char *text = 0;
    FILE *fp = fopen(NOAH_PATH_C(m_bin->fileName().latin1()), "rb");
    if (fp == NULL)
        return;
    unsigned char type;
    unsigned char c;
    unsigned char buf[4];
    int i, j, n;
    fseek(fp, m_bin->headSize() + m_bin->catalogOffset(), SEEK_SET);
    fseek(fp, m_offset, SEEK_CUR);
    fread(&type, 1, 1, fp);
    if (type == 1) {                                /* a catalogue */
        setName("CatalogWindow");
        m_list = new CListView(this);
        SetCustomButtons(0);
        m_layout->addWidget(m_list);
        connect(m_list, SIGNAL(signal_EnterPress(QListViewItem *)), this, SLOT(slot_open( QListViewItem * )));
        connect(m_list, SIGNAL(clicked ( QListViewItem * )), this, SLOT(slot_open( QListViewItem * )));
        QList<ECatalog> list;
        list.setAutoDelete(TRUE);
        unsigned char count;
        fread(&count, 1, 1, fp);
        for (i = 0; i < count; i++) {
            n = fread(buf, 1, 3, fp);
            buf[n] = 0;
            ECatalog *cat = new ECatalog;
            cat->title = 0;
            for (j = 0; j < n; j++)
                cat->title += (int)(buf[j] * pow(16, j * 2));
            list.append(cat);
        }
        for (i = 0; i < count; i++) {
            n = fread(buf, 1, 3, fp);
            buf[n] = 0;
            int offset = 0;
            for (int k = 0; k < n; k++)
                offset += (int)(buf[k] * pow(16, k * 2));
            list.at(i)->data = offset;
        }
        for (i = count - 1; i >= 0; i--) {
            fseek(fp, m_bin->headSize() + m_bin->dataOffset(), SEEK_SET);
            fseek(fp, list.at(i)->title, SEEK_CUR);
            std::vector<unsigned char> title;
            while (1) {
                fread(&c, 1, 1, fp);
                if (c == '\t')
                    break;
                title.push_back(c);
            }
            text = new char[title.size() + 1];
            memset(text, 0, title.size() + 1);
            for (unsigned int k = 0; k < title.size(); k++)
                text[k] = title[k];
            title.clear();
            new CCatalogListItem(m_bin, list.at(i)->data,
                                 QTextCodec::codecForName("GBK")->toUnicode(text), m_list);
            if (text) {
                delete[] text;
                text = 0;
            }
            m_list->setCurrentItem(m_list->firstChild());
        }
    } else if (type == 2) {                         /* an article */
        fread(&c, 1, 1, fp);
        n = fread(buf, 1, 3, fp);
        buf[n] = 0;
        int offset = 0;
        for (int k = 0; k < n; k++)
            offset += (int)(buf[k] * pow(16, k * 2));
        int len;
        if (c == 3) {                               /* text */
            SetCustomButtons(2);
            setName("ArticleWindow");
            m_view = new XZGLTextBrowser(this);
            m_view->setHScrollBarMode(QScrollView::AlwaysOff);
            m_view->setTextFormat(RichText);
            m_layout->addWidget(m_view);
            readData(fp, offset, &text, &len);
            text[len] = 0;
            JustText(&text, len);
            m_view->setText(QTextCodec::codecForName("GBK")->toUnicode(text));
            if (text) {
                delete[] text;
                text = 0;
            }
        } else if (c == 2) {                        /* a picture */
            QLabel *label = new QLabel(this);
            m_layout->addWidget(label);
            readData(fp, offset, &text, &len);
            text[len] = 0;
            QPixmap pixmap;
            pixmap.loadFromData((unsigned char *)text, len, "BMP");
            label->setPixmap(pixmap);
            if (text) {
                delete[] text;
                text = 0;
            }
        }
    }
    fclose(fp);
}

/* Reads the data at the offset: a length of 4 bytes, then the bytes. */
void CListWindow::readData(FILE *fp, int offset, char **text, int *len)
{
    fseek(fp, m_bin->headSize() + m_bin->dataOffset(), SEEK_SET);
    fseek(fp, offset, SEEK_CUR);
    unsigned char buf[8];
    int n = fread(buf, 1, 4, fp);
    buf[n] = 0;
    int size = 0;
    for (int i = 0; i < n; i++)
        size += (int)(buf[i] * pow(16, i * 2));
    *text = new char[size + 1];
    memset(*text, 0, size + 1);
    *len = fread(*text, 1, size, fp);
}

/* Makes rich text of the article: line ends, 4 switches bold blue on and off,
   0x1c is a middle dot. The old text is freed. */
void CListWindow::JustText(char **text, int len)
{
    char *src = *text;
    if (src == 0)
        return;
    int richLen = len;
    int plainLen = len;
    bool on = TRUE;
    int i;
    for (i = 0; i < len; i++) {
        if (src[i] == 0)
            break;
        if (src[i] == '\r') {
            if (src[i + 1] == '\n') {
                richLen += 2;
                i++;
            }
        } else if (src[i] == 4) {
            if (on)
                richLen += 24;
            else
                richLen += 10;
            on = !on;
            plainLen--;
        } else if (src[i] == 0x1c) {
            richLen++;
            plainLen++;
        }
    }
    char *rich = new char[richLen + 1];
    memset(rich, 0, richLen + 1);
    m_plainText = new char[plainLen + 1];
    memset(m_plainText, 0, plainLen + 1);
    i = 0;
    int r = 0;
    int p = 0;
    on = TRUE;
    while (i < len && r < richLen && p < plainLen) {
        if (src[i] == '\r' && src[i + 1] == '\n') {
            strcat(rich, "<br>");
            r += 4;
            m_plainText[p] = src[i];
            m_plainText[p + 1] = src[i + 1];
            p += 2;
            i += 2;
        } else if (src[i] == 4) {
            if (on) {
                strcat(rich, "<font color=\"#0000FF\">");
                r += 25;
                strcat(rich, "<b>");
            } else {
                strcat(rich, "</b>");
                strcat(rich, "</font>");
                r += 11;
            }
            on = !on;
            i++;
        } else if (src[i] == 0x1c) {
            strcat(rich, "·");
            r += 2;
            strcat(m_plainText, "·");
            p += 2;
            i++;
        } else {
            rich[r] = src[i];
            r++;
            m_plainText[p] = src[i];
            p++;
            i++;
        }
    }
    delete[] src;
    *text = rich;
}

void CListWindow::setTextviewFont()
{
    int size;
    switch (m_fontSize) {
    case 0:
        size = 12;
        break;
    case 2:
        size = 24;
        break;
    default:
        size = 16;
        break;
    }
    QFont f = font();
    f.setPointSize(size);
    if (m_view) {
        unsigned int y = m_view->contentsY();
        unsigned int height = m_view->contentsHeight();
        m_view->setFont(f);
        m_view->setText(m_view->text());
        unsigned int newHeight = m_view->contentsHeight();
        m_view->setContentsPos(0, (unsigned int)((float)y * (float)newHeight / (float)height));
    }
    if (m_list)
        m_list->setFont(f);
}

void CListWindow::slot_open(QListViewItem *item)
{
    if (item && m_list->currentItem()) {
        int offset = ((CCatalogListItem *)m_list->currentItem())->offset();
        CListWindow *w = new CListWindow(m_bin, offset, this);
        connect(w, SIGNAL(WillClose()), this, SLOT(ChildClose()));
        w->exec(TRUE);
    }
}

void CListWindow::ChildClose()
{
}

void CListWindow::showEvent(QShowEvent *e)
{
    setGeometry(0, 26, 320, 212);
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
    QWidget::showEvent(e);
}

void CListWindow::closeEvent(QCloseEvent *e)
{
    if (TTS_GetCurrentState() == 1) {
        m_autoScreen->stopTimer();
        TTS_PlayStop();
    }
    QDialog::closeEvent(e);
    emit WillClose();
}

void CListWindow::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        if (TTS_GetCurrentState() == 1) {
            m_autoScreen->stopTimer();
            TTS_PlayStop();
        } else {
            QDialog::keyPressEvent(e);
        }
    } else {
        QDialog::keyPressEvent(e);
    }
}
QImage CListWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    bool pressed = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_fontSize == 1)
            return QImage(ICON("zoomin.png"));
        else if (m_fontSize == 2)
            return QImage(ICON("zoomout.png"));
        else
            return QImage(ICON("zoomin.png"));
    case WindowDecorationInterface::ExtraB:
        if (pressed)
            return QImage(ICON("tts_clk.png"));
        else
            return QImage(ICON("tts.png"));
    }
    return QImage();
}

void CListWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (m_busy) {
        NMTitleButtonsInterface::ButtonClicked(b);
        return;
    }
    m_busy = TRUE;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (TTS_GetCurrentState() == 1) {
            m_autoScreen->stopTimer();
            TTS_PlayStop();
        }
        m_fontSize++;
        if (m_fontSize > 2)
            m_fontSize = 0;
        setTextviewFont();
        break;
    case WindowDecorationInterface::ExtraB: {
        int state = TTS_GetCurrentState();
        if (state == 1) {
            m_autoScreen->stopTimer();
            TTS_PlayStop();
        } else if (state == 0) {
            TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
            if (param == 0)
                return;
            param->volume = 0;
            param->speed = 0;
            param->tone = 0;
            param->language = 0;
            param->role = 0;
            int r = TTS_PlaySound(param, "...");    /* a test whether the sound device is free */
            free(param);
            TTS_PlayStop();
            if (r == 3)
                QMessageBox::warning(0, QTextCodec::codecForName("GBK")->toUnicode("提示"),
                                     QTextCodec::codecForName("GBK")->toUnicode("声音设备正在被占用"),
                                     QTextCodec::codecForName("GBK")->toUnicode("确定"));
            else
                m_autoScreen->procScrollScreen(m_view, this);
        }
        break;
    }
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    m_busy = FALSE;
}

QString CListWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip = "";
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("放大或者缩小");
        break;
    case WindowDecorationInterface::ExtraB:
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void CListWindow::CreateTTSHandle()
{
    QString path = QPEApplication::qpeDir() + "./data/tts/Resource.dat";
    TTS_Init(path.latin1());
}

/* Called by AutoScreen for each page; the text is not used (vendor). */
void CListWindow::playTTS(QString text, bool b)
{
    soundTTS(text, b);
}

void CListWindow::soundTTS(QString text, bool b)
{
    procTTS();
}

void CListWindow::procTTS()
{
    QString text(QTextCodec::codecForName("gbk")->fromUnicode(m_view->visibleText()));
    text.replace(QRegExp("<[^>]*>"), "...");
    tts(text.latin1());
}

void CListWindow::tts(const char *text)
{
    TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
    if (param == 0)
        return;
    param->volume = 0;
    param->speed = 0;
    param->tone = 0;
    param->language = 0;
    param->role = 0;
    Config cfg("tts");
    cfg.setGroup("config");
    param->volume = cfg.readNumEntry("Volume", 0);
    param->speed = cfg.readNumEntry("VoiceSpeed", 1);
    param->tone = cfg.readNumEntry("VoiceTone", 2);
    param->language = cfg.readNumEntry("Language", 3);
    param->role = cfg.readNumEntry("Role", 4);
    TTS_PlayStop();
    TTS_PlaySound(param, text);
    free(param);
}
