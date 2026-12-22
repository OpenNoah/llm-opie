/*
 * display.cpp: NKBDisplay, the entry window (see display.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qregexp.h>
#include <qpopupmenu.h>
#include <qbuttongroup.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "nkbglobal.h"
#include "display.h"
#include "displayexam.h"
#include "displaytext.h"
#include "button.h"
#include "nkbparser.h"
#include "translatecanceler_v3.h"
#include "captureword.h"
#include "dictquery.h"
#include "dictsetup.h"
#include "readafter.h"
#include "speakword.h"
#include "studyengine.h"
#include "tts.h"

/* The settings' SoundModel: 0 reads the headword when the entry is shown. */
int t_SoundModel;

/* The last entry (vendor: a constant, not Nkb_GetEntryCount()). */
#define NKB_LAST_INDEX  4048

/* The headword as isExtendExist() looked it up in 诺亚词霸（英）, and its
   entry there. */
static QString s_extWord("");
static unsigned int s_extIndex;

bool NKBDisplay::isExtendExist()
{
    char word[120];
    memset(word, 0, sizeof(word));
    GetSearchWord(word, m_entry.word);
    s_extWord = QString(word);
    if (CBInit("/mnt/UsrDisk/辞典/诺亚词霸/诺亚词霸（英）.bin") == 0)
        return FALSE;
    if (CBSearchWordIndexByEnter(word, &s_extIndex) != 1) {
        puts("=========KSSearchDict::g_CB_ptGlobalVar->inputWord.notfind()");
        return FALSE;
    }
    return TRUE;
}

/* Not identical to the vendor's machine code: 1180 instructions, the vendor
   1211 (29 of the 31 are nops), with other registers and a stack frame 8
   bytes larger: the vendor keeps "unused" in a register and reloads the
   address of QString::shared_null, here it is the other way round. "unused"
   is the vendor's: a QString constructed after the first one and never used
   (its name is ours). With it last in the declaration the difference is
   smaller, but it is then destroyed in another order. The control flow
   pairs one to one (81 conditional branches with the same conditions, calls
   and stores; here one more unconditional jump). emu.py: 500 seeds for each
   of 12 buttons and 4 states in each of four settings of shared_null, 0
   mismatching; the two blocks it does not reach on either side (a QString
   that is shared_null losing its last reference) were compared by reading. */
QImage NKBDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path("");
    QString zoom, unused, voice, tts, follow, repeat, prev, next;
    bool pressed = (state & 1) && (state & 2);
    if (pressed) {
        if (m_bZoomIn)
            zoom = "/pics/np1000/dict/zoomin_clk.png";
        else
            zoom = "/pics/np1000/dict/zoomout_clk.png";
        if (!g_bCanSpeak || !m_bHasSound) {
            voice = "/pics/np1000/dict/truevoice_gry.png";
            follow = "/pics/np1000/dict/follow_gry.png";
            repeat = "/pics/np1000/dict/repeat_gry.png";
        } else {
            voice = "/pics/np1000/dict/truevoice_clk.png";
            follow = "/pics/np1000/dict/follow_clk.png";
            repeat = "/pics/np1000/dict/repeat_clk.png";
        }
        if (!g_bCanTTSSpeak)
            tts = "/pics/np1000/dict/tts_gry.png";
        else
            tts = "/pics/np1000/dict/tts_clk.png";
        if (g_NKB_dwWordIndex == 0)
            prev = "/pics/np1000/dict/pgup_gry.png";
        else
            prev = "/pics/np1000/dict/pgup_clk.png";
        if (g_NKB_dwWordIndex >= NKB_LAST_INDEX)
            next = "/pics/np1000/dict/pgdn_gry.png";
        else
            next = "/pics/np1000/dict/pgdn_clk.png";
        path += loadBtnPic(b, next, prev, zoom, QString("/pics/np1000/dict/save_clk.png"), follow,
                           repeat, tts, voice);
    } else {
        if (m_bZoomIn)
            zoom = "/pics/np1000/dict/zoomin.png";
        else
            zoom = "/pics/np1000/dict/zoomout.png";
        if (!g_bCanSpeak || !m_bHasSound) {
            voice = "/pics/np1000/dict/truevoice_gry.png";
            follow = "/pics/np1000/dict/follow_gry.png";
            repeat = "/pics/np1000/dict/repeat_gry.png";
        } else {
            voice = "/pics/np1000/dict/truevoice.png";
            follow = "/pics/np1000/dict/follow.png";
            repeat = "/pics/np1000/dict/repeat.png";
        }
        if (!g_bCanTTSSpeak)
            tts = "/pics/np1000/dict/tts_gry.png";
        else
            tts = "/pics/np1000/dict/tts.png";
        if (g_NKB_dwWordIndex == 0)
            prev = "/pics/np1000/dict/pgup_gry.png";
        else
            prev = "/pics/np1000/dict/pgup.png";
        if (g_NKB_dwWordIndex >= NKB_LAST_INDEX)
            next = "/pics/np1000/dict/pgdn_gry.png";
        else
            next = "/pics/np1000/dict/pgdn.png";
        path += loadBtnPic(b, next, prev, zoom, QString("/pics/np1000/dict/save.png"), follow,
                           repeat, tts, voice);
    }
    if (path.isEmpty())
        return QImage(0);
    return QImage(Dict_qembed_findData(path.latin1()));
}

