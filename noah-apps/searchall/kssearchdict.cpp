/*
 * kssearchdict.cpp: see kssearchdict.h. Reconstructed from the vendor binary.
 */
#include <ftw.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include <qdir.h>
#include <qheader.h>
#include <qlistbox.h>
#include <qlistview.h>
#include <qpainter.h>
#include <qregexp.h>
#include <qtextcodec.h>
#define DICTDATAPARSER_COLORPINYIN
#include "dictdataparser.h"
#include "kssearchdict.h"
#include "cbdisplay.h"
#include "cbdisplayexam.h"
#include "cwengine.h"
#include "mulparser.h"
#include "nmmessagedialog.h"
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_ROOTFS
#include <qfile.h>
#endif
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

#define CB_ENGLISH_FILE "/mnt/UsrDisk/辞典/诺亚词霸/诺亚词霸（英）.bin"
#define CB_CHINESE_FILE "/mnt/UsrDisk/辞典/诺亚词霸/诺亚词霸（汉）.bin"
#define LAN_DIR         "/mnt/UsrDisk/辞典/其他辞典/多国语/"
#define LAN_CARD_DIR    "/mnt/mmc/辞典/其他辞典/多国语/"
#define PICTURE_DIR     "/pics/np1000/dict/"

#define FIRST_ID        100     /* column 0: the list sorts it as text */
#define MAX_LAN_WORDS   10      /* matches of one *.lan file */

/* The languages of the multi-language dictionary (Mul_GetDictID): a *.lan
   file's byte 0x40. */
enum {
    MUL_CHI_JAP = 74, MUL_JAP_CHI = 75, MUL_CHI_KOR = 76, MUL_KOR_CHI = 77,
    MUL_CHI_RUS = 78, MUL_RUS_CHI = 79, MUL_CHI_FRE = 80, MUL_FRE_CHI = 81,
    MUL_CHI_GER = 82, MUL_GER_CHI = 83
};

/* A Korean word for Mul_GetIndexByWordHead and Mul_WordCmp (0xcc bytes). */
struct MulWord {
    unsigned short text[100];
    unsigned int length;
};

CBEntry *g_CB_ptWord;                   /* the 诺亚词霸 entry */
CBAttrNames *g_CB_pttAttr;              /* the attributes' names */
static QMap<long, QString> s_lanFiles;  /* language: the file */
static unsigned int s_cbIndex;          /* the word in 诺亚词霸 */

int fn(const char *path, const struct stat *, int flag);


KSSearchDict::KSSearchDict(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f), m_extend(FALSE), m_attrRow(0)
{
    setCaption(tr("诺亚词霸"));
    setFixedSize(320, 214);
    clearWFlags(WStyle_Minimize);
    m_extend = isExtendExist();
    /* Written as a byte: the vendor may have declared it so in this file. */
    *(unsigned char *)&gs_bHideflag = FALSE;
    m_list = 0;
    m_attrList = 0;
    m_displayWnd = 0;
    m_examWnd = 0;
    m_view = new NMQTextView(this);
    m_view->setGeometry(2, 112, 316, 100);
    m_view->setTextFormat(RichText);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setVScrollBarMode(QScrollView::AlwaysOff);
    m_view->setFrameStyle(QFrame::NoFrame);
    m_view->viewport()->setDisabled(TRUE);
    qt_vendor_reserved = TRUE;
#ifdef NOAH_HOST_RESIZE
    /* the list above keeps its share of the height */
    m_page = new NoahPage(this);
    m_page->add(m_view, 2, NoahPage::Mid + 5, NoahPage::End - 2, NoahPage::End - 2);
#endif
}

/* Vendor quirk: the records in m_paths are not freed. */
KSSearchDict::~KSSearchDict()
{
    m_paths.clear();
    if (g_CB_ptWord) {
        free(g_CB_ptWord);
        g_CB_ptWord = 0;
    }
    if (g_CB_pttAttr) {
        free(g_CB_pttAttr);
        g_CB_pttAttr = 0;
    }
    CBUnInit();
}

/* Searches the dictionaries that are switched on; without a match a message
   and close. */
/* Residual (2 instructions): the operands of the two compares of i and total
   are exchanged. */
