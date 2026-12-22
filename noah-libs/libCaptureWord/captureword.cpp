/*
 * captureword.cpp: libCaptureWord (see captureword.h). Reconstructed from the
 * vendor library (NP1501, g++ 4.1.2).
 */
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <qapplication.h>
#include <qtextcodec.h>
#include <qregexp.h>
#include <qfont.h>
#include <qimage.h>
#include <qpe/qpeapplication.h>
#include "captureword.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "dictquery.h"
#include "cwengine.h"
#include "speakword.h"

/* The entry found, for the buttons and procAppQuit (76 bytes). Vendor quirk:
   allocated with plain new, so the fields showWordDetail does not set stay
   uninitialized (mp3 and index after a Chinese lookup that fails, mp3 always
   after a Chinese one: the speak button then passes heap contents to
   SpeakwordByMp3Name). */
struct CaptureWordInfo {
    bool english;                   /* +0x00 looked up in 新英汉 */
    unsigned int index;             /* +0x04 entry index */
    int dict;                       /* +0x08 E_NM_DICTNAME: DICT_NEC, DICT_IDIOM or DICT_MODERNCHI */
    bool hasVoice;                  /* +0x0c a pronunciation exists */
    char mp3[63];                   /* +0x0d its mp3 name */
};

/* A 新英汉 entry (NEC_GetEntryByIndex): the headword first, the mp3 name at
   +0xed1. */
#define NEC_ENTRY_SIZE  0xf0d
#define NEC_ENTRY_MP3   0xed1

static QString s_fontFamily("noah");
static bool s_speakInit;            /* Speakword_Init succeeded */

/* The title-bar button images, normal and pressed, for buttons 4..7. */
static const char s_buttonImages[4][2][50] = {
    { "jump.png", "jump_clk.png" },
    { "souju.png", "souju_clk.png" },
    { "save.png", "save_clk.png" },
    { "truevoice.png", "truevoice_clk.png" },
};

/* Not identical: the place of some blocks (two string releases after the idiom
   and 现代汉语 paths, the exits of the variant loop) and the registers that follow
   from it. The calls, their order and the conditions are the same. */
