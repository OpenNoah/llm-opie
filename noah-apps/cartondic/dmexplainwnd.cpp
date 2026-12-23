/*
 * dmexplainwnd.cpp: DMExplainWnd (see dmexplainwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include <qfont.h>
#include <qlayout.h>
#include <qpopupmenu.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qwsmanager_qws.h>
#include <qpe/config.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "dmexplainwnd.h"
#include "dmglobal.h"
#include "dmplaywnd.h"
#include "captureword.h"
#include "dictquery.h"
#include "dmparser.h"
#include "nmcommondefs.h"
#include "nmdengine.h"
#include "nmwndfooter.h"
#include "readafter.h"
#include "speakword.h"
#include "tts.h"

static const int s_fontSizes[3] = { 12, 16, 24 };

DMExplainWnd::DMExplainWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pPlay(0), m_bTranslate(FALSE), m_pAutoScreen(0),
      m_pParser(0)
{
    m_picDir = QString(GetPicDir());
    SetCustomButtons(8);
    m_pLayout = new QGridLayout(this, 2, 2);
    m_pView = new NMQTextView(this);
    m_pView->setGeometry(0, 0, 160, 196);
    m_pView->setVScrollBarMode(QScrollView::Auto);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setPageKeyEnabled(FALSE);
    m_pView->installEventFilter(this);
    m_pPlay = new DMPlayWnd(this);
    m_pPlay->setGeometry(160, 15, 160, 196);
    m_pFooter = new NMWndFooter(this);
    m_pFooter->setGeometry(0, 196, 320, 196);
    m_pFooter->setAlignment(Qt::AlignLeft);
    if (!connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
                 this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& , NMQTextView::TextSelectionMethod ))))
        printf("WARNING: connect tvText textSelected signal failed. \n");
    /* Vendor quirk: there is no such slot. */
    connect(m_pView, SIGNAL(imageClicked(unsigned int)), this, SLOT(handleImageClicked(unsigned int)));
    m_bDeactivated = FALSE;
    m_pTimer = new QTimer(this);
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(animate()));
    connect(&m_soundTimer, SIGNAL(timeout()), this, SLOT(CheckSoundState()));
    connect(&m_voiceTimer, SIGNAL(timeout()), this, SLOT(OnBtnTrueVoiceClick()));
    m_pMenu = new QPopupMenu(this);
    m_pMenu->insertItem(QObject::tr("Cature Word"), this, SLOT(procSelTextCapture()));
    m_pMenu->insertItem(QObject::tr("Translate"), this, SLOT(procSelTextTranslate()));
    m_pMenu->insertItem(QObject::tr("TTS"), this, SLOT(procSelTextTTS()));
    m_pMenu->insertItem(QObject::tr("Search Word"), this, SLOT(procSelTextSouWord()));
    m_pMenu->insertItem(QObject::tr("Search Sentences"), this, SLOT(procSelTextSouju()));
    m_pReadAfter = new ReadAfter(this, 0, TRUE);
    m_pAutoScreen = new AutoScreen;
    connect(m_pAutoScreen, SIGNAL(finishAutoScreen()), this, SLOT(procfinishAutoScreen()));
    QString dir = QPEApplication::qpeDir();
    dir += QString("/pics/np1000/dict/");
    m_pParser = new DMParser(dir, 16);
    m_soundModel = 0;
    m_opieDir = getenv("OPIEDIR");
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
    setFixedSize(320, 216);
    move(-1, -1);
    setCaption(QObject::tr("CartoonWord"));
}

DMExplainWnd::~DMExplainWnd()
{
    m_pTimer->stop();
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
    if (m_pPlay) {
        delete m_pPlay;
        m_pPlay = 0;
    }
    if (m_pTimer) {
        delete m_pTimer;
        m_pTimer = 0;
    }
    if (m_pParser) {
        delete m_pParser;
        m_pParser = 0;
    }
}

/* Shows the entry index and adds it to the history. */
void DMExplainWnd::init(unsigned short index)
{
    printf("=====aaaaaaaaa======DMExplainWnd::show==============\n");
    m_dwCurIndex = index;
    m_repeat = 0;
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
    m_bSpeak = TRUE;
    m_count = NMD_GetWordCount();
    if (HR_Init((m_opieDir + "/Settings/" + "HistoryRecord.bin").ascii()) == 0) {
        HRWord w;
        printf("===========start add===%d=======\n", m_dwCurIndex);
        w.dict = DICT_CARTON;
        w.index = m_dwCurIndex;
        HRAddAWord(&w);
        printf("============== end  add=======\n");
    }
    HR_UnInit();
    showWordDetail();
    if (m_soundModel == 0)
        OnBtnTrueVoiceClick();
    m_pTimer->stop();
    m_pTimer->start(10, TRUE);
}

