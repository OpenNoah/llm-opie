/*
 * dictinfo.cpp: NTDictInfo, the "About" window (see dictinfo.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include "dictinfo.h"
#include "translatecanceler_v2.h"
#include "captureword.h"
#include "dictquery.h"
#include "nmcommonwidget.h"
#include "tts.h"

void NTDictInfo::proSelTextTTS()
{
    if (g_NT_ptGlobalVar->bTTS)
        soundTTS(m_selText, 0);
}

/* The visible text, aloud; a second press stops it. */
void NTDictInfo::procTTS()
{
    if (TTS_GetCurrentState() == 1) {
        stopTTS();
        return;
    }
    if (g_NT_ptGlobalVar->bTTS) {
        QString s("");
        s = m_pView->visibleText();
        s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
        soundTTS(s, 0);
    }
}

int NTDictInfo::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

void NTDictInfo::closeEvent(QCloseEvent *e)
{
    stopTTS();
    m_pCanceler->m_bReported = TRUE;
    QWidget::closeEvent(e);
}

void NTDictInfo::procCaptureWord()
{
    CaptureWord cw(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pView->clearSelection();
}

/* A tap selection captures the word; other selections open the menu. */
void NTDictInfo::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                    NMQTextView::TextSelectionMethod method)
{
    stopTTS();
    m_selText = text;
    m_selRect = rect;
    m_selPos = pos;
    if (method == 0)
        procCaptureWord();
    else
        QTimer::singleShot(0, this, SLOT(procPopupMenu()));
}

int NTDictInfo::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

/* The zoom cycle 16 -> 24 -> 12 -> 16 points, stored in the setup. */
void NTDictInfo::procZoom()
{
    stopTTS();
    QFont font;
    if (m_fontSize == 16)
        m_fontSize = 24;
    else if (m_fontSize == 24)
        m_fontSize = 12;
    else if (m_fontSize == 12)
        m_fontSize = 16;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    NTSetFontSize(m_fontSize);
    m_pView->setText(QObject::tr("Introduction"));
}

void NTDictInfo::procTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

void NTDictInfo::procCaptureSentences()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

void NTDictInfo::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procZoom();
        break;
    case WindowDecorationInterface::ExtraB:
        procTTS();
        break;
    default:
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

bool NTDictInfo::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() != Key_F5)
            stopTTS();
        switch (ke->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_F5:
            procTTS();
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
        stopTTS();
    }
    return NMQWidget::event(e);
}

NTDictInfo::NTDictInfo(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pAutoScreen(0)
{
    setCaption(QObject::tr("About"));
    setFixedSize(320, 216);
    m_pCanceler = new TranslateCanceler(this);

    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 216);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->viewport()->installEventFilter(m_pCanceler);
    m_fontSize = NTGetFontSize();
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    m_pView->setText(QObject::tr("Introduction"));
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));

    m_pMenu = new QPopupMenu(this, 0);
    m_pMenu->insertItem(tr("Capture Word"), this, SLOT(procCaptureWord()));
    m_pMenu->insertItem(tr("Translate"), this, SLOT(procTranslate()));
    m_pMenu->insertItem(tr("TTS"), this, SLOT(proSelTextTTS()));
    m_pMenu->insertItem(tr("UDStech"), this, SLOT(proSelTextSouci()));
    m_pMenu->insertItem(tr("Search Sentences"), this, SLOT(procCaptureSentences()));

    m_pAutoScreen = new AutoScreen;
    setFocusProxy(m_pView);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    SetCustomButtons(2);
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    move(-1, -1);
    show();
}

NTDictInfo::~NTDictInfo()
{
    if (m_pAutoScreen) {
        delete m_pAutoScreen;
        m_pAutoScreen = 0;
    }
}

QImage NTDictInfo::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
            if (g_NT_ptGlobalVar->bTTS)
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
            if (g_NT_ptGlobalVar->bTTS)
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

/* AutoScreen's callback: the visible text, aloud (text is not used). */
void NTDictInfo::playTTS(QString, bool b)
{
    QString s("");
    s = m_pView->visibleText();
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    soundTTS(s, b);
}

QString NTDictInfo::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = QObject::tr("Click to zoom in/out.");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = QObject::tr("Click to play TTS voice of this screen.");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void NTDictInfo::proSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

void NTDictInfo::procPopupMenu()
{
    m_pMenu->exec(QCursor::pos(), 0);
}

/* Stops reading aloud (the automatic scrolling too). */
void NTDictInfo::stopTTS()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
}

/* Speaks text; the mode is not used. */
void NTDictInfo::soundTTS(QString text, unsigned char)
{
    NTTTSSetMode(QString(QTextCodec::codecForName("gbk")->fromUnicode(text)).latin1());
}
