/*
 * ksattrlistwnd.cpp: see ksattrlistwnd.h. Reconstructed from the vendor
 * binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include <qheader.h>
#include <qlistview.h>
#include <qpainter.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include "ksattrlistwnd.h"
#include "ksattributewnd.h"
#include "necentry.h"
#include "cwengine.h"
#include "xhsyengine.h"
#include "nmmessagedialog.h"

/* Column 0 is a number from 100 on: the list sorts it as text. */
#define FIRST_ID    100


KSAttrListWnd::KSAttrListWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(tr("诺亚词霸"));
    setFixedSize(320, 216);
    m_list = new QListView(this);
    m_list->setGeometry(0, 0, 320, 216);
    m_list->setSorting(0);
    m_list->setAllColumnsShowFocus(TRUE);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setVScrollBarMode(QScrollView::AlwaysOn);
    m_list->setFrameStyle(QFrame::NoFrame);
    m_list->addColumn("No.", 0);
    m_list->addColumn("Content", 306);
    m_list->header()->hide();
    connect(m_list, SIGNAL(selectionChanged(QListViewItem *)),
            this, SLOT(procSelectionChanged(QListViewItem *)));
    connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(procClicked(QListViewItem *)));
    m_items = new QMap<int, tagIndexMode *>;
    m_count = 0;
    m_attributeWnd = 0;
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
    Global::hideInputMethod();
}
void KSAttrListWnd::init()
{
    QString text;
    m_list->clear();
    switch (g_KS_ptGlobalVar->kind) {
    case KS_PHRASE:
        procSearchByPhrase();
        text = QObject::tr("Not the phrase!");
        break;
    case KS_SAME:
        procSearchBySame();
        text = QObject::tr("Not the same!");
        break;
    case KS_REVERSE:
        procSearchByReverse();
        text = QObject::tr("Not the reverse!");
        break;
    }
    if (m_list->childCount() > 0) {
        m_list->setFocus();
        m_list->setCurrentItem(m_list->firstChild());
        showMaximized();
    } else {
        NMMessageDialog::information(this, text, 800, 192, 56);
        close();
    }
}

/* Vendor quirk: searches for a Chinese word as for an English one. */
/* Residual (1 instruction): the operands of the loop's compare are exchanged. */
void KSAttrListWnd::procSearchByPhrase()
{
    char word[128];
#ifdef NOAH_HOST_PORT       /* 256 bytes of it are written below */
    char next[256];
#else
    char next[128];
#endif
    memset(word, 0, sizeof(word));
    memset(next, 0, sizeof(next));
    int opt = GetSortHeadWordOption();
    strcpy(word, g_KS_ptGlobalVar->word.ascii());
    m_list->clear();
    m_items->clear();
    m_count = 0;
    if (KSFindSelected(DICT_LMDD)) {
        memset(word, 0, sizeof(word));
        strcpy(word, g_KS_ptGlobalVar->word.ascii());
        unsigned int index = LmddSearchWordIndexByEnter(word, 0);
        for (int n = 0; n < 10; n++) {
            if (index == -1)
                break;
            tagLmddWord entry;
            memset(&entry, 0, sizeof(entry));
            if (LmddGetWordContentByIndex(index, &entry, sizeof(entry)) == 1 && entry.piany != -1)
                GetPhraseDataFrmLangWen(&entry);
            memset(next, 0, 128);
            index++;
            LmddGetWordByIndex(index, next, 128);
            SetSortHeadWordOption(0x200);
            PreprocHeadword(word);
            short r = WordCmp(word, next);
            SetSortHeadWordOption(opt);
            if (r != 0)
                break;
        }
    }
    if (KSFindSelected(DICT_NEC)) {
        unsigned int index = NEC_GetEntryIndexByHeadword(word, 0);
        for (int i = 0; i < 10; i++) {
            unsigned int addr = GetOffsetFrmNewNEC(index, NEC_ATTR_PHRASE);
            if (addr)
                GetListDataFrmNewNEC(addr, NEC_ATTR_PHRASE);
            index++;
            memset(next, 0, 256);           /* Vendor bug: next has 128 bytes */
            if (NEC_GetHeadwordByIndex(index, 256, next) == 0)
                break;
            if (strcmp(next, word) != 0)
                break;
        }
    }
}

