/*
 * copyright.cpp: CopyrightIntroduction, the copyright window (see
 * copyright.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <qfont.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include "idiomglobal.h"
#include "copyright.h"
#include "nmcommonwidget.h"
#include "captureword.h"
#include "dictquery.h"
#include "dictsetup.h"
#include "xhparser.h"
#include "tts.h"

int CopyrightIntroduction::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

void CopyrightIntroduction::ButtonClicked(WindowDecorationInterface::Button b)
{
    m_pView->clearSelection();
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        TTS_PlayStop();
        procZoom();
        break;
    case WindowDecorationInterface::ExtraB:
        procSound(m_pView->visibleText(), 0);
        break;
    default:
        break;
    }
}

QImage CopyrightIntroduction::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_fontSize == 12)
                path += QString("zoomin_clk.png");
            else if (m_fontSize == 16)
                path += QString("zoomin_clk.png");
            else
                path += QString("zoomout_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            path += QString("tts_clk.png");
            break;
        default:
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_fontSize == 12)
                path += QString("zoomin.png");
            else if (m_fontSize == 16)
                path += QString("zoomin.png");
            else
                path += QString("zoomout.png");
            break;
        case WindowDecorationInterface::ExtraB:
            path += QString("tts.png");
            break;
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

QString CopyrightIntroduction::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("font Zoom in/out");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("TTS word sound");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

/* F5 reads the text and goes on to NMQWidget::event (modernchi's window
   returns TRUE). */
bool CopyrightIntroduction::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (isVisible())
            QApplication::postEvent(topData()->qwsManager,
                                    new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    } else if (e->type() == QEvent::WindowDeactivate) {
        /* nothing: the reading goes on (vendor; the other windows stop it) */
    } else if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        m_pView->clearSelection();
        if (ke->key() != Key_F5)
            TTS_PlayStop();
        if (ke->key() == Key_Escape)
            return close();
        if (ke->key() == Key_Left || ke->key() == Key_F9) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageUp, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
        } else if (ke->key() == Key_F5) {
            procSound(m_pView->visibleText(), 0);
        } else if (ke->key() == Key_Right || ke->key() == Key_F10) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageDown, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
        }
    }
    return NMQWidget::event(e);
}

/* A tap selection captures the word (its rect and point are not kept);
   other selections open the menu. */
void CopyrightIntroduction::handleTextSelected(const QString &text, const QRect &rect,
                                               const QPoint &pos,
                                               NMQTextView::TextSelectionMethod method)
{
    TTS_PlayStop();
    m_selText = "";
    if (method == 0) {
        m_selText = m_pParser->StripHeadword(text);
        CaptureWord cw(m_selText, rect, pos, this, "CaptureWord", TRUE, 0);
        cw.exec(FALSE);
    } else {
        m_selText = text;
        m_selRect = rect;
        m_selPos = pos;
        m_pMenu->popup(pos, 0);
    }
}

void CopyrightIntroduction::procTranslate()
{
    TTS_PlayStop();
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

void CopyrightIntroduction::procSelTextTTS()
{
    procSound(m_selText, 0);
}

/* Reads text, or stops the reading. mode is not used. The third pattern
   was meant as "</font>": "\f" is a form feed (vendor). */
void CopyrightIntroduction::procSound(QString text, unsigned char)
{
    if (TTS_GetCurrentState() == 1) {
        TTS_PlayStop();
        return;
    }
    QString s("");
    s += text;
    s.replace(QRegExp(QString("~"), TRUE, FALSE), QString(""));
    s.replace(QRegExp(QString("<font[^>]*>"), TRUE, FALSE), QString("..."));
    s.replace(QRegExp(QString("<\font>"), TRUE, FALSE), QString("..."));
    s.replace(QRegExp(QString("<br>"), TRUE, FALSE), QString("..."));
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
    TTS_PlaySound(param, s.local8Bit().data());
    free(param);
}

CopyrightIntroduction::~CopyrightIntroduction()
{
    TTS_Uninit();
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
    if (m_pParser) {
        delete m_pParser;
        m_pParser = 0;
    }
    if (m_pMenu) {
        delete m_pMenu;
        m_pMenu = 0;
    }
}

/* Shows the window with the setup's font size. */
void CopyrightIntroduction::displayWidget()
{
    CDictSetup setup;
    QFont font;
    switch ((unsigned short)setup.GetFontSize()) {
    case FONTSIZE_MEDIUM:
        m_fontSize = 16;
        break;
    case FONTSIZE_SMALL:
        m_fontSize = 12;
        break;
    case FONTSIZE_LARGE:
        m_fontSize = 24;
        break;
    }
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    m_pView->setText(m_pView->text());
    QWidget::show();
}

/* The size comes from the setup, not from the window: 16 -> 24 -> 12 -> 16
   points, the setup's size 0/1/2 saved with it. */
void CopyrightIntroduction::procZoom()
{
    QFont font;
    CDictSetup setup;
    switch ((unsigned short)setup.GetFontSize()) {
    case FONTSIZE_MEDIUM:
        m_fontSize = 16;
        break;
    case FONTSIZE_SMALL:
        m_fontSize = 12;
        break;
    case FONTSIZE_LARGE:
        m_fontSize = 24;
        break;
    }
    if (m_fontSize == 16) {
        m_fontSize = 24;
        setup.SetFontSize(FONTSIZE_LARGE);
    } else if (m_fontSize == 24) {
        m_fontSize = 12;
        setup.SetFontSize(FONTSIZE_SMALL);
    } else {
        m_fontSize = 16;
        setup.SetFontSize(FONTSIZE_MEDIUM);
    }
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    m_pView->setText(m_pView->text());
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void CopyrightIntroduction::procSelTextCapture()
{
    m_selText = m_pParser->StripHeadword(m_selText);
    CaptureWord cw(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pView->clearSelection();
}

void CopyrightIntroduction::procSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

void CopyrightIntroduction::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

void CopyrightIntroduction::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    NMQWidget::closeEvent(e);
}

void CopyrightIntroduction::procSelTextTranslate()
{
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

CopyrightIntroduction::CopyrightIntroduction(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, FALSE), m_pView(0), m_pParser(0), m_pMenu(0)
{
    setCaption(tr("Copyright"));
    CDictSetup setup;
    QFont font;
    switch ((unsigned short)setup.GetFontSize()) {
    case FONTSIZE_MEDIUM:
        m_fontSize = 16;
        break;
    case FONTSIZE_SMALL:
        m_fontSize = 12;
        break;
    case FONTSIZE_LARGE:
        m_fontSize = 24;
        break;
    }
    font.setPointSize(m_fontSize);
    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 214);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setFont(font);
    m_pView->setText(m_pView->text());
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setText(tr("CopyrightIntro"));
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    m_opieDir = getenv("OPIEDIR");
    QString imageDir = QString(m_opieDir) + "/pics/np1000/dict/";
    if (!m_pParser)
        m_pParser = new XHSYParser(imageDir, 16);
    QString resource = m_opieDir + "/data/tts/" + "Resource.dat";
    TTS_Init(resource.ascii());
    SetCustomButtons(2);
    clearWFlags(WStyle_Minimize);
    setFixedSize(320, 240);
    move(-1, -1);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_ContextHelp);
    m_pMenu = new QPopupMenu(this, 0);
    /* "Cature" (vendor) */
    m_pMenu->insertItem(tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(tr("TTS"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pMenu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
}