void KSSearchDict::init()
{
    qApp->processEvents();
    tagMetaHeadword *list = (tagMetaHeadword *)malloc(sizeof(tagMetaHeadword) * KS_MAX_WORDS);
    if (list == 0)
        return;
    memset(list, 0, sizeof(tagMetaHeadword) * KS_MAX_WORDS);
    if (g_KS_ptGlobalVar->language == KS_ENGLISH || g_KS_ptGlobalVar->language == KS_CHINESE)
        g_KS_ptGlobalVar->count = Meta_SearchWord(g_KS_ptGlobalVar->language,
                                                  g_KS_ptGlobalVar->word.latin1(), KS_MAX_WORDS, list);
    unsigned short total = g_KS_ptGlobalVar->count;
    unsigned short n = 0;
    if (g_KS_ptGlobalVar->mode == KS_MODE_SELECTED) {
        for (unsigned short i = 0; i < total; i++) {
            if (!KSFindSelected(i, list)) {
                g_KS_ptGlobalVar->count--;
                continue;
            }
            memcpy(&g_KS_ptGlobalVar->words[n], &list[i], sizeof(tagMetaHeadword));
            n++;
        }
    } else {
        for (unsigned short i = 0; i < total; i++)
            memcpy(&g_KS_ptGlobalVar->words[i], &list[i], sizeof(tagMetaHeadword));
    }
    free(list);
    qApp->processEvents();
    if (g_KS_ptGlobalVar->mode != KS_MODE_DEFAULT && KSFindSelected(DICT_MULTINATIONAL))
        SearchInOtherDict();
    if (g_KS_ptGlobalVar->count == 0 && m_paths.count() == 0) {
        NMMessageDialog::information(this, QObject::tr("No this word!"), 800, 192, 56);
        close();
        return;
    }
    if (g_KS_ptGlobalVar->count == 0 && !KSFindSelected(DICT_MULTINATIONAL)) {
        NMMessageDialog::information(this, QObject::tr("No this word!"), 800, 192, 56);
        close();
        return;
    }
    if (m_extend) {
        m_mode = KS_SHOW_BOTH;
        ProcAddWidget(KS_SHOW_BOTH);
    } else {
        m_mode = KS_SHOW_LIST;
        ProcAddWidget(KS_SHOW_LIST);
    }
    addDict();
    showMaximized();
}

/* Finds the *.lan files, then searches those from the word's language. */
/* Residual: two registers (the iterator, the detached map) are exchanged
   throughout; nothing else differs. */
void KSSearchDict::SearchInOtherDict()
{
    puts("===KSSearchDict::SearchInOtherDict======");
    if (!KSFindSelected(DICT_MULTINATIONAL))
        return;
    memset(m_dir, 0, sizeof(m_dir));
    strcpy(m_dir, LAN_DIR);
    QDir dir(QString::fromLocal8Bit(m_dir));
    if (dir.isReadable())
        ftw(NOAH_PATH_C(m_dir), fn, 20);
    memset(m_dir, 0, sizeof(m_dir));
    strcpy(m_dir, LAN_CARD_DIR);
    QDir cardDir(QString::fromLocal8Bit(m_dir));
    if (cardDir.isReadable())
        ftw(NOAH_PATH_C(m_dir), fn, 20);
    printf("%s,%d,\n", __PRETTY_FUNCTION__, 431);
    QMap<long, QString>::Iterator it;
    for (it = s_lanFiles.begin(); it != s_lanFiles.end(); ++it) {
        switch (g_KS_ptGlobalVar->language) {
        case KS_ENGLISH:
            if (it.key() == MUL_FRE_CHI || it.key() == MUL_GER_CHI)
                SavePathToDictList((char *)it.data().latin1());
            break;
        case KS_CHINESE:
            switch (it.key()) {
            case MUL_CHI_JAP:
            case MUL_CHI_KOR:
            case MUL_CHI_RUS:
            case MUL_CHI_FRE:
            case MUL_CHI_GER:
                SavePathToDictList((char *)it.data().latin1());
                break;
            }
            break;
        case KS_JAPANESE:
            switch (it.key()) {
            case MUL_JAP_CHI:
                SavePathToDictList((char *)it.data().latin1());
                break;
            }
            break;
        case KS_KOREAN:
            switch (it.key()) {
            case MUL_KOR_CHI:
                SavePathToDictList((char *)it.data().latin1());
                break;
            }
            break;
        case KS_RUSSIAN:
            switch (it.key()) {
            case MUL_RUS_CHI:
                SavePathToDictList((char *)it.data().latin1());
                break;
            }
            break;
        }
    }
    printf("%s,%d,\n", __PRETTY_FUNCTION__, 520);
}
/* For ftw: notes the *.lan files. A second file of a language replaces the
   first. */