void KSAttrListWnd::GetPhraseDataFrmLangWen(tagLmddWord *entry)
{
    QString text;
    char word[256] = "";
    ParserBase *parser = ParseFactory::Produce(DICT_LMDD);  /* Vendor bug: never freed */
    LmddGetPianyAttr(entry);
    int count = entry->pianyCount;
    for (int i = 0; i < count; i++) {
        memset(word, 0, 128);
        LmddGetWordByIndex(entry->pianyIndex[i], word, 120);
        text = parser->ParseHeadword(word);
        QListViewItem *item = new QListViewItem(m_list, QString("%1").arg(m_count + FIRST_ID),
                                                text, 0, 0, 0);
        m_list->insertItem(item);
        tagIndexMode *mode = new tagIndexMode;
        memset(mode, 0, sizeof(tagIndexMode));
        mode->index = entry->pianyIndex[i];
        mode->dict = DICT_LMDD;
        m_items->insert(m_count++, mode);
    }
}

/* English: the antonyms of 朗文 and 新英汉; Chinese: those of 现代汉语. */
/* Residual (1 instruction): as in procSearchByPhrase. */
void KSAttrListWnd::procSearchByReverse()
{
    char word[256];
    char next[256];
    memset(word, 0, sizeof(word));
    memset(next, 0, sizeof(next));
    int opt = GetSortHeadWordOption();
    m_list->clear();
    m_items->clear();
    m_count = 0;
    if (g_KS_ptGlobalVar->language == KS_ENGLISH) {
        if (KSFindSelected(DICT_LMDD)) {
            memset(word, 0, 128);
            strcpy(word, g_KS_ptGlobalVar->word.ascii());
            unsigned int index = LmddSearchWordIndexByEnter(word, 0);
            for (int n = 0; n < 10; n++) {
                if (index == -1)
                    break;
                tagLmddWord entry;
                memset(&entry, 0, sizeof(entry));
                if (LmddGetWordContentByIndex(index, &entry, sizeof(entry)) == 1 && entry.fany != -1)
                    GetReveDataFrmLangWen(&entry);
                memset(next, 0, 128);
                index++;
                LmddGetWordByIndex(index, next, 128);
                SetSortHeadWordOption(0x200);
                PreprocHeadword(word);
                short r = WordCmp(word, next);
                SetSortHeadWordOption(opt);
                if (r != 0)
                    break;
            }
        }
        if (KSFindSelected(DICT_NEC)) {
            memset(word, 0, sizeof(word));
            strcpy(word, g_KS_ptGlobalVar->word.ascii());
            unsigned int index = NEC_GetEntryIndexByHeadword(word, 0);
            for (int i = 0; i < 10; i++) {
                unsigned int addr = GetOffsetFrmNewNEC(index, NEC_ATTR_ANTONYM);
                if (addr)
                    GetListDataFrmNewNEC(addr, NEC_ATTR_ANTONYM);
                index++;
                memset(next, 0, sizeof(next));
                if (NEC_GetHeadwordByIndex(index, sizeof(next), next) == 0)
                    break;
                if (strcmp(next, word) != 0)
                    break;
            }
        }
    } else {
        if (KSFindSelected(DICT_MODERNCHI))
            GetListReveDataFrmXH();
    }
}

void KSAttrListWnd::GetReveDataFrmLangWen(tagLmddWord *entry)
{
    QString text;
    char word[256] = "";
    ParserBase *parser = ParseFactory::Produce(DICT_LMDD);  /* Vendor bug: never freed */
    LmddGetFanyAttr(entry);
    tagIndexMode *mode;
    int count = entry->fanyCount;
    for (int i = 0; i < count; i++) {
        memset(word, 0, 128);
        LmddGetWordByIndex(entry->fanyIndex[i], word, 120);
        text = parser->ParseHeadword(word);
        QListViewItem *item = new QListViewItem(m_list, QString("%1").arg(m_count + FIRST_ID),
                                                text, 0, 0, 0);
        m_list->insertItem(item);
        mode = new tagIndexMode;
        memset(mode, 0, sizeof(tagIndexMode));
        mode->index = entry->fanyIndex[i];
        mode->dict = DICT_LMDD;
        m_items->insert(m_count++, mode);
    }
}

