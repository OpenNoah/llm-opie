/*
 * dictinfo.cpp: CHSDictInfo, the about window (see dictinfo.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <qfont.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "dictinfo.h"
#include "nmcommonwidget.h"
#include "translatecanceler_v2.h"
#include "captureword.h"
#include "dictquery.h"
#include "lmddparser.h"
#include "tts.h"

/* Speaks text without its tags. */
void CHSDictInfo::playTTS(QString text, bool)
{
    QString s = text.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
    param->volume = 0;
    param->speed = 0;
    param->tone = 0;
    param->language = 0;
    param->role = 0;
    Config cfg(QString("tts"), Config::User);
    cfg.setGroup(QString("config"));
    param->volume = cfg.readNumEntry(QString("Volume"), 0);
    param->speed = cfg.readNumEntry(QString("VoiceSpeed"), 0);
    param->tone = cfg.readNumEntry(QString("VoiceTone"), 0);
    param->language = cfg.readNumEntry(QString("Language"), 2);
    param->role = cfg.readNumEntry(QString("Role"), 19);
    TTS_PlaySound(param, QString(QTextCodec::codecForName("gbk")->fromUnicode(s)).latin1());
    free(param);
}

void CHSDictInfo::closeEvent(QCloseEvent *e)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    m_pCanceler->m_bReported = TRUE;
    QWidget::closeEvent(e);
}

/* Reads the visible text aloud, scrolling with it. */
void CHSDictInfo::procTTS()
{
    m_pAutoScreen->procScrollScreen(m_pView, this);
}

void CHSDictInfo::procSelTextTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
    m_pView->clearSelection();
}

/* Keys stop reading aloud; F5 starts or stops it; Left/F9 and Right/F10
   page the text. */
bool CHSDictInfo::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        if (m_pAutoScreen)
            m_pAutoScreen->stopTimer();
        TTS_PlayStop();
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_F5:
            if (TTS_GetCurrentState() == 1) {
                if (m_pAutoScreen)
                    m_pAutoScreen->stopTimer();
                TTS_PlayStop();
            } else {
                procTTS();
            }
            break;
        case Key_Left:
        case Key_F9: {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            break;
        }
        case Key_Right:
        case Key_F10: {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Next, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            break;
        }
        }
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (m_pAutoScreen)
            m_pAutoScreen->stopTimer();
        TTS_PlayStop();
    }
    return NMQWidget::event(e);
}

CHSDictInfo::CHSDictInfo(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(QObject::tr("LONGMANDD"));
    setFixedSize(320, 240);
    m_pCanceler = new TranslateCanceler(this);
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 214);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->viewport()->installEventFilter(m_pCanceler);
    m_pAutoScreen = new AutoScreen;
    m_pMenu = new QPopupMenu(this, 0);
    m_pMenu->insertItem(tr("GETWORD"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(tr("TTSSOUND"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(tr("TRANSLATE"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pMenu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    m_fontSize = CHSGetFontSize();
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    m_pView->setText(QObject::tr("DICTINTRO"));
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    /* libqte's np1500 QWidget field (the Close button's tip) */
    qt_vendor_reserved = TRUE;
    setFocusProxy(m_pView);
    SetCustomButtons(2);
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
}

void CHSDictInfo::procSelTextTTS()
{
    playTTS(m_selText, FALSE);
    m_pView->clearSelection();
}

/* A tap selection captures the word; other selections open the menu. */
void CHSDictInfo::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                     NMQTextView::TextSelectionMethod method)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    m_selText = text;
    m_selRect = rect;
    m_selPos = pos;
    if (method == 0)
        procSelTextCapture();
    else
        m_pMenu->popup(pos, 0);
}

int CHSDictInfo::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

/* Empty (vendor). */
void CHSDictInfo::paintEvent(QPaintEvent *)
{
}

CHSDictInfo::~CHSDictInfo()
{
    if (m_pAutoScreen) {
        delete m_pAutoScreen;
        m_pAutoScreen = 0;
    }
}

QImage CHSDictInfo::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_fontSize == 24)
                path += QString("zoomout_clk.png");
            else
                path += QString("zoomin_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_LMDD_GlobalVar->bTTS)
                path += QString("tts_clk.png");
            else
                path += QString("tts_gry.png");
            break;
        default:
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_fontSize == 24)
                path += QString("zoomout.png");
            else
                path += QString("zoomin.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_LMDD_GlobalVar->bTTS)
                path += QString("tts.png");
            else
                path += QString("tts_gry.png");
            break;
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

QString CHSDictInfo::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = QObject::tr("ZOOMINOUT");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = QObject::tr("TTSSOUND");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void CHSDictInfo::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procZoom();
        break;
    case WindowDecorationInterface::ExtraB:
        if (TTS_GetCurrentState() == 1) {
            if (m_pAutoScreen)
                m_pAutoScreen->stopTimer();
            TTS_PlayStop();
        } else {
            procTTS();
        }
        break;
    default:
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

/* 16 -> 24 -> 12 -> 16 points. */
void CHSDictInfo::procZoom()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    QFont font;
    if (m_fontSize == 16)
        m_fontSize = 24;
    else if (m_fontSize == 24)
        m_fontSize = 12;
    else if (m_fontSize == 12)
        m_fontSize = 16;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    CHSSetFontSize(m_fontSize);
    m_pView->setText(QObject::tr("DICTINTRO"));
}

/* The parser is never deleted (vendor). */
void CHSDictInfo::procSelTextCapture()
{
    QString dir = QPEApplication::qpeDir();
    QString path = dir + "/pics/np1000/dict/";
    LmddEntryParser *parser = new LmddEntryParser(path, 16);
    m_selText = parser->StripHeadword(m_selText);
    CaptureWord cw(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pView->clearSelection();
}

void CHSDictInfo::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

/* The selection, preprocessed as a headword, in all dictionaries. */
void CHSDictInfo::procSelTextSouci()
{
    QString s;
    procLmddString(s, QTextCodec::codecForName("gbk")->fromUnicode(m_selText));
    DictQueryClient::Query(QTextCodec::codecForName("gbk")->toUnicode(s.latin1()), DICT_SOUCI);
}

void CHSDictInfo::procTranslate()
{
    if (!m_pCanceler->m_bReported)
        DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}