int fn(const char *path, const struct stat *, int flag)
{
    qApp->processEvents();
    if (flag != FTW_F)
        return 0;
    int version = 0;
    int language = 0;
    char magic[16] = { 0 };
    char end[16] = { 0 };
    char suffix[16] = ".lan";
    int length = strlen(suffix);
    /* Vendor bug: a shorter path is read before its start. */
    memcpy(end, &path[strlen(path) - length], length);
    if (StrCmpIgnoreCase(end, suffix) != 0)
        return 0;
    FILE *f = fopen(path, "rb");
    if (f == 0) {
#ifndef NOAH_HOST_PORT
        fclose(f);                      /* Vendor bug: crashes */
#endif
        return 0;
    }
    fseek(f, 0, SEEK_SET);
    fread(magic, 4, 1, f);
    if (strcmp(magic, "dict") != 0) {
        fclose(f);
        return 0;
    }
    fread(&version, 4, 1, f);
#ifdef NOAH_HOST_PORT       /* closing it twice ends a host program */
    if (version != 0) {
        fclose(f);
        return 0;
    }
#else
    if (version != 0)
        fclose(f);                      /* Vendor bug: and goes on */
#endif
    fseek(f, 0x40, SEEK_SET);
    fread(&language, 1, 1, f);
    if (language < MUL_CHI_JAP || language > MUL_GER_CHI) {
        fclose(f);
        return 0;
    }
    fclose(f);
#ifdef NOAH_HOST_ROOTFS     /* back to the device path, for the engine */
    s_lanFiles[language] = (const char *)QFile::decodeName(path).local8Bit();
#else
    s_lanFiles[language] = path;
#endif
    return 0;
}

void KSSearchDict::SavePathToDictList(char *path)
{
    char name[256];
    char dir[256];
    char suffix[256];
    memset(name, 0, sizeof(name));
    memset(dir, 0, sizeof(dir));
    memset(suffix, 0, sizeof(suffix));
    qApp->processEvents();
    if (path == 0)
        return;
    int i = strlen(path);
    while (i--) {
        if (path[i - 1] == '/')
            break;
        if (path[i - 1] == '.') {
            memset(suffix, 0, sizeof(suffix));
            strcpy(suffix, path + i);
        }
    }
    memset(dir, 0, sizeof(dir));
    memcpy(dir, path, i);
    memset(name, 0, sizeof(name));
    strcpy(name, path + i);
    printf("====acPathName======%s=======\n", path);
    if (strcmp(suffix, "lan") != 0)
        return;
    int failed = Mul_EngineInit(path);
    MulLangParser parser(g_KS_ptGlobalVar->dir + PICTURE_DIR, 16);
    if (failed)
        return;
    QString word = g_KS_ptGlobalVar->word;
    QString text = g_KS_ptGlobalVar->text;
    MulWord key;
    int index;
    if (Mul_GetDictID() == MUL_KOR_CHI) {
        memset(&key, 0, sizeof(key));
        key.length = text.length();
        for (int j = 0; j < text.length(); j++)
            key.text[j] = text.at(j).unicode();
        index = Mul_GetIndexByWordHead((char *)&key, 1);
    } else {
        index = Mul_GetIndexByWordHead(word.ascii(), 1);
    }
    MulEntry entry;
    memset(&entry, 0, sizeof(entry));
    if (Mul_GetDataByIndex(index, 1, &entry) == -1) {
        Mul_EngineUninit();
        return;
    }
    for (int n = 0; n < 10; n++) {
        if (index == -1)
            break;
        tagKSDictPathList *item = new tagKSDictPathList;
        memset(item, 0, sizeof(tagKSDictPathList));
        item->dict = DICT_MULTINATIONAL;
        item->language = Mul_GetDictID();
        item->index = index;
        strcpy(item->path, path);
        memset(item->word, 0, sizeof(item->word));
        memcpy(item->word, entry.word, sizeof(entry.word));
        m_paths.append(item);
        memset(&entry, 0, sizeof(entry));
        index++;
        if (Mul_GetDataByIndex(index, 0, &entry) == -1)
            break;
        QString head = parser.ParseHeadword(entry.word);
        int differs;
        if (Mul_GetDictID() == MUL_KOR_CHI) {
            MulWord next;
            memset(&next, 0, sizeof(next));
            next.length = head.length();
            for (int j = 0; j < next.length; j++)
                next.text[j] = head.at(j).unicode();
            differs = Mul_WordCmp((char *)&next, (char *)&key);
        } else if (Mul_GetDictID() == MUL_CHI_KOR) {
            differs = Mul_WordCmp(head.ascii(), word.ascii());
        } else {
            differs = Mul_WordCmp(entry.word, word.ascii());
        }
        if (differs)
            break;
    }
    Mul_EngineUninit();
}

