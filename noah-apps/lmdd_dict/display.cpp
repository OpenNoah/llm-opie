/*
 * display.cpp: LmddDisplay, the entry window (see display.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include "display.h"
#include "listdlg.h"
#include "contentdlg.h"
#include "picdlg.h"
#include "translatecanceler_v2.h"
#include "captureword.h"
#include "dictquery.h"
#include "dictsetup.h"
#include "lmddparser.h"
#include "speakword.h"
#include "madplayer.h"
#include "readafter.h"
#include "studyengine.h"
#include "tts.h"
#include "dictengine.h"
#include "lmddengine.h"

bool isListWnd;

/* Does the GBK text have a Chinese character (a lead byte from 0xa0 on,
   or a \x08 mark followed by one at +3)? Not called anywhere (so not in
   the vendor's dynamic symbols; the name is ours). */
int LmddHasChinese(const unsigned char *s)
{
    for (; *s; s++) {
        if (*s >= 0xa0)
            return 1;
        if (*s == 8 && s[3] >= 8)
            return 1;
    }
    return 0;
}

/* The entry's index in 诺亚词霸 (isExtendStudyExist), for the study list. */
static unsigned int s_cbIndex;

/* The setup's first option (initData): 0 speaks the headword on display. */
static int s_autoSound;

/* The headword view's line height per font size (12, 16, 24). */
static const int s_lineHeights[3] = { 16, 20, 28 };

inline void LmddDisplay::stopSound()
{
    if (m_pAutoScreen)
        m_pAutoScreen->stopTimer();
    TTS_PlayStop();
    SpeakwordStop();
    m_pSoundTimer->stop();
    closeTrueMp3();
}

int LmddDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

int LmddDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 20;
}

/* The definition from its m_dispPart-th line on (\r ends a line); counts
   the pictures (\xa7\xc3) it skips. */
char *LmddDisplay::displayPart(char *s)
{
    unsigned char *p = (unsigned char *)s;
    int n = m_dispPart;
    m_imageOffset = 0;
    if (n > 0) {
        int i = 0;
        do {
            if (*p == 0)
                break;
            if (*p == '\r') {
                i++;
                p++;
            } else if (*p == 0xa7) {
                p++;
                if (*p == 0xc3)
                    m_imageOffset++;
            } else {
                p++;
            }
        } while (i != n);
    }
    return (char *)p;
}

void LmddDisplay::setDispPart(int part)
{
    m_dispPart = part;
}

/* Empty (vendor). */
void LmddDisplay::procPinyinShow()
{
}

/* Sizes the headword view for the number of lines str takes at width
   pixels; the entry view gets the rest. */
QString LmddDisplay::markEllipsis(QString str, QFont font, int width)
{
    QString ret(str);
    QFontMetrics fm(font);
    int w = fm.width(ret);
    int lines;
    if (w % width == 0)
        lines = w / width;
    else
        lines = w / width + 1;
    int h = lines * s_lineHeights[m_fontSize / 8 - 1] + 10;
    m_pHead->setGeometry(0, 0, 320, h);
    m_pHead->setFixedSize(320, h);
    m_pDetail->setGeometry(0, h, 320, 194 - h);
    m_pDetail->setFixedSize(320, 194 - h);
    return ret;
}

/* Is the headword in 诺亚词霸 (its English dictionary on the user disk)?
   Keeps its index for the study list. */
int LmddDisplay::isExtendStudyExist()
{
    procLmddString(m_head, m_pBuf->headword);
    if (CBInit("/mnt/UsrDisk/辞典/诺亚词霸/诺亚词霸（英）.bin") == 0)
        return 0;
    if (CBSearchWordIndexByEnter(m_head.latin1(), &s_cbIndex) != 1) {
        puts("=========KSSearchDict::g_CB_ptGlobalVar->inputWord.notfind()");
        return 0;
    }
    return 1;
}

void LmddDisplay::procSelTextTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
    m_pHead->clearSelection();
    m_pDetail->clearSelection();
}

/* The views for the font size: the headword one line high. Not called
   with a font change here (initData only). */
void LmddDisplay::resizeView()
{
    QFont font;
    font.setPointSize(m_fontSize);
    QFontMetrics fm(font);
    short h = fm.height() + 8;
    m_pHead->setGeometry(0, 0, 320, h);
    m_pDetail->setGeometry(0, h, 320, (short)(194 - h));
}