void CaptureWord::showWordDetail()
{
    QString qpeDir = QPEApplication::qpeDir();
    QString imageDir = qpeDir + "/pics/np1000/dict/";

    if (m_word.length() != 0 && m_word[0].unicode() < 0x80) {
        m_info->english = TRUE;
        m_info->dict = DICT_NEC;
        QString necFile = qpeDir + "/data/" + "NewNec.bin";
        QString spdFile = qpeDir + "/data/" + "NecSpd.bin";
        NECEntryParser parser(imageDir, 16);
        m_word = parser.StripHeadword(m_word);
        if (NEC_DictInit(necFile.ascii(), spdFile.ascii()) == 0) {
            char entry[NEC_ENTRY_SIZE];
            memset(entry, 0, sizeof(entry));
            char word[128] = "";
            char orig[128] = "";
            memset(word, 0, sizeof(word));
            strncpy(word, m_word.stripWhiteSpace().ascii(), 128);
            m_word.stripWhiteSpace().ascii();       /* Vendor quirk: result unused */
            char head[128] = "";
            unsigned int index = (unsigned int)-1;
            if (strlen(word) <= 128) {
                index = NEC_GetEntryIndexByHeadword(word, 0);
                if (index != (unsigned int)-1) {
                    /* A headword listing variants ("a,b"): each must equal
                       the first. */
                    unsigned int len = NEC_GetHeadwordByIndex(index, 128, head);
                    unsigned int start = 0;
                    for (unsigned int i = 0; i < len; i++) {
                        head[i] = tolower(head[i]);
                        if (head[i] == ',') {
                            if (strncmp(head + start, head + i + 1, i - start) != 0) {
                                index = (unsigned int)-1;
                                break;
                            }
                            start = i + 1;
                        }
                    }
                }
            }
            unsigned int found = index;
            if (index != (unsigned int)-1) {
                /* Up to 10 entries from there: the first whose
                   preprocessed headword equals the word. */
                for (int n = 0; n < 10; n++) {
                    if (!NEC_GetHeadwordByIndex(found, 128, head)) {
                        found = index;
                        break;
                    }
                    int opt = GetSortHeadWordOption();
                    SetSortHeadWordOption(4);
                    if (WordCmp(word, head) != 0) {
                        SetSortHeadWordOption(opt);
                        found = index;
                        break;
                    }
                    SetSortHeadWordOption(12);
                    PreprocHeadword(head);
                    SetSortHeadWordOption(opt);
                    if (strcmp(head, word) == 0)
                        break;
                    found++;
                }
            }
            /* No match: try the base form of an inflected word. */
            if (found == (unsigned int)-1 && BxckInit((qpeDir + "/data/" + "Morphology.bin").ascii())) {
                if (Bxck_GetOrigiwordByHeadword(word, orig)) {
                    found = NEC_GetEntryIndexByHeadword(orig, 1);
                } else if (strlen(word) >= 4) {
                    memset(orig, 0, sizeof(orig));
                    strcpy(orig, word);
                    if (EndsWith(word, "s")) {
                        orig[strlen(word) - 1] = 0;
                        found = NEC_GetEntryIndexByHeadword(orig, 0);
                        if (found == (unsigned int)-1 && EndsWith(word, "es")) {
                            orig[strlen(word) - 2] = 0;
                            found = NEC_GetEntryIndexByHeadword(orig, 0);
                        }
                    } else if (EndsWith(word, "er")) {
                        orig[strlen(word) - 1] = 0;
                        found = NEC_GetEntryIndexByHeadword(orig, 0);
                        if (found == (unsigned int)-1) {
                            orig[strlen(word) - 2] = 0;
                            found = NEC_GetEntryIndexByHeadword(orig, 0);
                        }
                    } else if (EndsWith(word, "est")) {
                        orig[strlen(word) - 2] = 0;
                        found = NEC_GetEntryIndexByHeadword(orig, 0);
                        if (found == (unsigned int)-1) {
                            orig[strlen(word) - 3] = 0;
                            found = NEC_GetEntryIndexByHeadword(orig, 0);
                        }
                    }
                }
            }
            if (found == (unsigned int)-1)
                found = NEC_GetEntryIndexByHeadword(word, 1);
            if (found == (unsigned int)-1)
                found = 1;
            if (NEC_GetEntryByIndex(found, entry)) {
                m_info->index = found;
                if (s_speakInit)
                    m_info->hasVoice = SpeakwordExistsByMp3Name(entry + NEC_ENTRY_MP3) != 0;
                strcpy(m_info->mp3, entry + NEC_ENTRY_MP3);
                QString html = parser.Parse(entry);
                char hw[255] = "";
                strcpy(hw, entry);
                int opt = GetSortHeadWordOption();
                SetSortHeadWordOption(12);
                PreprocHeadword(hw);
                SetSortHeadWordOption(opt);
                m_word = parser.ParseHeadword(hw);
                m_word = parser.StripHeadword(m_word);
                m_word.ascii();                     /* Vendor quirk: result unused */
                QFont font(s_fontFamily, 16);
                m_view->setFont(font);
                m_view->setText(QString("<font >%1</font>").arg(html));
            }
        }
    } else {
        char gbk[256] = "";
        QString word = m_word.stripWhiteSpace();
        strcpy(gbk, QTextCodec::codecForName("gbk")->fromUnicode(word));
        m_info->english = FALSE;
        m_info->hasVoice = FALSE;
        unsigned int index = 0;
        QString idiomFile = qpeDir + "/data/" + "idiom.bin";
        bool found = FALSE;
        if (IdiomInit(idiomFile.latin1()) == 1) {
            m_info->dict = DICT_IDIOM;
            if (IdiomSearchWordIndexByEnter(gbk, &index) == 1) {
                char content[0x620];
                memset(content, 0, sizeof(content));
                IdiomGetWordContentByIndex(index, content);
                m_info->index = index;
                IDIOMParser parser(imageDir, 16);
                QString html = parser.Parse(content);
                m_word = parser.StripHeadword(parser.ParseHeadword(content)
                                              .replace(QRegExp("([^)]*)"), ""));
                QFont font(s_fontFamily, 16);
                m_view->setFont(font);
                m_view->setText(QString("<font>%1</font>").arg(html));
                found = TRUE;
            }
        }
        if (!found) {
            m_info->dict = DICT_MODERNCHI;
            QString xhFile = qpeDir + "/data/" + "NewXHSJ.bin";
            if (XH_EngineInit(xhFile.latin1(), 1) == 0) {
                char content[0x3270];
                memset(content, 0, sizeof(content));
                int i = XH_GetIndexFromWord(gbk, 0);
                if (i != -1 && XH_GetExplFromIndex(i, 0, content)) {
                    m_info->index = i;
                    XHSYParser parser(imageDir, 16);
                    parser.m_rowFlag = 1;
                    QString html = parser.Parse(content);
                    m_word = parser.StripHeadword(parser.ParseHeadword(content)
                                                  .replace(QRegExp("([^)]*)"), ""));
                    QFont font(s_fontFamily, 16);
                    m_view->setFont(font);
                    m_view->setText(QString("<font>%1</font>").arg(html));
                }
            }
        }
    }
}