/* Shows the selected match's text. */
void KSSearchDict::procSelectionChanged(QListViewItem *item)
{
    QString text;
    QString path;
    if (item == 0) {
        m_view->setText("");
        return;
    }
    OverAgainConnect();
    item->text(0).toInt();                  /* Vendor quirk: not used */
    unsigned short dict = item->text(3).toUShort();
    unsigned int index = item->text(4).toUInt();
    path = item->text(5);
    void *entry;
    if (path.isNull() || path.isEmpty()) {
        ParserBase *parser = ParseFactory::Produce((E_NM_DICTNAME)dict);
        if (parser == 0)
            return;
        entry = Meta_GetEntryByIndex(dict, 0, index);
        if (entry == 0)
            return;
        if (dict == DICT_MODERNCHI) {
            XHSYParser *xhParser = new XHSYParser(g_KS_ptGlobalVar->dir + PICTURE_DIR, 16);
            if (xhParser == 0)
                return;
            xhParser->m_rowFlag = 1;
            xhParser->m_parts = 10;
            /* Vendor bug: not used, parser has its own settings. */
            text = parser->Parse(entry);
            delete xhParser;
        } else if (dict == DICT_HYDCD) {
            text += parser->Parse(entry);
        } else {
            text = parser->Parse(entry);
        }
    } else {
        text = GetDataByPath((char *)path.ascii(), index);
        entry = 0;
    }
    m_view->setText(text);
    Meta_FreeEntry(dict, entry);
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

/* An entry of a *.lan file as HTML. */
QString KSSearchDict::GetDataByPath(char *path, unsigned int index)
{
    char name[256];
    char dir[256];
    char suffix[256];
    memset(name, 0, sizeof(name));
    memset(dir, 0, sizeof(dir));
    memset(suffix, 0, sizeof(suffix));
    QString result;
    if (path == 0)
        return "";
    int i = strlen(path);
    while (i--) {
        if (path[i - 1] == '/')
            break;
        if (path[i - 1] == '.') {
            memset(suffix, 0, sizeof(suffix));
            strcpy(suffix, path + i);
        }
    }
    memset(dir, 0, sizeof(dir));
    memcpy(dir, path, i);
    memset(name, 0, sizeof(name));
    strcpy(name, path + i);
    if (strcmp(suffix, "lan") == 0) {
        if (Mul_EngineInit(path) != 0)
            return "";
        MulEntry *entry = (MulEntry *)malloc(sizeof(MulEntry));
        if (entry == 0)
            return "";                      /* Vendor bug: no Mul_EngineUninit */
        memset(entry, 0, sizeof(MulEntry));
        if (Mul_GetDataByIndex(index, 0, entry) != -1) {
            MulLangParser parser(g_KS_ptGlobalVar->dir + PICTURE_DIR, 16);
            result = parser.Parse(entry);
        }
        free(entry);
        Mul_EngineUninit();
    }
    return result;
}

/* As procSelected. */
void KSSearchDict::procClicked(QListViewItem *item)
{
    QString path;
    if (item == 0)
        return;
    disconnect(m_list, SIGNAL(clicked(QListViewItem *)), 0, 0);
    item->text(0).toInt();                  /* Vendor quirk: not used */
    unsigned short dict = item->text(3).toUShort();
    unsigned int index = item->text(4).toUInt();
    path = item->text(5);
    if (path.isNull() || path.isEmpty())
        DictQueryClient::Query(index, (E_NM_DICTNAME)dict);
    else
        DictQueryClient::Query(path, index, (E_NM_DICTNAME)dict);
}

bool KSSearchDict::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Enter:
            if (m_list == focusWidget()) {
                int id = m_list->currentItem()->text(0).toInt();
                procSelected(id - FIRST_ID);
            } else {
                m_attrRow = m_attrList->currentItem();
                procCBSelected(m_attrRow);
            }
            break;
        case Key_Left:
            if (m_mode == KS_SHOW_BOTH && m_attrList == focusWidget())
                m_list->setFocus();
            break;
        case Key_Right:
            if (m_mode == KS_SHOW_BOTH && m_list == focusWidget())
                m_attrList->setFocus();
            break;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        update();
        qApp->processEvents();
        if (m_mode != KS_SHOW_ATTRS) {
            puts("Rainleaf*************Windows activated!");
            m_list->setFocus();
            OverAgainConnect();
        }
    }
    return NMQWidget::event(e);
}