QString NKBDisplay::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("下一个");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("上一个");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("缩放");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = tr("保存到生词库");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = tr("跟读");
        break;
    case WindowDecorationInterface::ExtraF:
        tip = tr("复读");
        break;
    case WindowDecorationInterface::ExtraG:
        tip = tr("TTS");
        break;
    case WindowDecorationInterface::ExtraH:
        tip = tr("发音");
        break;
    default:
        tip = NMQWidget::GetButtonTip(b);
        break;
    }
    return tip;
}

void NKBDisplay::procSelTextSouci()
{
    DictQueryClient::Query(m_selText, DICT_SOUCI);
}

void NKBDisplay::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

void NKBDisplay::ButtonClicked(WindowDecorationInterface::Button b)
{
    SpeakwordStop();
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procNext();
        break;
    case WindowDecorationInterface::ExtraB:
        procPrior();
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
        procRead2();
        break;
    case WindowDecorationInterface::ExtraG:
        procTTS();
        break;
    case WindowDecorationInterface::ExtraH:
        procSound();
        break;
    default:
        NMQWidget::ButtonClicked(b);
        break;
    }
}

bool NKBDisplay::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        SpeakwordStop();
        m_key = ((QKeyEvent *)e)->key();
        procPressKey();
    } else if (e->type() == QEvent::WindowDeactivate) {
        TTS_PlayStop();
        SpeakwordStop();
    }
    if (e->type() == QEvent::WindowActivate)
        setFixedSize(320, 214);
    return NMQWidget::event(e);
}

/* Reads text (GBK) with the settings of the "tts" Config. */
void NKBDisplay::tts(const char *text)
{
    if (!g_bCanTTSSpeak)
        return;
    TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
    if (param == 0)
        return;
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
    TTS_PlayStop();
    TTS_PlaySound(param, text);
    free(param);
}

void NKBDisplay::procNext()
{
    TTS_PlayStop();
    if (g_NKB_dwWordIndex >= NKB_LAST_INDEX)
        return;
    m_bToggle = !m_bToggle;
    g_NKB_dwWordIndex++;
    getDisplayContext(g_NKB_dwWordIndex);
}

void NKBDisplay::displayContext()
{
    QFont font(g_nkbFontFamily, m_wFontSize, QFont::Normal, FALSE);
    m_pDetail->setFont(font);
    m_pHead->setFont(font);
    /* The head view is as high as the window; the explanation covers all but
       its first line (vendor). */
    if (m_wFontSize == 24) {
        m_pHead->setFixedHeight(310);
        m_pDetail->setGeometry(0, 36, 320, 157);
    } else {
        m_pHead->setFixedHeight(320);
        m_pDetail->setGeometry(0, 26, 320, 167);
    }
    QString phonetic(m_entry.phonetic);
    QString s("");
    if (m_entry.phonetic[0] != 0) {
        s += QString("<font color=#DE4200>");
        phonetic = ParserBase::ParseInlinePhonetic(phonetic, QChar(0x03), TRUE);
        (s += phonetic) += QString("</font><br>");
    }
    m_pHead->setText(((QString("<font color=#FF7319><b>")
                       += QTextCodec::codecForName("gbk")->toUnicode(m_entry.word))
                      += QString("</b></font>")) += QString("<br>"));
    m_pDetail->setText(s += QTextCodec::codecForName("gbk")->toUnicode(m_entry.expl));
    repaint();
    repaintTitleBar();
}