/* Left/PageUp/F9 and Right/PageDown/F10: the previous and next entry, Enter
   searches the headword in all dictionaries, F5 speaks it, Esc closes; any
   key stops the speech. */
bool DMExplainWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        Global::hideInputMethod();
        if (m_bDeactivated) {
            m_pTimer->stop();
            m_pTimer->start(10, TRUE);
            m_bDeactivated = FALSE;
        }
        update();
        qApp->processEvents();
    } else if (e->type() == QEvent::WindowDeactivate) {
        m_pAutoScreen->stopTimer();
        m_pTimer->stop();
        m_bDeactivated = TRUE;
        m_pPlay->Stop();
        SpeakwordStop();
        stopTTS();
        m_soundTimer.stop();
    } else if (e->type() == QEvent::Accel) {
        SpeakwordStop();
        stopTTS();
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Enter:
            if (m_headword.isNull() || m_headword.isEmpty())
                break;
            if (DictQueryClient::Query(m_headword, DICT_SOUCI) != QUERY_OK)
                printf("=======span dictionary search  failed !====\n");
            break;
        case Key_F5:
            OnBtnTrueVoiceClick();
            break;
        case Key_Left:
        case Key_PageUp:
        case Key_F9:
            OnBtnPageUpClick();
            break;
        case Key_Right:
        case Key_PageDown:
        case Key_F10:
            OnBtnPageDownClick();
            break;
        default:
            break;
        }
    }
    return NMQWidget::event(e);
}

void DMExplainWnd::procSelTextTTS()
{
    QString text = QTextCodec::codecForName("gbk")->fromUnicode(m_selText);
    printf("==666==DMExplainWnd::procSelTextTTS=====%s===\n", text.ascii());
    m_pPlay->SetBGMusic(FALSE);
    SpeakwordStop();
    stopTTS();
    m_bTTS = TRUE;
    procSound(QTextCodec::codecForName("gbk")->fromUnicode(m_selText));
    m_pTimer->stop();
    m_pTimer->start(10, TRUE);
}

void DMExplainWnd::procSelTextSouju()
{
    DictQueryClient::Query(m_selText, DICT_SOUJU);
}

void DMExplainWnd::procSelTextSouWord()
{
    if (DictQueryClient::Query(m_selText, DICT_SOUCI) != QUERY_OK)
        printf("=======span dictionary search  failed !====\n");
}

void DMExplainWnd::procTranslate()
{
    if (m_bTranslate)
        DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}

/* A tap opens the capture-word popup, a drag the menu. */
void DMExplainWnd::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                      NMQTextView::TextSelectionMethod method)
{
    QString word(text);
    if (method == NMQTextView::SelectByTap) {
        CaptureWord dlg(word, rect, pos, this, "CaptureWord", TRUE, 0);
        dlg.exec(FALSE);
    } else {
        m_selText = text;
        m_selRect = rect;
        m_selPos = pos;
        m_pMenu->popup(pos);
    }
}

/* Unused (vendor). Vendor quirk: for an unknown word the second entry. */
void DMExplainWnd::query(const QString &word)
{
    unsigned int index = NMD_GetIndexByWordHead(word.ascii(), 1);
    if (index == (unsigned int)-1)
        index = 1;
    m_dwCurIndex = index;
    showWordDetail();
}

void DMExplainWnd::prevWord2()
{
    if (m_dwCurIndex > 1)
        m_dwCurIndex--;
    showWordDetail();
}

void DMExplainWnd::prevWord()
{
    if (m_dwCurIndex > 1)
        m_dwCurIndex--;
    showWordDetail();
}

void DMExplainWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        OnBtnPageDownClick();
        break;
    case WindowDecorationInterface::ExtraB:
        OnBtnPageUpClick();
        break;
    case WindowDecorationInterface::ExtraC:
        OnBtnZoominClick();
        break;
    case WindowDecorationInterface::ExtraD:
        OnBtnSaveClick();
        break;
    case WindowDecorationInterface::ExtraE:
        OnBtnFollowClick();
        break;
    case WindowDecorationInterface::ExtraF:
        OnBtnRepeatClick();
        break;
    case WindowDecorationInterface::ExtraG:
        OnBtnTTSClick();
        break;
    case WindowDecorationInterface::ExtraH:
        OnBtnTrueVoiceClick();
        break;
    default:
        break;
    }
}