/* Opens the selected match in its dictionary's program. i is not used. */
void KSSearchDict::procSelected(int)
{
    if (m_list->currentItem() == 0)
        return;
    OverAgainConnect();
    QString path;
    QListViewItem *item = m_list->currentItem();
    unsigned short dict = item->text(3).toUShort();
    unsigned int index = item->text(4).toUInt();
    path = item->text(5);
    if (path.isNull() || path.isEmpty())
        DictQueryClient::Query(index, (E_NM_DICTNAME)dict);
    else
        DictQueryClient::Query(path, index, (E_NM_DICTNAME)dict);
}

void KSSearchDict::addDict()
{
    QString word;
    m_list->clear();
    short i;
    for (i = 0; i < g_KS_ptGlobalVar->count; i++) {
        qApp->processEvents();
        tagMetaHeadword *match = &g_KS_ptGlobalVar->words[i];
        char head[2000];
        memset(head, 0, sizeof(head));
        Meta_GetHeadwordByIndex(match->dict, 0, match->index, sizeof(head), head);
        ParserBase *parser = ParseFactory::Produce((E_NM_DICTNAME)match->dict);
        word = parser->ParseHeadword(head);
        QListViewItem *item = new QListViewItem(m_list, QString("%1").arg(i + FIRST_ID),
                                                getDictName(i), word, QString("%1").arg(match->dict),
                                                QString("%1").arg(match->index), 0, 0, 0);
        m_list->insertItem(item);
    }
    short id = i;
    printf("%s,%d,\n", __PRETTY_FUNCTION__, 984);
    if (KSFindSelected(DICT_MULTINATIONAL) && g_KS_ptGlobalVar->mode != KS_MODE_DEFAULT) {
        printf("%s,%d,\n", __PRETTY_FUNCTION__, 987);
        MulLangParser parser(g_KS_ptGlobalVar->dir + PICTURE_DIR, 16);
        tagKSDictPathList *path;
        for (path = m_paths.first(); path; path = m_paths.next()) {
            qApp->processEvents();
            word = QString(g_KS_ptGlobalVar->text);
            if (path->language == MUL_CHI_JAP) {
                word = QTextCodec::codecForName("gbk")->toUnicode(path->word);
                word = word.replace(QRegExp("\x08"), "");
            } else if (path->language != MUL_CHI_KOR) {
                word = parser.ParseHeadword(path->word);
                word = word.replace(QRegExp("\x08"), "");
                word = word.replace(QRegExp("<[^>]*>"), "");
            }
            QListViewItem *item = new QListViewItem(m_list, QString("%1").arg(id + FIRST_ID),
                                                    getMulLangDictName(path->language), word,
                                                    QString("%1").arg(path->dict),
                                                    QString("%1").arg(path->index),
                                                    QString("%1").arg(QString(path->path)), 0, 0);
            id++;
            m_list->insertItem(item);
        }
    }
    printf("%s,%d,\n", __PRETTY_FUNCTION__, 1034);
    m_list->setFocus();
    m_list->setCurrentItem(m_list->firstChild());
}