void LmddDisplay::procSave()
{
    DictQueryClient::AddWordToNewWord(0, g_LMDD_GlobalVar->dwWordIndex, DICT_LMDD);
}

/* Reads the visible text aloud, scrolling with it; not while an MP3
   plays. */
void LmddDisplay::procTTS()
{
    if (IsMp3OnIdle() == 0)
        return;
    m_pAutoScreen->procScrollScreen(m_pDetail, this);
}

void LmddDisplay::closeTrueMp3()
{
    if (!m_bMp3)
        return;
    if (IsMp3OnIdle() == 0)
        StopMp3();
    DestroyMp3();
    m_pMp3Timer->stop();
}

/* The entry's picture in a dialog (which takes the buffer over; on a
   failed read it is never freed, vendor). */
void LmddDisplay::procIllustration()
{
    stopSound();
    int len = LmddGetIlluLen(m_pBuf);
    printf(">>>>>>>>>>>>picture size====%d\n", len);
    char *data = new char[len];
    if (data == 0)
        puts("procIllustration: malloc error");
    memset(data, 0, len);
    if (LmddGetIllustration(m_pBuf, data, len)) {
        LmddPicDlg *dlg = new LmddPicDlg(data, len, this, 0, TRUE, 0);
        dlg->exec(FALSE);
        delete dlg;
    }
}

