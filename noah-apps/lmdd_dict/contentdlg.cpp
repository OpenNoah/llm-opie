/*
 * contentdlg.cpp: LmddContentDlg (see contentdlg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "contentdlg.h"
#include "display.h"
#include "nmcommonwidget.h"
#include "translatecanceler_v2.h"
#include "captureword.h"
#include "dictquery.h"
#include "lmddparser.h"
#include "lmddengine.h"
#include "tts.h"

int bakfontsize;

int LmddContentDlg::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

int LmddContentDlg::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 20;
}

/* Empty and not called anywhere (so not in the vendor's dynamic symbols;
   the name is ours). */
void LmddContentDlg::unused()
{
}

/* A font size changed here goes to the entry window. */
void LmddContentDlg::closeEvent(QCloseEvent *e)
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    m_pCanceler->m_bReported = TRUE;
    if (CHSGetFontSize() != bakfontsize) {
        LmddDisplay *display = (LmddDisplay *)parentWidget();
        display->setFontSize(CHSGetFontSize());
        display->show();
    }
    QWidget::closeEvent(e);
}

/* The window's size again on every paint (vendor). */
void LmddContentDlg::paintEvent(QPaintEvent *e)
{
    setFixedSize(320, 240);
    QWidget::paintEvent(e);
}

/* Reads the visible text aloud, scrolling with it. */
void LmddContentDlg::procSoundTTS()
{
    m_pAutoScreen->procScrollScreen(m_pView, this);
}

void LmddContentDlg::procSelTextTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
    m_pView->clearSelection();
}

/* Menu, Escape, Left and Right close the window; F9/F10 page the text;
   F5 starts or stops reading aloud.
   Not identical (fdiff 22 lines): block order only; the vendor places
   F5's procSoundTTS() branch after the paging blocks. Equivalent under
   emu.py: 300 random seeds and 40 seeds each for Escape, Up, F5, F9, F10,
   Menu, WindowDeactivate and a non-key event, 0 mismatching. */
bool LmddContentDlg::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Menu || ke->key() == Key_Escape || ke->key() == Key_Left
            || ke->key() == Key_Right) {
            if (m_pAutoScreen)
                m_pAutoScreen->stopTimer();
            TTS_PlayStop();
            close(FALSE);
        } else if (ke->key() == Key_F9) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (ke->key() == Key_F10) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Next, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            return TRUE;
        } else if (ke->key() == Key_Enter) {
            return TRUE;
        } else if (ke->key() == Key_F5) {
            if (TTS_GetCurrentState() == 1) {
                if (m_pAutoScreen)
                    m_pAutoScreen->stopTimer();
                TTS_PlayStop();
            } else {
                procSoundTTS();
            }
            return TRUE;
        }
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (m_pAutoScreen)
            m_pAutoScreen->stopTimer();
        TTS_PlayStop();
    }
    return NMQWidget::event(e);
}

QString LmddContentDlg::GetButtonTip(WindowDecorationInterface::Button b)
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

/* The examples numbered (1), (2), ...; or the usage note. One example
   gets the following numbers after each <br> in it: the search starts
   from the text's beginning each time (and its case sensitivity is the
   last position, vendor), so an example with a <br> never ends the loop.
   The parser is never deleted (vendor).
   Not identical (fdiff 406 lines): register allocation (the vendor
   spills `this` to the frame, ours keeps it in s8, so every frame offset
   moves by 8) and the usage note's block placed later; the calls are the
   same, in the same order. Other loop forms gave longer diffs. emu.py
   gave no result within the time limit, so this one is checked by the
   call comparison only. */
void LmddContentDlg::initialize()
{
    QString dir = QPEApplication::qpeDir();
    QString path = dir + "/pics/np1000/dict/";
    LmddEntryParser *parser = new LmddEntryParser(path, 16);
    char buf[18000];
    memset(buf, 0, 18000);
    QString text;
    text = "";
    if (m_state == CONTENT_LIJ) {
        LmddGetLijAttr(m_pWord);
        int n = m_pWord->lijCount;
        if (m_part < 0) {
            for (int i = 0; i < n; i++) {
                LmddGetLijContentByIndex(m_pWord, i, buf, 18000);
                text += QString("(%1)").arg(i + 1) + parser->ParseDefinition(buf);
                if (i + 1 != n)
                    text += QString("<br>");
                memset(buf, 0, 18000);
            }
        } else {
            LmddGetLijContentByIndex(m_pWord, m_part, buf, 18000);
            text += QString("(%1)").arg(1) + parser->ParseDefinition(buf);
            int num = 1;
            int pos = 0;
            while ((pos = text.find(QRegExp(QString("<br>"), pos))) >= 0) {
                num++;
                pos += 4;
                text.insert(pos, QString("(%1)").arg(num));
            }
        }
    } else if (m_state == CONTENT_YONGF) {
        LmddGetYongfContent(m_pWord, buf, 18000);
        text += parser->ParseDefinition(buf);
    }
    m_pView->setText(text);
}

