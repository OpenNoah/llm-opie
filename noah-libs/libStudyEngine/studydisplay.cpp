/*
 * studydisplay.cpp: see studydisplay.h. Reconstructed from the vendor library
 * (NP1501, g++ 4.1.2).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include <qcursor.h>
#include <qlabel.h>
#include <qpopupmenu.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/config.h>
#define DICTDATAPARSER_COLORPINYIN
#include "dictdataparser.h"
#include "dictquery.h"
#include "tts.h"
#include "mycaptureword.h"
#include "studydisplay.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

/* Speaks text (GBK) with the "tts" settings. */
void StudyDisplay::Study_TTSSetMode(const char *text)
{
    TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
    param->volume = 0;
    param->speed = 0;
    param->tone = 0;
    param->language = 0;
    param->role = 0;
    Config cfg("tts");
    cfg.setGroup("config");
    param->volume = cfg.readNumEntry("Volume", 0);
    param->speed = cfg.readNumEntry("VoiceSpeed", 0);
    param->tone = cfg.readNumEntry("VoiceTone", 0);
    param->language = cfg.readNumEntry("Language", 2);
    param->role = cfg.readNumEntry("Role", 19);
    TTS_PlaySound(param, text);
    free(param);
}

StudyDisplay::StudyDisplay(QString text, int attr, QWidget *parent, const char *name, WFlags f,
                           bool)
    : NMQWidget(parent, name, f), m_title("")
{
    setCaption(QObject::tr("entend study"));    /* Vendor bug: for "extend study" */
#ifdef NOAH_HOST_RESIZE
    setFixedSize(320, 214);     /* what shows of it */
#else
    setFixedSize(320, 240);
#endif
    qt_vendor_reserved = TRUE;
    m_attr = attr;
    m_label = new QLabel(this);
    m_label->setGeometry(8, -1, 312, 25);
    char color[7] = "000000";
    sprintf(color, "%06x", 0xde4200);
    m_title = QString("<font color=\"#%1\">%2</font>").arg(QString(color))
                  .arg(g_Study_ptGlobalVar->word);
    m_label->setAlignment(AlignLeft | AlignVCenter);
    m_label->setFont(QFont("noah", 16, QFont::Bold));
    /* Vendor bug: latin1() of the title: a Chinese word is not shown. */
#ifdef NOAH_HOST_PORT
    m_label->setText(noahFromGbk(m_title));
#else
    m_label->setText(tr(m_title.latin1()));
#endif
    m_text += "[";
    m_text += QTextCodec::codecForName("gbk")->toUnicode(g_CB_pttAttr->attr[m_attr].name);
    m_text += "]";
    m_text += "<br>";
    m_text += text;
    m_count = g_CB_ptWord->attr[m_attr].count;
    m_current = 0;
    m_view = new NMQTextView(this);
    m_view->setGeometry(0, 25, 320, 189);
    m_view->setTextFormat(RichText);
    m_view->setFrameStyle(QFrame::NoFrame);
    m_view->setBackgroundColor(white);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setVScrollBarMode(QScrollView::Auto);
    m_view->setFixedSize(320, 189);
    connect(m_view, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    m_menu = new QPopupMenu(this);
    m_menu->insertItem(tr("Capture Word"), this, SLOT(procCaptureWord()));
    m_menu->insertItem(tr("Translate"), this, SLOT(procTranslate()));
    m_menu->insertItem(tr("TTS"), this, SLOT(proSelTextTTS()));
    SetCustomButtons(2);
    setFocusProxy(m_view);
    clearWFlags(WStyle_Minimize);
    display(m_text);
#ifdef NOAH_HOST_RESIZE
    NoahPage *page = new NoahPage(this);
    page->add(m_label, 8, -1, NoahPage::End, 24);
    page->add(m_view, 0, 25, NoahPage::End, NoahPage::End);
#endif
}

StudyDisplay::~StudyDisplay()
{
}

QImage StudyDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    /* Vendor quirk: the device's directory, not QPEApplication::qpeDir(). */
    QString path = QString::fromLocal8Bit("/opt/QtPalmtop");
    bool first = isFirstAttrFlag();
    bool last = isLastAttrFlag();
    if (b == 4) {
        if (!last)
            path += QString((state & 1) && (state & 2) ? "/pics/np1000/dict/pgdn_clk.png"
                                                        : "/pics/np1000/dict/pgdn.png");
        else
            path += QString("/pics/np1000/dict/pgdn_gry.png");
    } else if (b == 5) {
        if (!first)
            path += QString((state & 1) && (state & 2) ? "/pics/np1000/dict/pgup_clk.png"
                                                        : "/pics/np1000/dict/pgup.png");
        else
            path += QString("/pics/np1000/dict/pgup_gry.png");
    }
    return QImage(path);
}

void StudyDisplay::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    NMQWidget::closeEvent(e);
}