/* Shows the entry index. */
bool NKBDisplay::getDisplayContext(unsigned int index)
{
    memset(&m_entry, 0, sizeof(m_entry));
    int ret = Nkb_GetEntryByIndex(index, &m_entry);
    QString word = QTextCodec::codecForName("gbk")->toUnicode(m_entry.word);
    disposeString(word);
    TTS_PlayStop();
    m_bHasSound = SpeakwordExistsByMp3Name(m_entry.mp3) != 0;
    CDictSetup setup;
    t_SoundModel = setup.GetOptions()->i0;
    if (t_SoundModel == 0) {
        m_pSoundTimer->stop();
        m_pSoundTimer->start(500, TRUE);
    }
    displayContext();
    InitWidgetState();
    return ret != 0;
}

void NKBDisplay::procZoom()
{
    TTS_PlayStop();
    if (m_wFontSize == 12)
        m_wFontSize = 16;
    else if (m_wFontSize == 16)
        m_wFontSize = 24;
    else if (m_wFontSize == 24)
        m_wFontSize = 12;
    displayContext();
}

/* The attribute window has its own zoom button. */
void NKBDisplay::procDisplayTextClose()
{
    getFontSizeFromDictSetup();
    displayContext();
}

void NKBDisplay::procPrior()
{
    TTS_PlayStop();
    if (g_NKB_dwWordIndex == 0)
        return;
    g_NKB_dwWordIndex--;
    getDisplayContext(g_NKB_dwWordIndex);
}

void NKBDisplay::procFollow()
{
    TTS_PlayStop();
    if (g_bCanSpeak && m_bHasSound) {
        m_pReadAfter->setMode(MODE_2);
        m_pReadAfter->readWord(QTextCodec::codecForName("gbk")->toUnicode(m_entry.mp3));
    }
}

/* A headword or a selected word without its mark ('+' or '*' in front) and
   the dictionary's own marks. */
void NKBDisplay::disposeString(QString &s)
{
    QString text(s);
    if (text.isEmpty() || text.isNull())
        return;
    if (text[0] == '+' || text[0] == '*')
        text = text.right(text.length() - 1);
    NkbParser parser(QString(""), 16);
    s = parser.StripHeadword(text);
}

/* Reads the entry, or stops the reading. */
void NKBDisplay::procTTS()
{
    if (TTS_GetCurrentState() == 1) {
        TTS_PlayStop();
        return;
    }
    QString s = QTextCodec::codecForName("gbk")->toUnicode(m_entry.word);
    disposeString(s);
    s += QString("<br>");
    s += m_pDetail->visibleText();
    s.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    s = QTextCodec::codecForName("gbk")->fromUnicode(s);
    tts(s.latin1());
}

/* A tap selection captures the word; other selections open the menu. */
void NKBDisplay::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                    NMQTextView::TextSelectionMethod method)
{
    QString word(text);
    TTS_PlayStop();
    SpeakwordStop();
    if (method == 0) {
        disposeString(word);
        captureWord(word, rect, pos);
    } else {
        m_selText = text;
        m_selRect = rect;
        m_selPos = pos;
        m_pMenu->popup(pos, 0);
    }
}

int NKBDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

/* The bottom bar: 0 to 3 show an attribute's text, 4 the tests, 5 the study
   window. */
