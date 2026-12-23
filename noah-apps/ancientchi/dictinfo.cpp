/*
 * dictinfo.cpp: GCDictInfo, the "About" window (see dictinfo.h).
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
/* Not used. gcc 4.1's code for GetButtonImage() depends on the declarations
   before it (notes 21); with this header it is the vendor's. */
#include <ctype.h>

int GCDictInfo::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

void GCDictInfo::closeEvent(QCloseEvent *e)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    m_pCanceler->m_bReported = TRUE;
    QWidget::closeEvent(e);
}

void GCDictInfo::procCaptureWord()
{
    CaptureWord cw(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pView->clearSelection();
}

/* A tap selection captures the word; other selections open the menu. */
void GCDictInfo::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                    NMQTextView::TextSelectionMethod method)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    m_selText = text;
    m_selRect = rect;
    m_selPos = pos;
    if (method == 0)
        procCaptureWord();
    else
        QTimer::singleShot(0, this, SLOT(procPopupMenu()));
}

int GCDictInfo::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void GCDictInfo::procCaptureSentences()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

/* The zoom cycle 16 -> 24 -> 12 -> 16 points, stored in the setup. */
void GCDictInfo::procZoom()
{
    QFont font;
    if (m_fontSize == 16)
        m_fontSize = 24;
    else if (m_fontSize == 24)
        m_fontSize = 12;
    else if (m_fontSize == 12)
        m_fontSize = 16;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    GCSetFontSize(m_fontSize);
    m_pView->setText(QObject::tr("Introduction"));
}

void GCDictInfo::procTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

/* The visible text, aloud; a second press stops it. */
void GCDictInfo::procTTS()
{
    if (g_GC_bTTSFlag) {
        if (TTS_GetCurrentState() == 1) {
            if (m_pAutoScreen)
                m_pAutoScreen->stopTimer();
            TTS_PlayStop();
            return;
        }
        QString s("");
        s += m_pView->visibleText();
        s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
        soundTTS(s, 0);
    }
}

/* Speaks text; the mode is not used. */
void GCDictInfo::soundTTS(QString text, unsigned char)
{
    GCTTSSetMode(QString(QTextCodec::codecForName("gbk")->fromUnicode(text)).latin1());
}

void GCDictInfo::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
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

bool GCDictInfo::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() != Key_F5) {
            if (m_pAutoScreen)
                m_pAutoScreen->stopTimer();
            TTS_PlayStop();
        }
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
        if (m_pAutoScreen)
            m_pAutoScreen->stopTimer();
        TTS_PlayStop();
    }
    return NMQWidget::event(e);
}

GCDictInfo::GCDictInfo(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pAutoScreen(0)
{
    setCaption(QObject::tr("About"));
    setFixedSize(320, 214);
    m_pCanceler = new TranslateCanceler(this);

    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 214);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->viewport()->installEventFilter(m_pCanceler);
    m_fontSize = GCGetFontSize();
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    m_pView->setText(QObject::tr("Introduction"));
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)));

    m_pMenu = new QPopupMenu(this, 0);
    m_pMenu->insertItem(tr("Capture Word"), this, SLOT(procCaptureWord()));
    m_pMenu->insertItem(tr("Translate"), this, SLOT(procTranslate()));
    m_pMenu->insertItem(tr("TTS"), this, SLOT(proSelTextTTS()));
    m_pMenu->insertItem(tr("UDStech"), this, SLOT(proSelTextSouci()));
    m_pMenu->insertItem(tr("Search Sentences"), this, SLOT(procCaptureSentences()));

    m_pAutoScreen = new AutoScreen;
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFocusProxy(m_pView);
    SetCustomButtons(2);
    clearWFlags(WStyle_ContextHelp);
    move(-1, -1);
    show();
}

GCDictInfo::~GCDictInfo()
{
    if (m_pAutoScreen) {
        delete m_pAutoScreen;
        m_pAutoScreen = 0;
    }
}

QImage GCDictInfo::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
            if (g_GC_bTTSFlag)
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
            if (g_GC_bTTSFlag)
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

QString GCDictInfo::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

/* AutoScreen's callback: the visible text, aloud (text is not used). */
void GCDictInfo::playTTS(QString, bool b)
{
    QString s("");
    s += m_pView->visibleText();
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    soundTTS(s, b);
}

void GCDictInfo::proSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

void GCDictInfo::proSelTextTTS()
{
    soundTTS(m_selText, 0);
}

void GCDictInfo::procPopupMenu()
{
    m_pMenu->popup(QCursor::pos(), 0);
}