/* The attribute lists: the previous list window goes first. */
void LmddDisplay::procShiy()
{
    stopSound();
    isListWnd = TRUE;
    QObject *o = child("AttList", "LmddListDlg");
    if (o)
        delete o;
    LmddListDlg *dlg = new LmddListDlg(LIST_SHIY, m_pBuf, this, "AttList",
                                       WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
    dlg->show();
}

void LmddDisplay::procCig()
{
    stopSound();
    isListWnd = TRUE;
    QObject *o = child("AttList", "LmddListDlg");
    if (o)
        delete o;
    LmddListDlg *dlg = new LmddListDlg(LIST_CIG, m_pBuf, this, "AttList",
                                       WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
    dlg->show();
}

void LmddDisplay::procPais()
{
    stopSound();
    isListWnd = TRUE;
    QObject *o = child("AttList", "LmddListDlg");
    if (o)
        delete o;
    LmddListDlg *dlg = new LmddListDlg(LIST_PAIS, m_pBuf, this, "AttList",
                                       WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
    dlg->show();
}

void LmddDisplay::procBij()
{
    stopSound();
    isListWnd = TRUE;
    QObject *o = child("AttList", "LmddListDlg");
    if (o)
        delete o;
    LmddListDlg *dlg = new LmddListDlg(LIST_BIJ, m_pBuf, this, "AttList",
                                       WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
    dlg->show();
}

void LmddDisplay::procFany()
{
    stopSound();
    isListWnd = TRUE;
    QObject *o = child("AttList", "LmddListDlg");
    if (o)
        delete o;
    LmddListDlg *dlg = new LmddListDlg(LIST_FANY, m_pBuf, this, "AttList",
                                       WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
    dlg->show();
}

void LmddDisplay::procPiany()
{
    stopSound();
    isListWnd = TRUE;
    QObject *o = child("AttList", "LmddListDlg");
    if (o)
        delete o;
    LmddListDlg *dlg = new LmddListDlg(LIST_PIANY, m_pBuf, this, "AttList",
                                       WType_TopLevel | WType_Modal | WStyle_Dialog, FALSE);
    dlg->show();
}

/* The content windows (never deleted, vendor). */
void LmddDisplay::procYongf()
{
    stopSound();
    LmddContentDlg *dlg = new LmddContentDlg(CONTENT_YONGF, -1, m_pBuf, this, "AttText",
                                             WType_TopLevel | WStyle_Dialog, FALSE);
    dlg->show();
}

void LmddDisplay::procLij()
{
    stopSound();
    LmddContentDlg *dlg = new LmddContentDlg(CONTENT_LIJ, -1, m_pBuf, this, "AttText",
                                             WType_TopLevel | WStyle_Dialog, FALSE);
    dlg->show();
}

/* A picture mark in the entry text: the examples from that picture. */
void LmddDisplay::handleImageClicked(unsigned int n)
{
    stopSound();
    LmddContentDlg *dlg = new LmddContentDlg(CONTENT_LIJ, n + m_imageOffset - 1, m_pBuf, this,
                                             "AttText", WType_TopLevel | WStyle_Dialog, FALSE);
    dlg->show();
}

void LmddDisplay::timeOut()
{
    if (IsMp3OnIdle()) {
        StopMp3();
        DestroyMp3();
        m_pMp3Timer->stop();
        m_bMp3 = FALSE;
    }
}

/* The pronunciation repeated as often as the setup says (mode 0: until
   stopped). */
void LmddDisplay::procRepeat()
{
    if (!g_LMDD_GlobalVar->bSpeakword)
        return;
    if (!IsMp3OnIdle())
        return;
    CDictSetup setup;
    int count;
    switch (setup.GetOptions()->soundMode) {
    case 0:
        count = -1;
        break;
    case 1:
        count = 1;
        break;
    case 2:
        count = 2;
        break;
    case 3:
        count = 3;
        break;
    case 4:
        count = 4;
        break;
    case 5:
        count = 5;
        break;
    default:
        count = -1;
        break;
    }
    SpeakwordRepeatByMp3Name(m_pBuf->mp3, count);
}

void LmddDisplay::procSound()
{
    if (!g_LMDD_GlobalVar->bSpeakword)
        return;
    SpeakwordByMp3Name(m_pBuf->mp3);
}

/* The pronunciation 1.2 s after an entry is shown (setup option 0). */
void LmddDisplay::autoSound()
{
    if (s_autoSound == 0) {
        m_pSoundTimer->stop();
        m_pSoundTimer->start(1200, TRUE);
    }
}

void LmddDisplay::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
}

LmddDisplay::LmddDisplay(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_head(0), m_pStudyList(0)
{
    setCaption(QObject::tr("LONGMANDD"));
    setFixedSize(320, 214);
    m_count = LmddGetEntryCount();
    m_pCanceler = new TranslateCanceler(this);

    m_pHead = new NMQTextView(this, "Head");
    m_pHead->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setFrameStyle(QFrame::NoFrame);
    m_pHead->setFocusPolicy(QWidget::NoFocus);
    m_pHead->setTextFormat(Qt::RichText);
    m_pHead->setPageKeyEnabled(FALSE);
    m_pHead->viewport()->installEventFilter(m_pCanceler);

    m_pDetail = new NMQTextView(this, "Detail");
    m_pDetail->setTextFormat(Qt::RichText);
    m_pDetail->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pDetail->setFrameStyle(QFrame::NoFrame);
    m_pDetail->setPageKeyEnabled(FALSE);
    m_pDetail->viewport()->installEventFilter(m_pCanceler);

    connect(m_pHead, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(m_pDetail, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    connect(m_pDetail, SIGNAL(imageClicked(unsigned int)), this, SLOT(handleImageClicked(unsigned int)));

    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setGeometry(0, 194, 320, 20);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pStudy = new NMIcon3Button(m_pFooter, BTN_EXTEND, 0, 0);
    m_pFooter->addButton(m_pStudy);
    connect(m_pStudy, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procStudy()));
    m_pIllustration = new NMIcon3Button(m_pFooter, BTN_PICTURE, 0, 0);
    m_pFooter->addButton(m_pIllustration);
    connect(m_pIllustration, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procIllustration()));
    m_pShiy = new NMIcon3Button(m_pFooter, BTN_EXPLANATION, 0, 0);
    m_pFooter->addButton(m_pShiy);
    connect(m_pShiy, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procShiy()));
    m_pExpOp = new NMIcon3Button(m_pFooter, BTN_BILINGUAL, 0, 0);
    m_pFooter->addButton(m_pExpOp);
    connect(m_pExpOp, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procExpOp()));
    m_pCig = new NMIcon3Button(m_pFooter, BTN_WORDROOT, 0, 0);
    m_pFooter->addButton(m_pCig);
    connect(m_pCig, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procCig()));
    m_pBij = new NMIcon3Button(m_pFooter, BTN_COMPARE, 0, 0);
    m_pFooter->addButton(m_pBij);
    connect(m_pBij, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procBij()));
    m_pFany = new NMIcon3Button(m_pFooter, BTN_ANTONYM, 0, 0);
    m_pFooter->addButton(m_pFany);
    connect(m_pFany, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procFany()));
    m_pPiany = new NMIcon3Button(m_pFooter, BTN_IDIOM, 0, 0);
    m_pFooter->addButton(m_pPiany);
    connect(m_pPiany, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procPiany()));
    m_pYongf = new NMIcon3Button(m_pFooter, BTN_USAGE, 0, 0);
    m_pFooter->addButton(m_pYongf);
    connect(m_pYongf, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procYongf()));
    m_pLij = new NMIcon3Button(m_pFooter, BTN_EXAMPLE, 0, 0);
    m_pFooter->addButton(m_pLij);
    connect(m_pLij, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procLij()));

    m_pMenu = new QPopupMenu(this, 0);
    m_pMenu->insertItem(tr("GETWORD"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(tr("TTSSOUND"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(tr("TRANSLATE"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(tr("UDStech"), this, SLOT(procSelTextSouci()));
    m_pMenu->insertItem(tr("Search Sentences"), this, SLOT(procSelTextSouju()));

    m_pSoundTimer = new QTimer(this);
    connect(m_pSoundTimer, SIGNAL(timeout()), this, SLOT(procSound()));
    m_pMp3Timer = new QTimer(this);
    connect(m_pMp3Timer, SIGNAL(timeout()), this, SLOT(timeOut()));

    CDictSetup setup;
    s_autoSound = setup.GetOptions()->i0;
    m_pBuf = (tagLmddWord *)malloc(0x93a4);
    memset(m_pBuf, 0, 0x93a4);
    m_unused1 = -1;
    m_dispPart = -1;
    m_bUnused2 = FALSE;
    m_imageOffset = 0;
    m_unused3 = 0;
    m_unused4 = 0;
    m_pReadAfter = new ReadAfter(this, 0, TRUE, 0);
    m_pReadAfter->setMode(MODE_2);
    m_pAutoScreen = new AutoScreen;
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFocusProxy(m_pDetail);
    SetCustomButtons(10);
    clearWFlags(WStyle_Minimize);
    m_bMp3 = FALSE;
    m_expOp = EXP_BOTH;
}

/* Speaks text without tags, from its first line break on; mode 1 says the
   headword first. The parser and three strings are unused (vendor). */
void LmddDisplay::soundTTS(QString text, unsigned char mode)
{
    ParseFactory::Produce(DICT_LMDD);
    QString unused1("");
    QString unused2("");
    QString unused3("");
    QString s("");
    if (mode == 1) {
        s = QString(m_pBuf->headword);
        s += QString(".");
    }
    QString t(text);
    int pos = t.find(QRegExp(QString("\n"), TRUE, FALSE), 0);
    if (pos != -1)
        t = t.right(text.length() - pos);
    s += t;
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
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

void LmddDisplay::playTTS(QString text, bool b)
{
    soundTTS(text, b);
}

void LmddDisplay::procSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

void LmddDisplay::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

void LmddDisplay::procSelTextTTS()
{
    soundTTS(m_selText, 0);
    m_pHead->clearSelection();
    m_pDetail->clearSelection();
}

void LmddDisplay::procSelTextCapture()
{
    ParserBase *parser = ParseFactory::Produce(DICT_LMDD);
    m_selText = parser->StripHeadword(m_selText);
    CaptureWord cw(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pHead->clearSelection();
    m_pDetail->clearSelection();
}

/* A tap selection captures the word; other selections open the menu. */
void LmddDisplay::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                     NMQTextView::TextSelectionMethod method)
{
    stopSound();
    m_selText = text;
    m_selRect = rect;
    m_selPos = pos;
    if (method == 0)
        procSelTextCapture();
    else
        m_pMenu->popup(pos, 0);
}

/* The extended study of the headword (诺亚词霸's study list). */
void LmddDisplay::procStudy()
{
    stopSound();
    if (m_pStudyList) {
        delete m_pStudyList;
        m_pStudyList = 0;
    }
    m_pStudyList = new StudyWordList(m_head, s_cbIndex, this, "searchWordList",
                                     WType_TopLevel | WStyle_Dialog, FALSE);
    m_pStudyList->showMaximized();
}

void LmddDisplay::procTranslate()
{
    if (!m_pCanceler->m_bReported)
        DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

/* Read-after: the user repeats the headword after the pronunciation. */
void LmddDisplay::procFollow()
{
    if (g_LMDD_GlobalVar->bSpeakword)
        m_pReadAfter->readWord(QTextCodec::codecForName("gbk")->toUnicode(m_pBuf->mp3));
}

/* Shows entry dwWordIndex: the headword, the entry from m_dispPart on and
   the footer buttons of the parts the entry has. */
void LmddDisplay::display()
{
    LmddEntryParser *parser = (LmddEntryParser *)ParseFactory::Produce(DICT_LMDD);
    char color[7] = "000000";
    QString text;
    if (m_pBuf == 0)
        return;
    parser->m_fontSize = m_fontSize;
    memset(m_pBuf, 0, 0x93a4);
    LmddGetWordContentByIndex(g_LMDD_GlobalVar->dwWordIndex, m_pBuf, 0x93a4);
    parser->m_parts = 1;
    if (m_expOp == EXP_BOTH)
        parser->m_explain = 0;
    else if (m_expOp == EXP_CHINESE)
        parser->m_explain = 1;
    else
        parser->m_explain = 2;
    QString headword = markEllipsis(parser->ParseHeadword(m_pBuf->headword), QFont(m_pHead->font()),
                                    m_pHead->width());
    sprintf(color, "%06x", 0xff7319);
    m_pHead->setText(QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString(color)).arg(headword));
    parser->m_parts = 0x14;
    text = parser->Parse(m_pBuf);
    text += parser->ParseDefinition(displayPart(m_pBuf->definition));
    m_pDetail->setText(text);

    if (m_pBuf->lij == -1)
        m_pLij->setEnabled(FALSE);
    else
        m_pLij->setEnabled(TRUE);
    if (m_pBuf->yongf == -1)
        m_pYongf->setEnabled(FALSE);
    else
        m_pYongf->setEnabled(TRUE);
    if (m_pBuf->piany == -1)
        m_pPiany->setEnabled(FALSE);
    else
        m_pPiany->setEnabled(TRUE);
    if (m_pBuf->fany == -1)
        m_pFany->setEnabled(FALSE);
    else
        m_pFany->setEnabled(TRUE);
    if (m_pBuf->bij == -1)
        m_pBij->setEnabled(FALSE);
    else
        m_pBij->setEnabled(TRUE);
    /* the word root button shows the derived words when there is no word
       root */
    if (m_pBuf->cig == -1) {
        if (m_pBuf->pais == -1) {
            m_pCig->setEnabled(FALSE);
        } else {
            QObject::disconnect(m_pCig, 0, 0, 0);
            m_pCig->changeButtonFlag(BTN_DERIVATIVE);
            connect(m_pCig, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procPais()));
            m_pCig->setEnabled(TRUE);
        }
    } else {
        QObject::disconnect(m_pCig, 0, 0, 0);
        m_pCig->changeButtonFlag(BTN_WORDROOT);
        connect(m_pCig, SIGNAL(clicked(E_ButtonFlag ,E_ButtonClickState)), this, SLOT(procCig()));
        m_pCig->setEnabled(TRUE);
    }
    if (m_pBuf->shiy == -1)
        m_pShiy->setEnabled(FALSE);
    else
        m_pShiy->setEnabled(TRUE);
    if (m_pBuf->illustration == -1)
        m_pIllustration->setEnabled(FALSE);
    else
        m_pIllustration->setEnabled(TRUE);
    if (isExtendStudyExist())
        m_pStudy->setEnabled(TRUE);
    else
        m_pStudy->setEnabled(FALSE);
    g_LMDD_GlobalVar->bSpeakword = SpeakwordExistsByMp3Name(m_pBuf->mp3);
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void LmddDisplay::initData()
{
    m_fontSize = CHSGetFontSize();
    QFont font;
    font.setPointSize(m_fontSize);
    CDictSetup setup;
    s_autoSound = setup.GetOptions()->i0;
    m_pHead->setFont(font);
    m_pDetail->setFont(font);
    resizeView();
    display();
    autoSound();
}

void LmddDisplay::setFontSize(unsigned short size)
{
    m_fontSize = size;
    QFont font;
    font.setPointSize(m_fontSize);
    m_pHead->setFont(font);
    m_pDetail->setFont(font);
    resizeView();
    display();
}

/* Bilingual -> Chinese -> English explanations. */
void LmddDisplay::procExpOp()
{
    if (m_expOp == EXP_BOTH) {
        m_expOp = EXP_CHINESE;
        m_pExpOp->changeButtonFlag(BTN_CHINESE);
    } else if (m_expOp == EXP_CHINESE) {
        m_expOp = EXP_ENGLISH;
        m_pExpOp->changeButtonFlag(BTN_ENGLISH);
    } else {
        m_expOp = EXP_BOTH;
        m_pExpOp->changeButtonFlag(BTN_BILINGUAL);
    }
    display();
}

/* 16 -> 24 -> 12 -> 16 points. */
void LmddDisplay::procZoom()
{
    QFont font;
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
    m_pHead->setFont(font);
    m_pDetail->setFont(font);
    CHSSetFontSize(m_fontSize);
    resizeView();
    display();
}

void LmddDisplay::procNext()
{
    m_dispPart = -1;
    if (g_LMDD_GlobalVar->dwWordIndex < m_count - 1) {
        g_LMDD_GlobalVar->dwWordIndex++;
        display();
        autoSound();
    }
}

void LmddDisplay::procPrev()
{
    m_dispPart = -1;
    if (g_LMDD_GlobalVar->dwWordIndex == 0)
        return;
    g_LMDD_GlobalVar->dwWordIndex--;
    display();
    autoSound();
}

/* The TTS button stops reading aloud or starts it; the other buttons stop
   it first (in another order). */
void LmddDisplay::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (b != WindowDecorationInterface::ExtraG) {
        if (m_pAutoScreen)
            m_pAutoScreen->stopTimer();
        m_pSoundTimer->stop();
        SpeakwordStop();
        TTS_PlayStop();
        closeTrueMp3();
    }
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procNext();
        break;
    case WindowDecorationInterface::ExtraB:
        procPrev();
        break;
    case WindowDecorationInterface::ExtraC:
        procZoom();
        break;
    case WindowDecorationInterface::ExtraD:
        procSave();
        break;
    case WindowDecorationInterface::ExtraE:
        procFollow();
        break;
    case WindowDecorationInterface::ExtraF:
        procRepeat();
        break;
    case WindowDecorationInterface::ExtraG:
        if (TTS_GetCurrentState() == 1) {
            if (m_pAutoScreen)
                m_pAutoScreen->stopTimer();
            m_pSoundTimer->stop();
            TTS_PlayStop();
            SpeakwordStop();
            closeTrueMp3();
        } else {
            procTTS();
        }
        break;
    case WindowDecorationInterface::ExtraH:
        procSound();
        break;
    default:
        break;
    }
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

/* From a list window: back to it. A part of the entry: the whole entry
   again. An entry reached from another one: back to that one.
   Not identical (fdiff 41 lines, most of them shifted branch offsets):
   the same QValueList register allocation as in the destructor. emu.py:
   300 seeds, 0 mismatching (8 at the step limit on both sides), coverage
   87 %. */
void LmddDisplay::closeEvent(QCloseEvent *e)
{
    stopSound();
    if (isListWnd) {
        g_isListWndFlag = FALSE;
        hide();
        QWidget *list = (QWidget *)child("AttList", "LmddListDlg");
        if (list)
            list->show();
        return;
    }
    g_isListWndFlag = TRUE;
    if (m_dispPart > 0) {
        m_dispPart = -1;
        m_imageOffset = 0;
        display();
        return;
    }
    if (m_history.isEmpty()) {
        emit pressCloseButton();
        m_pCanceler->m_bReported = TRUE;
        QWidget::closeEvent(e);
        return;
    }
    g_LMDD_GlobalVar->dwWordIndex = m_history.last();
    m_history.remove(m_history.last());
    display();
}

/* Keys stop reading aloud and repaint the title bar strip. Enter looks the
   headword up in all dictionaries. F31 starts reading aloud and then
   closes the window (no break, vendor). */
bool LmddDisplay::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        if (m_pAutoScreen)
            m_pAutoScreen->stopTimer();
        TTS_PlayStop();
        SpeakwordStop();
        closeTrueMp3();
        switch (((QKeyEvent *)e)->key()) {
        case Key_F31:
            procTTS();
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            m_queryWord = m_head;
            DictQueryClient::Query(m_queryWord, DICT_SOUCI);
            break;
        case Key_Left:
        case Key_F9:
            procPrev();
            ((QKeyEvent *)e)->accept();
            return TRUE;
        case Key_Right:
        case Key_F10:
            procNext();
            ((QKeyEvent *)e)->accept();
            return TRUE;
        case Key_Prior:
            procPrev();
            break;
        case Key_Next:
            procNext();
            break;
        case Key_F5:
            procSound();
            break;
        }
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (m_pAutoScreen)
            m_pAutoScreen->stopTimer();
        TTS_PlayStop();
        SpeakwordStop();
    }
    return NMQWidget::event(e);
}

QString LmddDisplay::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = QObject::tr("NEXTWORD");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = QObject::tr("PREVWORD");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = QObject::tr("ZOOMINOUT");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = QObject::tr("SAVEWORD");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = QObject::tr("FOLLOW");
        break;
    case WindowDecorationInterface::ExtraF:
        tip = QObject::tr("REPEAT");
        break;
    case WindowDecorationInterface::ExtraG:
        tip = QObject::tr("TTSSOUND");
        break;
    case WindowDecorationInterface::ExtraH:
        tip = QObject::tr("HEADWORDSOUND_");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

/* Not identical (fdiff 6 lines): one store of the result pointer to the
   frame (`sw a0,144(sp)`) is scheduled after the first branch in the
   vendor, before it in ours; the instructions are the same. emu.py: 300
   seeds, 296 equal; the other 4 differ in a word reached through random
   memory that the moved store aliases (read as an emulator artefact, not
   proven). */
QImage LmddDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_LMDD_GlobalVar->dwWordIndex == m_count - 1)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_LMDD_GlobalVar->dwWordIndex == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup_clk.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize == 24)
                path += QString("zoomout_clk.png");
            else
                path += QString("zoomin_clk.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("save_clk.png");
            break;
        case WindowDecorationInterface::ExtraE:
            if (g_LMDD_GlobalVar->bSpeakword)
                path += QString("follow_clk.png");
            else
                path += QString("follow_gry.png");
            break;
        case WindowDecorationInterface::ExtraF:
            if (g_LMDD_GlobalVar->bSpeakword)
                path += QString("repeat_clk.png");
            else
                path += QString("repeat_gry.png");
            break;
        case WindowDecorationInterface::ExtraG:
            path += QString("tts_clk.png");
            break;
        case WindowDecorationInterface::ExtraH:
            if (g_LMDD_GlobalVar->bSpeakword)
                path += QString("truevoice_clk.png");
            else
                path += QString("truevoice_gry.png");
            break;
        default:
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_LMDD_GlobalVar->dwWordIndex == m_count - 1)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_LMDD_GlobalVar->dwWordIndex == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize == 24)
                path += QString("zoomout.png");
            else
                path += QString("zoomin.png");
            break;
        case WindowDecorationInterface::ExtraD:
            path += QString("save.png");
            break;
        case WindowDecorationInterface::ExtraE:
            if (g_LMDD_GlobalVar->bSpeakword)
                path += QString("follow.png");
            else
                path += QString("follow_gry.png");
            break;
        case WindowDecorationInterface::ExtraF:
            if (g_LMDD_GlobalVar->bSpeakword)
                path += QString("repeat.png");
            else
                path += QString("repeat_gry.png");
            break;
        case WindowDecorationInterface::ExtraG:
            path += QString("tts.png");
            break;
        case WindowDecorationInterface::ExtraH:
            if (g_LMDD_GlobalVar->bSpeakword)
                path += QString("truevoice.png");
            else
                path += QString("truevoice_gry.png");
            break;
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

/* Not identical (fdiff 14 lines in each of the two destructors): register
   allocation in the inlined QValueList node loop (the vendor keeps the
   node in s0, ours in v1, reloaded after each delete); same instructions
   otherwise. QValueList<int> or other element types did not change it.
   emu.py: 20 seeds, 1 mismatching (the random node chain runs into the ELF
   image, whose bytes differ between the builds), 2 at the step limit on
   both sides (a cyclic random chain), coverage 82 %. */
LmddDisplay::~LmddDisplay()
{
    if (m_pBuf) {
        free(m_pBuf);
        m_pBuf = 0;
    }
    if (m_pAutoScreen) {
        delete m_pAutoScreen;
        m_pAutoScreen = 0;
    }
    if (m_pReadAfter) {
        delete m_pReadAfter;
        m_pReadAfter = 0;
    }
}