void KSSearchDict::ProcAddWidget(int mode)
{
    switch (mode) {
    case KS_SHOW_LIST:
        m_list = new QListView(this);
        m_list->setGeometry(0, 0, 320, 110);
        m_list->setSorting(0);
        m_list->setAllColumnsShowFocus(TRUE);
        m_list->setHScrollBarMode(QScrollView::AlwaysOff);
        m_list->setVScrollBarMode(QScrollView::AlwaysOn);
        m_list->setFrameStyle(QFrame::NoFrame);
        m_list->addColumn("No.", 0);
        m_list->addColumn("Dictionary", 128);
        m_list->addColumn("HeadWord", 176);
        m_list->addColumn("Dict ID", 0);
        m_list->addColumn("Word Index", 0);
        m_list->addColumn("Path Name", 0);
        m_list->header()->hide();
        connect(m_list, SIGNAL(selectionChanged(QListViewItem *)),
                this, SLOT(procSelectionChanged(QListViewItem *)));
        connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(procClicked(QListViewItem *)));
#ifdef NOAH_HOST_RESIZE
        m_page->add(m_list, 0, 0, NoahPage::End, NoahPage::Mid + 3);
#endif
        break;
    case KS_SHOW_ATTRS:
        m_attrList = new QListBox(this);
        m_attrList->setGeometry(0, 0, 320, 110);
        m_attrList->setVScrollBarMode(QScrollView::AlwaysOn);
        m_attrList->setHScrollBarMode(QScrollView::AlwaysOff);
        m_attrList->setFrameStyle(QFrame::NoFrame);
        connect(m_attrList, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procCBPressed(QListBoxItem *)));
        getDataAndDsp();
        break;
    case KS_SHOW_BOTH:
        m_list = new QListView(this);
        m_list->setGeometry(0, 0, 196, 110);
        m_list->setSorting(0);
        m_list->setAllColumnsShowFocus(TRUE);
        m_list->setHScrollBarMode(QScrollView::AlwaysOff);
        m_list->setVScrollBarMode(QScrollView::AlwaysOn);
        m_list->setFrameStyle(QFrame::NoFrame);
        m_list->addColumn("No.", 0);
        m_list->addColumn("Dictionary", 88);
        m_list->addColumn("HeadWord", 92);
        m_list->addColumn("Dict ID", 0);
        m_list->addColumn("Word Index", 0);
        m_list->addColumn("Path Name", 0);
        m_list->header()->hide();
        connect(m_list, SIGNAL(selectionChanged(QListViewItem *)),
                this, SLOT(procSelectionChanged(QListViewItem *)));
        connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(procClicked(QListViewItem *)));
        m_attrList = new QListBox(this);
        m_attrList->setGeometry(196, 0, 124, 110);
#ifdef NOAH_HOST_RESIZE
        m_page->add(m_list, 0, 0, NoahPage::End - 124, NoahPage::Mid + 3);
        m_page->add(m_attrList, NoahPage::End - 124, 0, NoahPage::End, NoahPage::Mid + 3);
#endif
        m_attrList->setVScrollBarMode(QScrollView::AlwaysOn);
        m_attrList->setHScrollBarMode(QScrollView::AlwaysOff);
        m_attrList->setFrameStyle(QFrame::NoFrame);
        connect(m_attrList, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procCBPressed(QListBoxItem *)));
        getDataAndDsp();
        break;
    }
}

/* Reads the 诺亚词霸 entry and lists its attributes. */
void KSSearchDict::getDataAndDsp()
{
    if (g_CB_ptWord) {
        free(g_CB_ptWord);
        g_CB_ptWord = 0;
    }
    g_CB_ptWord = (CBEntry *)malloc(sizeof(CBEntry));
    memset(g_CB_ptWord, 0, sizeof(CBEntry));
    if (g_CB_pttAttr) {
        free(g_CB_pttAttr);
        g_CB_pttAttr = 0;
    }
    g_CB_pttAttr = (CBAttrNames *)malloc(sizeof(CBAttrNames));
    memset(g_CB_pttAttr, 0, sizeof(CBAttrNames));
    CBGetAttrNameByIndex(g_CB_pttAttr->attr);
    CBGetWordContentByIndex(s_cbIndex, g_CB_ptWord);
    displayWordList();
    m_attrList->setCurrentItem(m_attrRow);
}