/* Vendor quirk: m_info is not freed. */
CaptureWord::~CaptureWord()
{
    if (m_view)
        delete m_view;
}

/* Vendor quirk: the idiom engine is never closed. */
void CaptureWord::procAppQuit()
{
    if (m_info->dict == DICT_MODERNCHI) {
        XH_EngineUninit(0, 1);
    } else {
        NEC_DictFinal();
        BxckFinal();
    }
    Speakword_Final();
}

int CaptureWord::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

int CaptureWord::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

void CaptureWord::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_F5)
        SpeakwordByMp3Name(m_info->mp3);
}

QString CaptureWord::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case 7:
        return tr("Click to play human voice of the headword.");
    case 6:
        return tr("Click to add the headword to wordbook.");
    case 4:
        return tr("Click to search the headword with UDSTECH.");
    case 5:
        return tr("\xbe\xe4\xd7\xd3\xcb\xd1\xd1\xa7");     /* 句子搜学 */
    }
    return QString();
}

void CaptureWord::addToWorkbook()
{
    DictQueryClient::AddWordToNewWord(!m_info->english, m_info->index,
                                      (E_NM_DICTNAME)m_info->dict);
}

QImage CaptureWord::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path("/pics/np1000/dict/");
    if (b == 7 && (!m_info->english || !m_info->hasVoice))
        path += QString("truevoice_gry.png");
    else
        path += QString((state & 1) && (state & 2) ? s_buttonImages[b - 4][1]
                                                    : s_buttonImages[b - 4][0]);
    return QImage(Dict_qembed_findData(path.latin1()));
}

void CaptureWord::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (b == 4) {
        if (DictQueryClient::Query(m_word, DICT_SOUCI) == QUERY_OK)
            accept();
    } else if (b == 5) {
        if (DictQueryClient::Query(m_word, DICT_SOUJU) == QUERY_OK)
            accept();
    } else if (b == 6) {
        addToWorkbook();
    } else if (b == 7) {
        SpeakwordByMp3Name(m_info->mp3);
    }
}

CaptureWord::CaptureWord(const QString &word, const QRect &rect, const QPoint &pos,
                         QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f), m_word(word), m_rect(rect), m_pos(pos), m_info(0)
{
    m_info = new CaptureWordInfo;
#ifndef __mips__
    m_info->index = 0;
    m_info->dict = 0;
    m_info->hasVoice = FALSE;
    m_info->mp3[0] = 0;
#endif
    m_info->english = TRUE;
    m_word.truncate(32);
    setCaption(tr("CaptureWord"));
    qApp->setDefaultCodec(QTextCodec::codecForName("gbk"));
    int y = pos.y() + 12;
    if (240 - y < 112) {
        y = pos.y() - 121;
        if (y < 0)
            y = 0;
    }
#ifdef NOAH_HOST_RESIZE
    move(noahWordPopupPos(parent, pos, 20, 280, 112));
#else
    move(20, y);
#endif
    setFixedSize(280, 85);
    SetCustomButtons(4);
    m_view = new NMQTextView(this, 0);
    m_view->setTextFormat(RichText);
    m_view->setGeometry(0, 0, width(), height());
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setFrameStyle(QFrame::NoFrame);
    m_view->viewport()->setEnabled(FALSE);
    clearWFlags(WStyle_Minimize);
    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(procAppQuit()));
    char dir[128] = "";
    strcpy(dir, getenv("OPIEDIR"));
    strcat(dir, "/data/");
    if (Speakword_Init(dir))
        s_speakInit = TRUE;
    showWordDetail();
}