void DMExplainWnd::OnBtnZoominClick()
{
    printf("===========DMExplainWnd::OnBtnZoominClick=============\n");
    SpeakwordStop();
    stopTTS();
    zoom();
    m_repeat = 0;
}

void DMExplainWnd::zoom()
{
    for (int i = 0; i < 3; i++) {
        if (m_fontSize == s_fontSizes[i]) {
            m_fontSize = s_fontSizes[(i + 1) % 3];
            m_pView->setGeometry(0, 0, 160, 196);
            break;
        }
    }
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    SetFontSize();
    showWordDetail();
    repaintTitleBar();
}

void DMExplainWnd::OnBtnPageDownClick()
{
    printf("===========DMExplainWnd::OnBtnPageDownClick()=============\n");
    SpeakwordStop();
    stopTTS();
    if (m_dwCurIndex >= m_count - 1)
        return;
    m_pPlay->Stop();
    m_dwCurIndex++;
    showWordDetail();
    if (m_soundModel == 0)
        m_voiceTimer.start(10, TRUE);
    repaintTitleBar();
    m_pTimer->stop();
    m_pTimer->start(10, TRUE);
}

void DMExplainWnd::OnBtnPageUpClick()
{
    printf("===========DMExplainWnd::OnBtnPageUpClick=============\n");
    SpeakwordStop();
    stopTTS();
    if (m_dwCurIndex == 0)
        return;
    m_pPlay->Stop();
    m_dwCurIndex--;
    showWordDetail();
    if (m_soundModel == 0)
        m_voiceTimer.start(10, TRUE);
    repaintTitleBar();
    m_pTimer->stop();
    m_pTimer->start(10, TRUE);
}

void DMExplainWnd::showWordDetail()
{
    printf("========CExplainWnd::showWordDetail=====m_dwCurIndex=%d==\n", m_dwCurIndex);
    m_pParser->m_fontSize = m_fontSize;
    m_pParser->m_parts |= 1;
    NMDData tLemmaUnit;
    memset(&tLemmaUnit, 0, sizeof(tLemmaUnit));
    if (NMD_GetDataByIndex(m_dwCurIndex, 0, &tLemmaUnit) != -1) {
        m_headword = m_pParser->ParseHeadword(QString(tLemmaUnit.word).latin1());
        /* A long word gets a line break after 12 bytes. */
        if (strlen(tLemmaUnit.word) * m_fontSize > 288) {
            QString word(tLemmaUnit.word);
            word.insert(12, "<br>");
            memset(tLemmaUnit.word, 0, sizeof(tLemmaUnit.word));
            strcpy(tLemmaUnit.word, word.ascii());
        }
        QString text = m_pParser->Parse(&tLemmaUnit);
        m_pView->setText(text);
        m_soundName = QString(tLemmaUnit.sound);
        printf("========CExplainWnd::showWordDetail===tLemmaUnit.acSoundName=%s==\n", tLemmaUnit.sound);
        checkSound();
    }
}

/* AutoScreen: the text of the screen. */
void DMExplainWnd::playTTS(QString text, bool)
{
    printf("====DMExplainWnd::playTTS======\n");
    if (text.length() == 0)
        return;
    QString str("");
    str += text;
    printf("======DMExplainWnd::playTTS==%s====\n", str.ascii());
    str = TrimSoundString(str);
    m_bTTS = TRUE;
    procSound(QTextCodec::codecForName("gbk")->fromUnicode(str));
}

/* text without the phonetics in [] and with "..." for tags. */
QString DMExplainWnd::TrimSoundString(QString text)
{
    QString str(text);
    QString left("");
    QString right("");
    int begin = str.find(QString("["));
    int end = str.find(QString("]"));
    if (begin != -1 && end != -1 && begin < end) {
        left = str.left(begin);
        right = str.right(str.length() - end - 1);
        str = left + right;
    }
    /* Vendor quirk: '.' makes an empty QCString of 46 bytes, not ".": this
       is true for an empty str only. */
    if ('.' == str.left(1))
        str = str.right(str.length() - 1);
    str.replace(QRegExp("<[^>]*>"), "...");
    return str;
}

/* Reads text (GBK) aloud with the settings of the tts configuration. */
void DMExplainWnd::procSound(const char *text)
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