void KSSearchDict::displayWordList()
{
    m_attrs.clear();
    m_attrList->clear();
    m_attrCount = 0;
    m_attrRow = 0;
    for (int i = 0; i < 16; i++) {
        if (g_CB_ptWord->hasAttr[i] == 1) {
            m_attrList->insertItem(QTextCodec::codecForName("gbk")->toUnicode(g_CB_pttAttr->attr[i].name));
            m_attrs[m_attrCount] = i;
            m_attrCount++;
        }
    }
}

/* Shows the attribute's first text. Not connected. */
/* Residual: registers and copies inside the inlined QMap::operator[] of m_attrs;
   the rest differs only in branch targets. */
void KSSearchDict::procCBSelectionChanged(QListBoxItem *item)
{
    m_attrRow = m_attrList->index(item);
    m_attrList->setCurrentItem(m_attrRow);
    QString content = QString::null;
    int attr = m_attrs[m_attrRow];
    char buf[20480];
    memset(buf, 0, sizeof(char *));         /* Vendor quirk: 4 bytes, not the array */
    CBGetDirAttrContentByIndex(g_CB_ptWord->attr[attr].addr[0], buf);
    if (g_CB_pttAttr->attr[attr].kind == CB_KIND_TEXT) {
        QString s = QTextCodec::codecForName("gbk")->toUnicode(buf);
        s.replace(QRegExp(QString(QChar(0x000d))), "<br>");
        s.replace(QRegExp(QString(QChar(0x0008))), "");
        if (g_KS_ptGlobalVar->language == KS_ENGLISH)
            content += ParserBase::ParseInlinePhonetic(s, QChar(0x0003), FALSE);
        else
            content += ParserBase::ParseInlineColorPinyin(s, QChar(0x0007));
        m_view->setText(content);
    }
    if (g_CB_pttAttr->attr[attr].kind == CB_KIND_EXAM) {
        content = QTextCodec::codecForName("gbk")->toUnicode(buf);
        content.replace(QRegExp(QString(QChar(0x0006))), "");
        content.replace(QRegExp(QString(QChar(0x000d))), "<br>");
        content.replace(QRegExp(QString(QChar(0x0008))), "");
        m_view->setText(parseExamString(content));
    }
}

/* The question: the text up to the tab. */
QString KSSearchDict::parseExamString(const QString text)
{
    QString result = "";
    QString question = "";
    QString s = text;
    int end = s.find(0x0009);
    question = s.left(end);
    result = question.replace(QRegExp(QString(QChar(0x000d))), "<br>");
    return result;
}

void KSSearchDict::procCBPressed(QListBoxItem *item)
{
    if (item == 0)
        return;
    m_attrRow = m_attrList->currentItem();
    procCBSelected(m_attrRow);
}

/* Opens the window of the attribute in row i. */
void KSSearchDict::procCBSelected(int i)
{
    int attr = m_attrs[i];
    if (g_CB_pttAttr->attr[attr].kind == CB_KIND_TEXT) {
        if (m_displayWnd) {
            delete m_displayWnd;
            m_displayWnd = 0;
        }
        m_displayWnd = new CBDisplay(attr, this, "searchDisplayWnd", WType_TopLevel | WStyle_Dialog);
#ifdef NOAH_HOST_RESIZE
        noahShowPage(m_displayWnd);
#else
        m_displayWnd->showMaximized();
#endif
    } else if (g_CB_pttAttr->attr[attr].kind == CB_KIND_EXAM) {
        if (m_examWnd) {
            delete m_examWnd;
            m_examWnd = 0;
        }
        m_examWnd = new CBDisplayExam(attr, this, "searchDisplayExamWnd", WType_TopLevel | WStyle_Dialog);
#ifdef NOAH_HOST_RESIZE
        noahShowPage(m_examWnd);
#else
        m_examWnd->showMaximized();
#endif
    }
}