/* Not identical (fdiff 12 lines): register allocation only (s2 and s3
   swapped). Equivalent under emu.py: 300 seeds, 0 mismatching, coverage
   84 %. */
LmddContentDlg::LmddContentDlg(CONTENT_STATE state, int part, tagLmddWord *word, QWidget *parent,
                               const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_part(part), m_state(state), m_pWord(word)
{
    setFixedSize(320, 214);
    if (state == CONTENT_LIJ)
        setCaption(tr("Example"));
    else if (state == CONTENT_YONGF)
        setCaption(tr("Usage"));
    /* libqte's np1500 QWidget field (the Close button's tip) */
    qt_vendor_reserved = TRUE;
    SetCustomButtons(3);
    m_fontSize = CHSGetFontSize();
    initializeUI();
    initialize();
}

/* Speaks text without its tags and brackets. */
void LmddContentDlg::playTTS(QString text, bool)
{
    QString s = text.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    s = s.replace(QRegExp(QString("[()]"), TRUE, FALSE), QString(" "));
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

/* The parser is never deleted (vendor). */
void LmddContentDlg::procSelTextCapture()
{
    QString dir = QPEApplication::qpeDir();
    QString path = dir + "/pics/np1000/dict/";
    LmddEntryParser *parser = new LmddEntryParser(path, 16);
    m_selText = parser->StripHeadword(m_selText);
    CaptureWord cw(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pView->clearSelection();
}

void LmddContentDlg::procSelTextTTS()
{
    playTTS(m_selText, FALSE);
    m_pView->clearSelection();
}

void LmddContentDlg::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

/* A tap selection captures the word; other selections open the menu. */
void LmddContentDlg::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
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

/* The selection, preprocessed as a headword, in all dictionaries. */
void LmddContentDlg::procSelTextSouci()
{
    QString s;
    procLmddString(s, QTextCodec::codecForName("gbk")->fromUnicode(m_selText));
    DictQueryClient::Query(QTextCodec::codecForName("gbk")->toUnicode(s.latin1()), DICT_SOUCI);
}

LmddContentDlg::~LmddContentDlg()
{
    if (m_pAutoScreen) {
        delete m_pAutoScreen;
        m_pAutoScreen = 0;
    }
}

/* ExtraC's picture is a file, not from the embedded images (the window
   has two custom buttons, so it is never asked for). */
QImage LmddContentDlg::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
            path += QString("tts_clk.png");
            break;
        case WindowDecorationInterface::ExtraC:
            return QImage(QString("/pics/np1000/dict/hanjie.png"));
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
            path += QString("tts.png");
            break;
        case WindowDecorationInterface::ExtraC:
            return QImage(QString("/pics/np1000/dict/hanjie.png"));
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

/* 16 -> 24 -> 12 -> 16 points. */
void LmddContentDlg::procZoom()
{
    QFont font;
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    switch (m_fontSize) {
    case 16:
        m_fontSize = 24;
        break;
    case 24:
        m_fontSize = 12;
        break;
    case 12:
        m_fontSize = 16;
        break;
    }
    font.setPointSize(m_fontSize);
    CHSSetFontSize(m_fontSize);
    m_pView->setFont(font);
    initialize();
}

void LmddContentDlg::ButtonClicked(WindowDecorationInterface::Button b)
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
            procSoundTTS();
        }
        break;
    default:
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void LmddContentDlg::initializeUI()
{
    m_pCanceler = new TranslateCanceler(this);
    m_pView = new NMQTextView(this, "m_ShowView");
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setVScrollBarMode(QScrollView::Auto);
    m_pView->viewport()->installEventFilter(m_pCanceler);
    /* 321x215: one pixel wider and higher than the window (vendor; the
       inline QRect stores the corners (0,0) and (320,214)) */
    m_pView->setGeometry(QRect(0, 0, 321, 215));
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& , NMQTextView::TextSelectionMethod )));
    m_pMenu = new QPopupMenu(this, 0);
    m_pMenu->insertItem(tr("GETWORD"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(tr("TTSSOUND"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(tr("TRANSLATE"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pMenu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    m_pAutoScreen = new AutoScreen;
    m_fontSize = CHSGetFontSize();
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    bakfontsize = m_fontSize;
}

void LmddContentDlg::procTranslate()
{
    if (!m_pCanceler->m_bReported)
        DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}