/* English: the synonyms of 新英汉; Chinese: those of 现代汉语. */
void KSAttrListWnd::procSearchBySame()
{
    char word[256];
    char next[256];
    memset(word, 0, sizeof(word));
    memset(next, 0, sizeof(next));
    if (g_KS_ptGlobalVar->language == KS_ENGLISH) {
        m_list->clear();
        m_items->clear();
        m_count = 0;
        if (KSFindSelected(DICT_NEC)) {
            memset(word, 0, sizeof(word));
            strcpy(word, g_KS_ptGlobalVar->word.ascii());
            unsigned int index = NEC_GetEntryIndexByHeadword(word, 0);
            for (int i = 0; i < 10; i++) {
                unsigned int addr = GetOffsetFrmNewNEC(index, NEC_ATTR_SYNONYM);
                if (addr)
                    GetListDataFrmNewNEC(addr, NEC_ATTR_SYNONYM);
                index++;
                memset(next, 0, sizeof(next));
                if (NEC_GetHeadwordByIndex(index, sizeof(next), next) == 0)
                    break;
                if (strcmp(next, word) != 0)
                    break;
            }
        }
    } else {
        /* Vendor quirk: m_items keeps the last search's records. */
        if (KSFindSelected(DICT_MODERNCHI))
            GetListSynoDataFrmXH();
    }
}

/* addr: a list of entry indices from GetOffsetFrmNewNEC: the count (a byte),
   then 4 bytes for each entry, one less than its index. */
void KSAttrListWnd::GetListDataFrmNewNEC(unsigned int addr, unsigned int attr)
{
    QString text;
    char word[80];
    memset(word, 0, sizeof(word));
    unsigned char *list;
    unsigned int count;
    ParserBase *parser;
    tagIndexMode *mode;
    parser = ParseFactory::Produce(DICT_NEC);    /* Vendor bug: never freed */
    list = (unsigned char *)malloc(0x201);
    memset(list, 0, 0x201);
    switch (attr) {
    case NEC_ATTR_PHRASE:
        NEC_GetPhraseAttr(addr, (char *)list);
        break;
    case NEC_ATTR_SYNONYM:
        NEC_GetSynonymAttr(addr, (char *)list);
        break;
    case NEC_ATTR_ANTONYM:
        NEC_GetAntonymAttr(addr, (char *)list);
        break;
    default:
        return;                             /* Vendor bug: list is not freed */
    }
    count = list[0];
    unsigned int *entries = (unsigned int *)(list + 1);
    unsigned int total = NEC_GetEntryCount();
    for (int i = 0; i < count; i++, entries++) {
        if (*entries + 1 < total)
            NEC_GetHeadwordByIndex(*entries + 1, sizeof(word), word);
        else if (*entries + 1 < total + NEC_GetDuplicatedEntryCount())
            NEC_GetDuplicatedHeadwordByIndex(*entries + 1, sizeof(word), word);
        text = parser->ParseHeadword(word);
        QListViewItem *item = new QListViewItem(m_list, QString("%1").arg(m_count + FIRST_ID),
                                                text, 0, 0, 0);
        m_list->insertItem(item);
        mode = new tagIndexMode;
        memset(mode, 0, sizeof(tagIndexMode));
        mode->index = *entries + 1;
        mode->dict = DICT_NEC;
        m_items->insert(m_count++, mode);
        memset(word, 0, sizeof(word));
    }
    free(list);
}

void KSAttrListWnd::GetListSynoDataFrmXH()
{
    QString text;
    unsigned int count;
    unsigned int i;
    int addr;
    tagIndexMode *mode;
    QListViewItem *item;
    char word[110];
    memset(word, 0, sizeof(word));
    strcpy(word, g_KS_ptGlobalVar->word.ascii());
    int index = XH_GetIndexFromWord(word, 1);
    XHEntry entry;
    memset(&entry, 0, sizeof(entry));
    if (XH_GetExplFromIndex(index, 0, (char *)&entry) == 0)
        return;
    addr = entry.synoAddr;
    if (addr != -1) {
        count = XH_GetSynoNumFromAddr(addr);
        for (i = 0; i < count; i++) {
            index = XH_GetSynoDataFromAddr(addr, i);
            if (XH_GetExplFromIndex(index, 0, (char *)&entry)) {
                text = QTextCodec::codecForName("gbk")->toUnicode(QString(entry.word).latin1());
                item = new QListViewItem(m_list, QString("%1").arg(m_count + FIRST_ID),
                                                        text, 0, 0, 0);
                m_list->insertItem(item);
                mode = new tagIndexMode;
                mode->index = index;
                mode->dict = DICT_MODERNCHI;
                m_items->insert(m_count++, mode);
            }
        }
    }
}