void StudyDisplay::procCaptureWord()
{
    MyCaptureWord capture(m_selected, m_selRect, m_selPos, this, "CaptureWord", TRUE);
    capture.exec(FALSE);
    m_view->clearSelection();
}

/* A tap looks the word up at once, a dragged selection opens the menu. */
void StudyDisplay::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                      NMQTextView::TextSelectionMethod method)
{
    TTS_PlayStop();
    m_selected = text;
    m_selRect = rect;
    m_selPos = pos;
    if (method == 0)
        procCaptureWord();
    else
        QTimer::singleShot(0, this, SLOT(procPopupMenu()));
}

void StudyDisplay::procPopupMenu()
{
    m_menu->exec(QCursor::pos());
}

void StudyDisplay::procPopupMenuHide()
{
    m_view->clearSelection();
}

void StudyDisplay::display(QString &text)
{
    if (text.unicode()) {
        m_view->setText(text);
        show();
    }
}

void StudyDisplay::procTranslate()
{
    DictQueryClient::Query(m_selected, DICT_TRANSLATE);
}

void StudyDisplay::proSelTextTTS()
{
#ifdef NOAH_HOST_PORT       /* host builds: no speech engine */
    noahNotSupported();
    return;
#endif
    soundTTS(m_selected, 0);
}

/* Speaks the text without its HTML tags. */
void StudyDisplay::soundTTS(QString text, unsigned char)
{
    QString s("");
    s += text;
    s.replace(QRegExp("<[^>]*>"), "...");
    QCString gbk = QTextCodec::codecForName("gbk")->fromUnicode(s);
    Study_TTSSetMode(QString(gbk).latin1());
}

/* The part between two marks as phonetic, in colour. Not used. */
QString StudyDisplay::parseString(const QString s, const QChar mark)
{
    QString result;
    QString text(s);
    int pos = text.find(mark);
    if (pos != -1) {
        result += text.left(pos);
        text = text.mid(pos + 1);
        char color[7] = "000000";
        sprintf(color, "%06x", 0xde4200);
        result += QString("<font color=\"#%1\">%2</font>").arg(QString(color))
                      .arg(ParserBase::ParseInlinePhonetic(text, mark, FALSE));
        result += text.mid(text.find(mark) + 1);
    } else {
        result = s;
    }
    return result;
}

QString StudyDisplay::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case 4:
        tip = QObject::tr("\xcf\xc2\xd2\xbb\xcc\xf5");      /* 下一条 (next) */
        break;
    case 5:
        tip = QObject::tr("\xc9\xcf\xd2\xbb\xcc\xf5");      /* 上一条 (previous) */
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

/* The attribute's text number index as HTML. */
QString StudyDisplay::displayContent(unsigned int index)
{
    m_content = QString("");
    m_content += "[";
    m_content += QTextCodec::codecForName("gbk")->toUnicode(g_CB_pttAttr->attr[m_attr].name);
    m_content += "]";
    m_content += "<br>";
    memset(m_buf, 0, sizeof(char *));   /* Vendor quirk: 4 bytes, not the array */
    CBGetDirAttrContentByIndex(g_CB_ptWord->attr[m_attr].addr[index], m_buf);
    m_string = QTextCodec::codecForName("gbk")->toUnicode(m_buf);
    m_string.replace(QRegExp(QString(QChar(0x000d))), "<br>");
    m_string.replace(QRegExp(QString(QChar(0x0008))), "");
    if (g_Study_ptGlobalVar->english)
        m_content += ParserBase::ParseInlinePhonetic(m_string, QChar(0x0003), FALSE);
    else
        m_content += ParserBase::ParseInlineColorPinyin(m_string, QChar(0x0007));
    return m_content;
}

bool StudyDisplay::isFirstAttrFlag() const
{
    return m_current == 0;
}

void StudyDisplay::procPrev()
{
    if (m_current != 0) {
        m_current--;
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
        QString text = displayContent(m_current);
        display(text);
    }
}

void StudyDisplay::procNext()
{
    if (m_current < m_count - 1) {
        m_current++;
        /* repaint the title bar (the buttons change) */
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
        QString text = displayContent(m_current);
        display(text);
    }
}

bool StudyDisplay::isLastAttrFlag() const
{
    return m_current == m_count - 1;
}

int StudyDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

int StudyDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void StudyDisplay::ButtonClicked(WindowDecorationInterface::Button b)
{
    bool first = isFirstAttrFlag();
    bool last = isLastAttrFlag();
    switch (b) {
    case 4:
        if (!last)
            procNext();
        break;
    case 5:
        if (!first)
            procPrev();
        break;
    }
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

bool StudyDisplay::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        TTS_PlayStop();
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Left:
        case Key_F9:
            procPrev();
            break;
        case Key_Right:
        case Key_F10:
            procNext();
            break;
        }
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    }
    return NMQWidget::event(e);
}