void NKBDisplay::procBottomBarClick(int id)
{
    /* Not initialized (vendor): an entry without the attribute would read and
       delete[] a stray pointer below. The buttons of missing attributes are
       disabled. */
    tagNkbAttr *list;
    if (id == 5) {
        SpeakwordStop();
        TTS_PlayStop();
        extendStardy();
        return;
    }
    SpeakwordStop();
    TTS_PlayStop();
    bool exam = FALSE;
    bool show = FALSE;
    int count = 0;
    switch ((unsigned int)id) {
    case 0:
        if (m_entry.attr[0].has)
            count = Nkb_GetAttrByAddrOffset(id, m_entry.attr[0].addr, &list);
        show = TRUE;
        break;
    case 1:
        if (m_entry.attr[1].has)
            count = Nkb_GetAttrByAddrOffset(id, m_entry.attr[1].addr, &list);
        show = TRUE;
        break;
    case 2:
        if (m_entry.attr[2].has)
            count = Nkb_GetAttrByAddrOffset(id, m_entry.attr[2].addr, &list);
        show = TRUE;
        break;
    case 3:
        if (m_entry.attr[3].has)
            count = Nkb_GetAttrByAddrOffset(id, m_entry.attr[3].addr, &list);
        show = TRUE;
        break;
    case 4:
        if (m_entry.attr[4].has) {
            count = Nkb_GetAttrByAddrOffset(id, m_entry.attr[4].addr, &list);
            exam = TRUE;
        }
        show = TRUE;
        break;
    }
    if (list == 0)
        return;
    if (show) {
        TTS_PlayStop();
        if (exam) {
            if (m_pExam) {
                delete m_pExam;
                m_pExam = 0;
            }
            m_pExam = new NKBDisplayExam(list, count, 0, "AttList");
            m_pExam->move(-1, -1);
            m_pExam->show();
        } else {
            QString s("");
            s += QTextCodec::codecForName("gbk")->toUnicode(list->text);
            if (m_pText) {
                delete m_pText;
                m_pText = 0;
            }
            int pos = s.find('\r');
            while (pos >= 0) {
                s.replace(pos, 1, QString("<br>        "));
                pos = s.find('\r');
            }
            m_pText = new NKBDisplayText(s, this, "AttText");
            connect(m_pText, SIGNAL(sgl_close()), this, SLOT(procDisplayTextClose()));
            m_pText->exec(FALSE);
        }
    }
    if (list)
        delete[] list;
}

/* Only for a window that opens the engines itself (NKBListener's). */
void NKBDisplay::initEngine()
{
    if (!m_bInitEngine)
        return;
    QString file = g_NKB_Opie_Data_Path + QString("NewKeBiao.bin");
    Nkb_DictInit(file.latin1());
    QString path = g_NKB_Opie_Path + QString("/data/");
    if (Speakword_Init("/mnt/UsrDisk/") == 0) {
        g_bCanSpeak = FALSE;
        printf("===zfalcon:Speakword_Init failed!path=%s\n", path.latin1());
    } else {
        g_bCanSpeak = TRUE;
    }
    QString resource = g_NKB_Opie_Path + QString("/data/tts/") + QString("Resource.dat");
    if (TTS_Init(resource.ascii()) != 0)
        g_bCanTTSSpeak = FALSE;
    else
        g_bCanTTSSpeak = TRUE;
}