void KSAttrListWnd::GetListReveDataFrmXH()
{
    QString text;
    unsigned int count;
    unsigned int i;
    int addr;
    tagIndexMode *mode;
    QListViewItem *item;
    char word[110];
    memset(word, 0, sizeof(word));
    strcpy(word, g_KS_ptGlobalVar->word.ascii());
    int index = XH_GetIndexFromWord(word, 1);
    XHEntry entry;
    memset(&entry, 0, sizeof(entry));
    if (XH_GetExplFromIndex(index, 0, (char *)&entry) == 0)
        return;
    addr = entry.reveAddr;
    if (addr != -1) {
        count = XH_GetReveNumFromAddr(addr);
        for (i = 0; i < count; i++) {
            index = XH_GetReveDataFromAddr(addr, i);
            if (XH_GetExplFromIndex(index, 0, (char *)&entry)) {
                text = QTextCodec::codecForName("gbk")->toUnicode(QString(entry.word).latin1());
                item = new QListViewItem(m_list, QString("%1").arg(m_count + FIRST_ID),
                                                        text, 0, 0, 0);
                m_list->insertItem(item);
                mode = new tagIndexMode;
                mode->index = index;
                mode->dict = DICT_MODERNCHI;
                m_items->insert(m_count++, mode);
            }
        }
    }
}

bool KSAttrListWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *key = (QKeyEvent *)e;
        QKeyEvent *ev;
        switch (key->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Enter:
            if (m_list)
                procClicked(m_list->currentItem());
            break;
        case Key_Prior:
        case Key_F9:
            ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, key->ascii(),
                               key->state());
            QApplication::postEvent(m_list, ev);
            return TRUE;
        case Key_Next:
        case Key_F10:
            ev = new QKeyEvent(QEvent::KeyPress, Key_Next, key->ascii(),
                               key->state());
            QApplication::postEvent(m_list, ev);
            return TRUE;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        m_list->setFocus();
        update();
        qApp->processEvents();
    }
    return NMQWidget::event(e);
}

/* Vendor bug: the records in m_items are not freed. */
KSAttrListWnd::~KSAttrListWnd()
{
    if (m_items)
        delete m_items;
    m_items = 0;
}

/* Opens the entry. */
void KSAttrListWnd::procClicked(QListViewItem *item)
{
    if (item == 0)
        return;
    int id = item->text(0).toInt();
    tagIndexMode *mode = m_items->find(id - FIRST_ID).data();
    if (mode->dict == DICT_ECDIC) {         /* no search sets this one */
        DictQueryClient::Query(mode->index, DICT_ECDIC);
    } else {
        m_attributeWnd->init(mode);
        m_attributeWnd->raise();
    }
}

unsigned int KSAttrListWnd::GetOffsetFrmNewNEC(unsigned int index, unsigned int attr)
{
    unsigned int addr = 0;
    unsigned int count = NEC_GetEntryCount();
    NecEntry *entry = (NecEntry *)malloc(sizeof(NecEntry));
    NecAttr *attrs = (NecAttr *)malloc(sizeof(NecAttr));
    memset(entry, 0, sizeof(NecEntry));
    memset(attrs, 0, sizeof(NecAttr));
    if (index < count)
        NEC_GetEntryByIndex(index, (char *)entry);
    else if (index < count + NEC_GetDuplicatedEntryCount())
        NEC_GetDuplicatedEntryByIndex(index, (char *)entry);
    *attrs = entry->attr;
    switch (attr) {
    case NEC_ATTR_PHRASE:
        if (attrs->hasPhrase)
            addr = attrs->phraseAddr;
        break;
    case NEC_ATTR_SYNONYM:
        if (attrs->hasSynonym)
            addr = attrs->synonymAddr;
        break;
    case NEC_ATTR_ANTONYM:
        if (attrs->hasAntonym)
            addr = attrs->antonymAddr;
        break;
    }
    free(attrs);
    free(entry);
    return addr;
}

void KSAttrListWnd::closeEvent(QCloseEvent *e)
{
    NMQWidget::closeEvent(e);
}

/* The frame. */
void KSAttrListWnd::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.setPen(QColor(188, 217, 253));
    p.drawLine(0, -1, 320, -1);
    p.drawLine(0, -2, 320, -2);
    p.drawLine(0, 213, 320, 213);
    p.drawLine(0, 212, 320, 212);
    p.drawLine(0, 0, 0, 216);
    p.drawLine(1, 0, 1, 216);
    p.drawLine(319, 0, 319, 216);
    p.drawLine(318, 0, 318, 216);
    p.end();
}

void KSAttrListWnd::procSelectionChanged(QListViewItem *)
{
}

#ifdef NOAH_HOST_RESIZE
/* The column fills the list. */
void KSAttrListWnd::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    m_list->setColumnWidth(1, width() - 14);
}
#endif
