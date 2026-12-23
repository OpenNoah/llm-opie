/*
 * dmversionwnd.cpp: DMVersionWnd (see dmversionwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include <qfont.h>
#include <qpopupmenu.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qwsmanager_qws.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "dmversionwnd.h"
#include "dmglobal.h"
#include "captureword.h"
#include "dictquery.h"
#include "longmanentryparser.h"
#include "nmcommondefs.h"
#include "tts.h"

static const int s_fontSizes[3] = { 12, 16, 24 };

DMVersionWnd::DMVersionWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_bTranslate(FALSE)
{
    printf("===========AppPreDir=======%s=====\n", GetAppPreDir());
    clearWFlags(WStyle_ContextHelp);
    m_picDir = QString(GetPicDir());
    SetCustomButtons(2);
    m_pView = new NMQTextView(this);
    m_pView->setFixedSize(320, 196);
    m_pView->setTextFormat(Qt::RichText);
    if (!connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
                 this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& , NMQTextView::TextSelectionMethod ))))
        printf("WARNING: connect tvText textSelected signal failed. \n");
    m_pMenu = new QPopupMenu(this);
    m_pMenu->insertItem(QObject::tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(QObject::tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(QObject::tr("TTS"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(QObject::tr("Search Word"), this, SLOT(procSelTextSouWord()));
    m_pMenu->insertItem(QObject::tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 216);
    move(-1, -1);
    setCaption(QObject::tr("About"));
}

DMVersionWnd::~DMVersionWnd()
{
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
}

void DMVersionWnd::show()
{
    printf("===========DMVersionWnd::show=============\n");
    ReadDictSetup();
    switch (m_options.fontSize) {
    case FONTSIZE_SMALL:
        m_fontSize = 12;
        break;
    case FONTSIZE_MEDIUM:
        m_fontSize = 16;
        break;
    case FONTSIZE_LARGE:
        m_fontSize = 24;
        break;
    }
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    m_pView->setText(QObject::tr("CopyRight"));
    QWidget::show();
}

void DMVersionWnd::close()
{
    printf("===========DMVersionWnd::close=============\n");
    QWidget::close();
}

void DMVersionWnd::closeEvent(QCloseEvent *e)
{
    stopTTS();
    m_bTranslate = FALSE;
    QWidget::closeEvent(e);
}

/* PageUp/F9 and PageDown/F10 page the text, Esc closes; any key stops the
   reading. WindowDeactivate stops the reading. */
bool DMVersionWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        update();
        qApp->processEvents();
    } else if (e->type() == QEvent::WindowDeactivate) {
        stopTTS();
    } else if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        int key = ke->key();
        stopTTS();
        QKeyEvent *ev;
        switch (key) {
        case Key_PageUp:
        case Key_F9:
            ev = new QKeyEvent(QEvent::KeyPress, Key_PageUp, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        case Key_PageDown:
        case Key_F10:
            ev = new QKeyEvent(QEvent::KeyPress, Key_PageDown, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        case Key_Escape:
            stopTTS();
            close();
            break;
        default:
            break;
        }
    }
    return NMQWidget::event(e);
}

void DMVersionWnd::keyPressEvent(QKeyEvent *)
{
}

void DMVersionWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        OnBtnZoominClick();
        break;
    case WindowDecorationInterface::ExtraB:
        OnBtnTTSClick();
        break;
    default:
        break;
    }
}

QImage DMVersionWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    bool clicked = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_fontSize != 24)
            path += QString(clicked ? "zoomin_clk.png" : "zoomin.png");
        else
            path += QString(clicked ? "zoomout_clk.png" : "zoomout.png");
        break;
    case WindowDecorationInterface::ExtraB:
        path += QString(clicked ? "tts_clk.png" : "tts.png");
        break;
    default:
        break;
    }
    return QImage(Dict_qembed_findData(path.latin1()));
}

int DMVersionWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

int DMVersionWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

QString DMVersionWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraB:
        return QObject::tr("Click to play TTS voice of this screen.");
    case WindowDecorationInterface::ExtraA:
        return QObject::tr("Click to zoom in/out.");
    default:
        return QString();
    }
}

void DMVersionWnd::OnBtnZoominClick()
{
    printf("===========DMVersionWnd::OnBtnZoominClick=============\n");
    stopTTS();
    zoom();
}

void DMVersionWnd::zoom()
{
    for (int i = 0; i < 3; i++) {
        if (m_fontSize == s_fontSizes[i]) {
            m_fontSize = s_fontSizes[(i + 1) % 3];
            break;
        }
    }
    printf("size=%d\n", m_fontSize);
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    m_pView->setText(QObject::tr("CopyRight"));
    SetFontSize();
    repaintTitleBar();
}

void DMVersionWnd::repaintTitleBar()
{
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void DMVersionWnd::ReadDictSetup()
{
    CDictSetup *setup = new CDictSetup;
    m_options = *setup->GetOptions();       /* never freed (vendor) */
    delete setup;
}

void DMVersionWnd::SetFontSize()
{
    CDictSetup *setup = new CDictSetup;
    E_DICTSETUP_FONTSIZE size;
    switch (m_fontSize) {
    case 12:
        size = FONTSIZE_SMALL;
        break;
    case 16:
        size = FONTSIZE_MEDIUM;
        break;
    case 24:
        size = FONTSIZE_LARGE;
        break;
    }
    setup->SetFontSize(size);
    delete setup;
}

void DMVersionWnd::OnBtnTTSClick()
{
    if (TTS_GetCurrentState() == 1) {
        stopTTS();
        return;
    }
    QString text = m_pView->visibleText();
    text.replace(QRegExp("<[^>]*>"), "...");
    m_bTTS = TRUE;
    procSound(text.local8Bit());
}

void DMVersionWnd::stopTTS()
{
    if (m_bTTS) {
        TTS_PlayStop();
        m_bTTS = FALSE;
    }
}

/* Reads text (GBK) aloud with the settings of the tts configuration. */
void DMVersionWnd::procSound(const char *text)
{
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
    TTS_PlaySound(param, text);
    free(param);
}

/* A tap opens the capture-word popup, a drag the menu. */
void DMVersionWnd::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                      NMQTextView::TextSelectionMethod method)
{
    QString dir = QPEApplication::qpeDir();
    dir += QString("/pics/np1000/dict/");
    LongmanEntryParser parser(dir, m_fontSize);
    printf("====5555=======CExplainWnd::handleTextSelected=====%s=====\n", text.ascii());
    m_selText = parser.StripHeadword(text);
    if (method == NMQTextView::SelectByTap) {
        printf("===========8888888888889999999===%s=====\n", text.ascii());
        CaptureWord dlg(m_selText, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
    } else {
        m_selText = text;
        m_selRect = rect;
        m_selPos = pos;
        m_pMenu->popup(pos);
    }
}

void DMVersionWnd::procSelTextCapture()
{
    CaptureWord dlg(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
}

void DMVersionWnd::procSelTextTranslate()
{
    m_bTranslate = TRUE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void DMVersionWnd::procTranslate()
{
    if (m_bTranslate)
        DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

void DMVersionWnd::procSelTextTTS()
{
    procSound(QTextCodec::codecForName("gbk")->fromUnicode(m_selText));
}

void DMVersionWnd::procSelTextSouWord()
{
    if (DictQueryClient::Query(m_selText, DICT_SOUCI) != QUERY_OK)
        printf("=======span dictionary search  failed !====\n");
}

void DMVersionWnd::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}