QImage DMExplainWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    bool clicked = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_dwCurIndex < m_count - 1)
            path += QString(clicked ? "pgdn_clk.png" : "pgdn.png");
        else
            path += QString("pgdn_gry.png");
        break;
    case WindowDecorationInterface::ExtraB:
        if (m_dwCurIndex != 0)
            path += QString(clicked ? "pgup_clk.png" : "pgup.png");
        else
            path += QString("pgup_gry.png");
        break;
    case WindowDecorationInterface::ExtraC:
        if (m_fontSize != 24)
            path += QString(clicked ? "zoomin_clk.png" : "zoomin.png");
        else
            path += QString(clicked ? "zoomout_clk.png" : "zoomout.png");
        break;
    case WindowDecorationInterface::ExtraD:
        path += QString(clicked ? "save_clk.png" : "save.png");
        break;
    case WindowDecorationInterface::ExtraE:
        if (m_bHasSound)
            path += QString(clicked ? "follow_clk.png" : "follow.png");
        else
            path += QString("follow_gry.png");
        break;
    case WindowDecorationInterface::ExtraF:
        if (m_bHasSound)
            path += QString(clicked ? "repeat_clk.png" : "repeat.png");
        else
            path += QString("repeat_gry.png");
        break;
    case WindowDecorationInterface::ExtraG:
        path += QString(clicked ? "tts_clk.png" : "tts.png");
        break;
    case WindowDecorationInterface::ExtraH:
        if (m_bHasSound)
            path += QString(clicked ? "truevoice_clk.png" : "truevoice.png");
        else
            path += QString("truevoice_gry.png");
        break;
    default:
        break;
    }
    return QImage(Dict_qembed_findData(path.latin1()));
}

QString DMExplainWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        return QObject::tr("Click to show next word.");
    case WindowDecorationInterface::ExtraB:
        return QObject::tr("Click to show previous word.");
    case WindowDecorationInterface::ExtraC:
        return QObject::tr("Click to zoom in/out.");
    case WindowDecorationInterface::ExtraD:
        return QObject::tr("Click to add the headword to wordbook.");
    case WindowDecorationInterface::ExtraE:
        return QObject::tr("Click to play human voice repeatedly. You can follow the voice during the interval.");
    case WindowDecorationInterface::ExtraF:
        return QObject::tr("Click to play human voice repeatedly.");
    case WindowDecorationInterface::ExtraG:
        return QObject::tr("Click to play TTS voice of this screen.");
    case WindowDecorationInterface::ExtraH:
        return QObject::tr("Click to play human voice of the headword.");
    default:
        return QString();
    }
}

void DMExplainWnd::closeEvent(QCloseEvent *e)
{
    printf("===========DMExplainWnd::closeEvent============\n");
    m_pTimer->stop();
    m_pAutoScreen->stopTimer();
    SpeakwordStop();
    stopTTS();
    TTS_PlayStop();
    m_pPlay->Stop();
    m_bTranslate = FALSE;
    close();
    QWidget::closeEvent(e);
}

/* Keeps Left and Right from the text view. */
bool DMExplainWnd::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Left || ke->key() == Key_Right)
            return TRUE;
    }
    return QWidget::eventFilter(o, e);
}

void DMExplainWnd::keyPressEvent(QKeyEvent *)
{
    printf("==========DMExplainWnd::keyPressEvent============\n");
}

void DMExplainWnd::keyReleaseEvent(QKeyEvent *)
{
    printf("==========DMExplainWnd::keyReleaseEvent============\n");
}

void DMExplainWnd::SetFontSize()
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
    printf("==55555555=SetFontSize===%d==\n", size);
    setup->SetFontSize(size);
    delete setup;
}

/* Plays the word's cartoon, with the music if the settings have it on. */
void DMExplainWnd::animate()
{
    printf("=======DMExplainWnd::animate=======\n");
    m_pTimer->stop();
    m_soundTimer.stop();
    SpeakwordStop();
    if (m_options.flashSound == 0)
        m_pPlay->SetBGMusic(TRUE);
    else
        m_pPlay->SetBGMusic(FALSE);
    m_pPlay->Play(m_dwCurIndex);
}

void DMExplainWnd::procSelTextCapture()
{
    CaptureWord dlg(m_selText, m_selRect, m_selPos, this, "CaptureWord", TRUE, 0);
    dlg.exec(FALSE);
}