void NKBDisplay::createWidget()
{
    m_pHead = new NMQTextView(this, 0);
    m_pHead->setTextFormat(Qt::RichText);
    m_pHead->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setFrameStyle(QFrame::NoFrame);
    m_pHead->setGeometry(0, 0, 320, 26);
    m_pHead->setFocusPolicy(QWidget::NoFocus);
    m_pHead->setFixedWidth(320);
    m_pDetail = new NMQTextView(this, 0);
    m_pDetail->setGeometry(0, 26, 320, 167);
    m_pDetail->setTextFormat(Qt::RichText);
    m_pDetail->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pDetail->setVScrollBarMode(QScrollView::Auto);
    m_pDetail->setFrameStyle(QFrame::NoFrame);
    connect(m_pDetail, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& , NMQTextView::TextSelectionMethod )));
    if (!connect(m_pHead, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
                 this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& , NMQTextView::TextSelectionMethod ))))
        qDebug("No Connect to TextSelected");

    m_pBar = new QWidget(this, 0, 0);
    m_pBar->setGeometry(0, 193, 320, 21);
    m_pBar->setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png")));
    m_pMemoryBtn = new NKBButton(QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_helpmemory.png")),
                                 QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_helpmemory_clk.png")),
                                 QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_helpmemory_gry.png")),
                                 m_pBar, tr("助记").latin1());
    m_pMemoryBtn->setGeometry(0, 0, 32, 20);
    m_pMemoryBtn->setFlat(TRUE);
    m_pMemoryBtn->setFocusPolicy(QWidget::NoFocus);
    m_pMemoryBtn->drawButtonBackground();
    m_pBlockBtn = new NKBButton(QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_wordblock.png")),
                                QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_wordblock_clk.png")),
                                QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_wordblock_gry.png")),
                                m_pBar, tr("词块").latin1());
    m_pBlockBtn->setGeometry(32, 0, 32, 20);
    m_pBlockBtn->setFlat(TRUE);
    m_pBlockBtn->setFocusPolicy(QWidget::NoFocus);
    m_pBlockBtn->drawButtonBackground();
    m_pAssocBtn = new NKBButton(QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_association.png")),
                                QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_association_clk.png")),
                                QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_association_gry.png")),
                                m_pBar, tr("联想").latin1());
    m_pAssocBtn->setGeometry(64, 0, 32, 20);
    m_pAssocBtn->setFlat(TRUE);
    m_pAssocBtn->setFocusPolicy(QWidget::NoFocus);
    m_pAssocBtn->drawButtonBackground();
    m_pDiscrBtn = new NKBButton(QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_discrimination.png")),
                                QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_discrimination_clk.png")),
                                QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_discrimination_gry.png")),
                                m_pBar, tr("辨析").latin1());
    m_pDiscrBtn->setGeometry(96, 0, 32, 20);
    m_pDiscrBtn->setFlat(TRUE);
    m_pDiscrBtn->setFocusPolicy(QWidget::NoFocus);
    m_pDiscrBtn->drawButtonBackground();
    m_pExamBtn = new NKBButton(QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_exam.png")),
                               QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_exam_clk.png")),
                               QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_exam_gry.png")),
                               m_pBar, tr("考题").latin1());
    m_pExamBtn->setGeometry(128, 0, 32, 20);
    m_pExamBtn->setFlat(TRUE);
    m_pExamBtn->setFocusPolicy(QWidget::NoFocus);
    m_pExamBtn->drawButtonBackground();
    m_pStudyBtn = new NKBButton(QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_study.png")),
                                QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_study_clk.png")),
                                QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_att_study_gry.png")),
                                m_pBar, tr("学习").latin1());
    m_pStudyBtn->setGeometry(160, 0, 32, 20);
    m_pStudyBtn->setFlat(TRUE);
    m_pStudyBtn->setFocusPolicy(QWidget::NoFocus);
    m_pStudyBtn->drawButtonBackground();

    m_pGroup = new QButtonGroup(m_pBar, 0);
    m_pGroup->setGeometry(m_pBar->x(), m_pBar->y(), m_pBar->width(), m_pBar->height());
    m_pGroup->insert(m_pMemoryBtn, -1);
    m_pGroup->insert(m_pBlockBtn, -1);
    m_pGroup->insert(m_pAssocBtn, -1);
    m_pGroup->insert(m_pDiscrBtn, -1);
    m_pGroup->insert(m_pExamBtn, -1);
    m_pGroup->insert(m_pStudyBtn, -1);
    if (!connect(m_pGroup, SIGNAL(clicked(int)), this, SLOT(procBottomBarClick(int))))
        qDebug("not connected procBottomBarClick");

    m_pSoundTimer = new QTimer(this, 0);
    connect(m_pSoundTimer, SIGNAL(timeout()), this, SLOT(procSound()));

    m_pMenu = new QPopupMenu(this, 0);
    m_pMenu->insertItem(tr("屏幕取词"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(tr("TTS发音"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(tr("双向翻译"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(tr("诺亚词霸"), this, SLOT(procSelTextSouci()));
    m_pMenu->insertItem(tr("句子搜学"), this, SLOT(procSelTextSouju()));
}

NKBDisplay::NKBDisplay(bool initEngine, QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, FALSE), m_bHasSound(FALSE)
{
    m_pStudy = 0;
    memset(&m_entry, 0, sizeof(m_entry));
    m_bZoomIn = TRUE;
    m_bToggle = TRUE;
    m_pDetail = 0;
    m_pBar = 0;
    m_pGroup = 0;
    m_pMemoryBtn = 0;
    m_pBlockBtn = 0;
    m_pAssocBtn = 0;
    m_pDiscrBtn = 0;
    m_pExamBtn = 0;
    m_pExam = 0;
    m_pText = 0;
    m_selText = "";
    m_pReadAfter = 0;
    m_pCanceler = 0;
    m_bInitEngine = initEngine;
    m_key = (unsigned int)-1;
    setCaption(tr("新课标"));
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
    this->initEngine();
    createWidget();
    createFollowReadWidget();
    getFontSizeFromDictSetup();
    initTrans();
    SetCustomButtons(8);
    getDisplayContext(g_NKB_dwWordIndex);
    setFixedSize(320, 214);
}

void NKBDisplay::procSelTextTTS()
{
    tts(QTextCodec::codecForName("gbk")->fromUnicode(m_selText).data());
}

void NKBDisplay::procPressKey()
{
    m_pSoundTimer->stop();
    switch (m_key) {
    case Key_Escape:
        close();
        break;
    case Key_Enter: {
        if (m_bInitEngine)
            close();
        QString word = QTextCodec::codecForName("gbk")->toUnicode(m_entry.word);
        disposeString(word);
        DictQueryClient::Query(word, DICT_SOUCI);
        break;
    }
    case Key_Left:
    case Key_Prior:
    case Key_F9:
        procPrior();
        break;
    case Key_Right:
    case Key_Next:
    case Key_F10:
        procNext();
        break;
    case Key_F5:
        procSound();
        break;
    case Key_Up:
    case Key_Down:
        TTS_PlayStop();
        break;
    default:
        break;
    }
}

void NKBDisplay::procTranslate()
{
    if (m_pCanceler->m_bReported)
        return;
    DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

NKBDisplay::~NKBDisplay()
{
    FinalEngine();
    if (m_pExam) {
        delete m_pExam;
        m_pExam = 0;
    }
    if (m_pText) {
        delete m_pText;
        m_pText = 0;
    }
    if (m_pMemoryBtn) {
        delete m_pMemoryBtn;
        m_pMemoryBtn = 0;
    }
    if (m_pBlockBtn) {
        delete m_pBlockBtn;
        m_pBlockBtn = 0;
    }
    if (m_pAssocBtn) {
        delete m_pAssocBtn;
        m_pAssocBtn = 0;
    }
    if (m_pDiscrBtn) {
        delete m_pDiscrBtn;
        m_pDiscrBtn = 0;
    }
    if (m_pStudyBtn) {
        delete m_pStudyBtn;
        m_pStudyBtn = 0;
    }
    if (m_pExamBtn) {
        delete m_pExamBtn;
        m_pExamBtn = 0;
    }
    if (m_pGroup) {
        delete m_pGroup;
        m_pGroup = 0;
    }
    if (m_pCanceler) {
        delete m_pCanceler;
        m_pCanceler = 0;
    }
}

/* 学习: the study window of 诺亚词霸（英） on the headword. */
void NKBDisplay::extendStardy()
{
    if (m_pStudy) {
        delete m_pStudy;
        m_pStudy = 0;
    }
    m_pStudy = new StudyWordList(s_extWord, s_extIndex, this, "searchWordList",
                                 WType_TopLevel | WStyle_Dialog, FALSE);
    m_pStudy->showMaximized();
}

/* The bottom bar's buttons: the attributes the entry has. */
void NKBDisplay::InitWidgetState()
{
    m_pMemoryBtn->setEnabled(m_entry.attr[0].has);
    m_pBlockBtn->setEnabled(m_entry.attr[1].has);
    m_pAssocBtn->setEnabled(m_entry.attr[2].has);
    m_pDiscrBtn->setEnabled(m_entry.attr[3].has);
    m_pExamBtn->setEnabled(m_entry.attr[4].has);
    initButtonPic();
}

void NKBDisplay::initButtonPic()
{
    m_bExtend = isExtendExist();
    m_pStudyBtn->setEnabled(m_bExtend);
}

/* The picture of a title button, as GetButtonImage() picks it. */
QString NKBDisplay::loadBtnPic(WindowDecorationInterface::Button b, QString next, QString prev,
                               QString zoom, QString save, QString follow, QString repeat,
                               QString tts, QString voice) const
{
    QString pic;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        pic = next;
        break;
    case WindowDecorationInterface::ExtraB:
        pic = prev;
        break;
    case WindowDecorationInterface::ExtraC:
        pic = zoom;
        break;
    case WindowDecorationInterface::ExtraD:
        pic = save;
        break;
    case WindowDecorationInterface::ExtraE:
        pic = follow;
        break;
    case WindowDecorationInterface::ExtraF:
        pic = repeat;
        break;
    case WindowDecorationInterface::ExtraG:
        pic = tts;
        break;
    case WindowDecorationInterface::ExtraH:
        pic = voice;
        break;
    default:
        break;
    }
    return pic;
}

void NKBDisplay::procSelTextTranslate()
{
    m_pCanceler->m_bReported = FALSE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void NKBDisplay::procSelTextCapture()
{
    captureWord(m_selText, m_selRect, m_selPos);
}

void NKBDisplay::captureWord(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord cw(word, rect, pos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
    m_pDetail->clearSelection();
    m_pHead->clearSelection();
}

void NKBDisplay::initTrans()
{
    if (m_pCanceler) {
        delete m_pCanceler;
        m_pCanceler = 0;
    }
    m_pCanceler = new TranslateCanceler(this);
    m_pDetail->viewport()->installEventFilter(m_pCanceler);
}

void NKBDisplay::getFontSizeFromDictSetup()
{
    CDictSetup *setup = new CDictSetup;
    E_DICTSETUP_FONTSIZE size = setup->GetFontSize();
    delete setup;
    switch (size) {
    case FONTSIZE_SMALL:
        m_wFontSize = 12;
        break;
    case FONTSIZE_MEDIUM:
        m_wFontSize = 16;
        break;
    case FONTSIZE_LARGE:
        m_wFontSize = 24;
        break;
    default:
        m_wFontSize = 16;
        break;
    }
}

void NKBDisplay::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    SpeakwordStop();
    setFontSizeToDictSetup();
    emit signal_close();
    QWidget::closeEvent(e);
}

void NKBDisplay::setFontSizeToDictSetup()
{
    E_DICTSETUP_FONTSIZE size;
    switch (m_wFontSize) {
    case 12:
        size = FONTSIZE_SMALL;
        break;
    case 24:
        size = FONTSIZE_LARGE;
        break;
    default:
        size = FONTSIZE_MEDIUM;
        break;
    }
    CDictSetup *setup = new CDictSetup;
    setup->SetFontSize(size);
    delete setup;
}

int NKBDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
    case WindowDecorationInterface::ExtraC:
    case WindowDecorationInterface::ExtraD:
    case WindowDecorationInterface::ExtraE:
    case WindowDecorationInterface::ExtraF:
    case WindowDecorationInterface::ExtraG:
    case WindowDecorationInterface::ExtraH:
        return 1;
    default:
        /* the result is dropped (vendor) */
        NMQWidget::GetButtonIntervalWidth(b);
        break;
    }
    return 0;
}

/* Repaints the title bar strip (its buttons). */
void NKBDisplay::repaintTitleBar()
{
    if (m_wFontSize == 24)
        m_bZoomIn = FALSE;
    else
        m_bZoomIn = TRUE;
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -21, width(), 21), FALSE));
}

void NKBDisplay::procSave()
{
    unsigned int index = g_NKB_dwWordIndex;
    TTS_PlayStop();
    if (DictQueryClient::AddWordToNewWord(WB_DICT_ENGLISH, index, DICT_NEWSTANDARD) != 0)
        qDebug("AddWordToNewWord fail!");
    else
        qDebug("AddWordToNewWord Ok!");
}

void NKBDisplay::createFollowReadWidget()
{
    if (m_pReadAfter) {
        delete m_pReadAfter;
        m_pReadAfter = 0;
    }
    m_pReadAfter = new ReadAfter(this, 0, TRUE, 0);
}

/* Reads the headword as often as the settings say. */
void NKBDisplay::procRead2()
{
    TTS_PlayStop();
    if (!g_bCanSpeak || !m_bHasSound)
        return;
    CDictSetup setup;
    CDictSetup::Options *opt = setup.GetOptions();
    int count;
    int repeat = opt->repeat;
    switch (opt->soundMode) {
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
    SpeakwordSetRepeat(repeat);
    SpeakwordRepeatByMp3Name(m_entry.mp3, count);
}

void NKBDisplay::procSound()
{
    TTS_PlayStop();
    if (g_bCanSpeak && m_bHasSound)
        SpeakwordByMp3Name(m_entry.mp3);
}

void NKBDisplay::FinalEngine()
{
    if (!m_bInitEngine)
        return;
    TTS_Uninit();
    Speakword_Final();
    Nkb_DictFinal();
}

/* The letters and spaces of src; two-byte characters are skipped. dst has
   to be cleared. */
void NKBDisplay::GetSearchWord(char *dst, char *src)
{
    while (*src != 0) {
        if ((*src >= 'A' && *src <= 'Z') || (*src >= 'a' && *src <= 'z') || *src == ' ') {
            *dst = *src;
            src++;
            dst++;
        } else if ((unsigned char)*src >= 0x80) {
            src += 2;
        } else {
            src++;
        }
    }
}