/* The word is in 诺亚词霸 (then s_cbIndex is its entry). */
bool KSSearchDict::isExtendExist() const
{
    if (g_KS_ptGlobalVar->word.isNull() || g_KS_ptGlobalVar->word.isEmpty())
        return FALSE;
    if (g_KS_ptGlobalVar->language == KS_ENGLISH) {
        if (!CBInit(CB_ENGLISH_FILE))
            return FALSE;
        if (CBSearchWordIndexByEnter(g_KS_ptGlobalVar->word.latin1(), &s_cbIndex) != 1) {
            puts("=========KSSearchDict::g_CB_ptGlobalVar->inputWord.notfind()");
            return FALSE;
        }
        return TRUE;
    } else if (g_KS_ptGlobalVar->language == KS_CHINESE) {
        if (!CBInit(CB_CHINESE_FILE))
            return FALSE;
        if (CBCESearchWordIndexByEnter(g_KS_ptGlobalVar->word.latin1(), &s_cbIndex) != 1) {
            puts("=========KSSearchDict::g_CB_ptGlobalVar->inputWord.notfind()");
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

void KSSearchDict::closeEvent(QCloseEvent *e)
{
    gs_bHideflag = FALSE;
    NMQWidget::closeEvent(e);
}

/* The text's frame. */
void KSSearchDict::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.setPen(QColor(188, 217, 253));
#ifdef NOAH_HOST_RESIZE
    const int w = width(), h = height(), y = h / 2 + 3;
    p.drawLine(0, y + 1, w, y + 1);
    p.drawLine(0, y, w, y);
    p.drawLine(0, h - 1, w, h - 1);
    p.drawLine(0, h - 2, w, h - 2);
    p.drawLine(0, y + 2, 0, h);
    p.drawLine(1, y + 2, 1, h);
    p.drawLine(w - 1, y + 2, w - 1, h);
    p.drawLine(w - 2, y + 2, w - 2, h);
#else
    p.drawLine(0, 111, 320, 111);
    p.drawLine(0, 110, 320, 110);
    p.drawLine(0, 213, 320, 213);
    p.drawLine(0, 212, 320, 212);
    p.drawLine(0, 112, 0, 216);
    p.drawLine(1, 112, 1, 216);
    p.drawLine(319, 112, 319, 216);
    p.drawLine(318, 112, 318, 216);
#endif
    p.end();
}

QString KSSearchDict::getDictName(short i)
{
    return getDictNameByID((E_NM_DICTNAME)g_KS_ptGlobalVar->words[i].dict);
}

QString KSSearchDict::getMulLangDictName(unsigned int language)
{
    char name[256];
    memset(name, 0, sizeof(name));
    switch (language) {
    case MUL_CHI_JAP:
        strcpy(name, "汉日词典");
        break;
    case MUL_JAP_CHI:
        strcpy(name, "日汉词典");
        break;
    case MUL_CHI_KOR:
        strcpy(name, "汉韩词典");
        break;
    case MUL_KOR_CHI:
        strcpy(name, "韩汉词典");
        break;
    case MUL_CHI_RUS:
        strcpy(name, "汉俄词典");
        break;
    case MUL_RUS_CHI:
        strcpy(name, "俄汉词典");
        break;
    case MUL_CHI_FRE:
        strcpy(name, "汉法词典");
        break;
    case MUL_FRE_CHI:
        strcpy(name, "法汉词典");
        break;
    case MUL_CHI_GER:
        strcpy(name, "汉德词典");
        break;
    case MUL_GER_CHI:
        strcpy(name, "德汉词典");
        break;
    default:
        return "";
    }
    return QTextCodec::codecForName("gbk")->toUnicode(name);
}

/* procClicked takes the connection away until the window is active again. */
void KSSearchDict::OverAgainConnect()
{
    disconnect(m_list, SIGNAL(clicked(QListViewItem *)), 0, 0);
    connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(procClicked(QListViewItem *)));
}

#ifdef NOAH_HOST_RESIZE
/* The headwords' column takes the list's extra width. */
void KSSearchDict::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (m_list)
        m_list->setColumnWidth(2, m_list->width() - 16 - m_list->columnWidth(1));
}
#endif