void DMExplainWnd::repaintTitleBar()
{
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void DMExplainWnd::ReadDictSetup()
{
    CDictSetup *setup = new CDictSetup;
    m_options = *setup->GetOptions();       /* never freed (vendor) */
    m_soundModel = m_options.i0;
    delete setup;
}

void DMExplainWnd::OnBtnSaveClick()
{
    printf("===========DMExplainWnd::OnBtnSaveClick=============\n");
    if (DictQueryClient::AddWordToNewWord(0, m_dwCurIndex, DICT_CARTON) != 0)
        printf("===DMExplainWnd::OnBtnSaveClick fail===\n");
}

void DMExplainWnd::OnBtnFollowClick()
{
    printf("===========DMExplainWnd::OnBtnFollowClick=============\n");
    if (!m_bHasSound)
        return;
    m_pPlay->SetBGMusic(FALSE);
    SpeakwordStop();
    stopTTS();
    if (m_pReadAfter) {
        m_pReadAfter->setMode(MODE_2);
        m_pReadAfter->readWord(m_soundName);
    }
    m_soundTimer.start(300);
}

void DMExplainWnd::PlayRepeatSound()
{
    if (!m_bSpeak)
        return;
    CDictSetup setup;
    CDictSetup::Options *options = setup.GetOptions();      /* never freed (vendor) */
    unsigned int count = options->soundMode;
    int mode = options->repeat;
    int repeat = -1;
    switch (count) {
    case 0:
        repeat = -1;
        break;
    case 1:
        repeat = 1;
        break;
    case 2:
        repeat = 2;
        break;
    case 3:
        repeat = 3;
        break;
    case 4:
        repeat = 4;
        break;
    case 5:
        repeat = 5;
        break;
    }
    SpeakwordSetRepeat(mode);
    SpeakwordRepeatByMp3Name(m_soundName.ascii(), repeat);
    m_repeat = repeat;
    m_soundTimer.start(300);
}

void DMExplainWnd::OnBtnTTSClick()
{
    printf("===========DMExplainWnd::OnBtnTTSClick============\n");
    if (TTS_GetCurrentState() == 1) {
        stopTTS();
        return;
    }
    m_pPlay->SetBGMusic(FALSE);
    SpeakwordStop();
    stopTTS();
    m_soundTimer.stop();
    m_pAutoScreen->procScrollScreen(m_pView, this);
}

void DMExplainWnd::OnBtnRepeatClick()
{
    printf("===========DMExplainWnd::OnBtnRepeatClick============\n");
    m_pPlay->SetBGMusic(FALSE);
    SpeakwordStop();
    stopTTS();
    QTimer::singleShot(500, this, SLOT(PlayRepeatSound()));
}

void DMExplainWnd::OnBtnTrueVoiceClick()
{
    printf("===========DMExplainWnd::OnBtnTrueVoiceClick============\n");
    m_pPlay->SetBGMusic(FALSE);
    SpeakwordStop();
    stopTTS();
    m_bSpeak = TRUE;
    QTimer::singleShot(10, this, SLOT(PlayTrueSound()));
}

/* When the pronunciation has ended: the cartoon again. */
void DMExplainWnd::CheckSoundState()
{
    printf("====DMExplainWnd::CheckSoundState=====%d===\n", SpeakwordIsPlaying());
    if (!SpeakwordIsPlaying()) {
        m_soundTimer.stop();
        SpeakwordStop();
        stopTTS();
        m_pPlay->Stop();
        m_pTimer->stop();
        m_pTimer->start(10, TRUE);
    }
}

void DMExplainWnd::stopTTS()
{
    m_pAutoScreen->stopTimer();
    if (m_bTTS) {
        TTS_PlayStop();
        m_bTTS = FALSE;
    }
}

void DMExplainWnd::procSelTextTranslate()
{
    m_bTranslate = TRUE;
    QTimer::singleShot(0, this, SLOT(procTranslate()));
}

void DMExplainWnd::procfinishAutoScreen()
{
    printf("===========DMExplainWnd::procfinishAutoScreen()==========\n");
    m_pPlay->Stop();
    m_pTimer->stop();
    m_pTimer->start(10, TRUE);
}

void DMExplainWnd::PlayTrueSound()
{
    if (m_bSpeak) {
        if (SpeakwordExistsByMp3Name(m_soundName.ascii()))
            SpeakwordByMp3Name(m_soundName.ascii());
    }
    m_soundTimer.start(300);
}

void DMExplainWnd::checkSound()
{
    if (m_bSpeak && SpeakwordExistsByMp3Name(m_soundName.ascii()))
        m_bHasSound = TRUE;
    else
        m_bHasSound = FALSE;
}

int DMExplainWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

int DMExplainWnd::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void DMExplainWnd::paintEvent(QPaintEvent *)
{
}
