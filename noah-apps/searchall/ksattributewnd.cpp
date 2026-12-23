/*
 * ksattributewnd.cpp: see ksattributewnd.h. Reconstructed from the vendor
 * binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include <qtimer.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "nmqtextview.h"
#include "ksattributewnd.h"
#include "necentry.h"
#include "cwengine.h"
#include "lmddparser.h"
#include "nmmessagedialog.h"

void KSAttributeWnd::init(tagIndexMode *mode)
{
    switch (g_KS_ptGlobalVar->kind) {
    case KS_PHRASE:
        ShowPhraseData(mode);
        break;
    case KS_SAME:
        ShowSameData(mode->index);
        break;
    case KS_REVERSE:
        ShowReverseData(mode);
        break;
    }
}

void KSAttributeWnd::ShowReverseData(tagIndexMode *mode)
{
    QString text;
    if (g_KS_ptGlobalVar->language == KS_ENGLISH) {
        if (mode->dict == DICT_NEC)
            text = GetTextFrmNewNEC(mode->index);
        else
            text = GetTextFrmLongMan(mode->index);
    } else {
        text = GetTextFrmXH(mode->index);
    }
    if (text.length() != 0) {
        m_view->setText(text);
        showMaximized();
    }
}

void KSAttributeWnd::init(unsigned int)
{
    ShowSentenceData();
}

/* The examples of 朗文 (up to 10 entries from the word on, as long as they
   match) and of 新英汉. */
void KSAttributeWnd::ShowSentenceData()
{
    QString text;
    char word[128];
#ifndef __mips__
    memset(word, 0, sizeof(word));
    qstrncpy(word, g_KS_ptGlobalVar->word.ascii(), sizeof(word));
#endif
    int opt = GetSortHeadWordOption();
#ifdef NOAH_HOST_PORT
    memset(word, 0, sizeof(word));
    strcpy(word, g_KS_ptGlobalVar->word.ascii());
#endif
    if (KSFindSelected(DICT_LMDD)) {
        memset(word, 0, sizeof(word));
        strcpy(word, g_KS_ptGlobalVar->word.ascii());
        unsigned int index = LmddSearchWordIndexByEnter(word, 0);
        for (int n = 0; n < 10 && index != -1; n++) {
            tagLmddWord entry;
            memset(&entry, 0, sizeof(entry));
            /* Vendor quirk: too small a buffer size first; it fails. */
            LmddGetWordContentByIndex(index, &entry, 4);
            if (LmddGetWordContentByIndex(index, &entry, sizeof(entry)) == 1 && entry.lij != -1)
                text += GetExampleDataFrmLangWen(index, &entry);
            char next[128];
            memset(next, 0, sizeof(next));
            index++;
            LmddGetWordByIndex(index, next, sizeof(next));
            SetSortHeadWordOption(0x200);
            PreprocHeadword(word);
            short r = WordCmp(word, next);
            SetSortHeadWordOption(opt);
            if (r != 0)
                break;
        }
    }
    /* Vendor bug: word is not set when 朗文 is switched off. */
    if (KSFindSelected(DICT_NEC)) {
        unsigned int count = NEC_GetEntryCount();
        unsigned int index = NEC_GetEntryIndexByHeadword(word, 0);
        NecEntry *entry = (NecEntry *)malloc(sizeof(NecEntry));
        NecAttr *attr = (NecAttr *)malloc(sizeof(NecAttr));
        memset(entry, 0, sizeof(NecEntry));
        memset(attr, 0, sizeof(NecAttr));
        if (index < count)
            NEC_GetEntryByIndex(index, (char *)entry);
        else if (index < count + NEC_GetDuplicatedEntryCount())
            NEC_GetDuplicatedEntryByIndex(index, (char *)entry);
        *attr = entry->attr;
        if (attr->hasExample)
            text += GetExampleDataFrmNewNEC(index, attr->exampleAddr);
        free(attr);
        free(entry);
    }
    if (text.length() != 0) {
        m_view->setText(text);
        showMaximized();
    } else {
        NMMessageDialog::information(this, QObject::tr("Not the example!"), 800, 192, 56);
        close();
    }
}

QString KSAttributeWnd::GetExampleDataFrmLangWen(unsigned int, tagLmddWord *entry)
{
    QString result("");
    if (LmddGetLijAttr(entry)) {
        unsigned int count = entry->lijCount;
        QString imageDir = QPEApplication::qpeDir();
        imageDir += "/pics/np1000/dict/";
        LmddEntryParser parser(imageDir, 16);
        char buf[18000] = "";
        for (unsigned int i = 0; i < count; i++) {
            memset(buf, 0, sizeof(buf));
            if (LmddGetLijContentByIndex(entry, i, buf, sizeof(buf)) == 0)
                break;
            result += parser.ParseDefinition(buf);
            result += "<br>";
        }
    }
    return result;
}

#define NEC_EXAMPLE_SIZE    800

/* Vendor bugs: with no examples it writes the text's final 0 into a block of
   0 bytes; and the "<br>"s can make the text longer than its buffer. */
QString KSAttributeWnd::GetExampleDataFrmNewNEC(unsigned int, unsigned int addr)
{
    QString result;
    int count = NEC_GetExampleCount(addr);
#ifdef __mips__
    char *buf = (char *)malloc(count * NEC_EXAMPLE_SIZE);
#else
    char *buf = (char *)calloc(count + 1, NEC_EXAMPLE_SIZE + 4);
#endif
    memset(buf, 0, count * NEC_EXAMPLE_SIZE);
    QString text;
    for (int i = 0; i < count; i++) {
        memset(buf, 0, NEC_EXAMPLE_SIZE);
        NEC_GetExample(addr, i + 1, NEC_EXAMPLE_SIZE, buf);
        text += QString(buf) + "<br>";
    }
    memset(buf, 0, count * NEC_EXAMPLE_SIZE);
#ifdef __mips__
    strcpy(buf, text.latin1());
    NECEntryParser parser(QString::null, 16);
    result += parser.NecParseAttribute(buf);
    free(buf);
    return result;
#else
    if (text.length() != 0)
        strcpy(buf, text.latin1());
    NECEntryParser parser(QString::null, 16);
    result += parser.NecParseAttribute(buf);
    free(buf);
    return result;
#endif
}

void KSAttributeWnd::ShowSameData(unsigned int index)
{
    QString text;
    if (g_KS_ptGlobalVar->language == KS_ENGLISH)
        text = GetTextFrmNewNEC(index);
    else
        text = GetTextFrmXH(index);
    if (text.length() != 0) {
        m_view->setText(text);
        showMaximized();
    }
}

/* Vendor quirk: the headword's part, then the parts 2 and 8 in a second pass. */
QString KSAttributeWnd::GetTextFrmXH(unsigned int index)
{
    QString result;
    char *entry = (char *)malloc(0x3270);
    if (entry == 0)
        return QString("");
    memset(entry, 0, 0x3270);
    if (XH_GetExplFromIndex(index, 0, entry) == 0)
        return QString("");             /* Vendor bug: entry is not freed */
    XHSYParser *parser = new XHSYParser(g_KS_ptGlobalVar->dir + "/pics/np1000/dict/", 16);
    if (parser == 0) {
        free(entry);
        return QString("");
    }
    parser->m_parts = 1;
    result = parser->Parse(entry);
    parser->m_rowFlag = 1;
    parser->m_parts = 10;
    result += parser->Parse(entry);
    delete parser;
    free(entry);
    return result;
}

KSAttributeWnd::KSAttributeWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(tr("诺亚词霸"));
    setFixedSize(320, 216);
    m_view = new NMQTextView(this);
    m_view->setGeometry(0, 0, 320, 216);
    m_view->setTextFormat(RichText);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setVScrollBarMode(QScrollView::AlwaysOn);
    m_view->setFrameStyle(QFrame::NoFrame);
    m_view->viewport()->setDisabled(TRUE);
    m_view->setFocusPolicy(NoFocus);
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
    Global::hideInputMethod();
}

void KSAttributeWnd::ShowPhraseData(tagIndexMode *mode)
{
    QString text(0);
    if (mode->dict == DICT_LMDD)
        text = GetTextFrmLongMan(mode->index);
    else
        text = GetTextFrmNewNEC(mode->index);
    if (text.length() != 0) {
        m_view->setText(text);
        showMaximized();
    }
}

QString KSAttributeWnd::GetTextFrmNewNEC(unsigned int index)
{
    QString result;
    ParserBase *parser = ParseFactory::Produce(DICT_NEC);   /* Vendor bug: never freed */
    unsigned int count = NEC_GetEntryCount();
    NecEntry *entry = (NecEntry *)malloc(sizeof(NecEntry));
    NecAttr *attr = (NecAttr *)malloc(sizeof(NecAttr));     /* Vendor quirk: not used */
    memset(entry, 0, sizeof(NecEntry));
    memset(attr, 0, sizeof(NecAttr));
    if (index < count)
        NEC_GetEntryByIndex(index, (char *)entry);
    else if (index < count + NEC_GetDuplicatedEntryCount())
        NEC_GetDuplicatedEntryByIndex(index, (char *)entry);
    result = parser->Parse(entry);
    if (attr)
        free(attr);
    if (entry)
        free(entry);
    return result;
}

QString KSAttributeWnd::GetTextFrmLongMan(unsigned int index)
{
    QString result;
    ParserBase *parser = ParseFactory::Produce(DICT_LMDD);
    tagLmddWord *entry = (tagLmddWord *)malloc(sizeof(tagLmddWord));
    memset(entry, 0, sizeof(tagLmddWord));
    LmddGetWordContentByIndex(index, entry, sizeof(tagLmddWord));
    parser->m_parts = 31;
    result = parser->Parse(entry);
    if (entry)
        free(entry);
    free(parser);           /* Vendor bug: made with new; its strings leak */
    return result;
}

/* The arrow and page keys go to the text. */
bool KSAttributeWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *key = (QKeyEvent *)e;
        QKeyEvent *ev;
        switch (key->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Up:
            ev = new QKeyEvent(QEvent::KeyPress, Key_Up, key->ascii(),
                               key->state());
            QApplication::postEvent(m_view, ev);
            return TRUE;
        case Key_Down:
            ev = new QKeyEvent(QEvent::KeyPress, Key_Down, key->ascii(),
                               key->state());
            QApplication::postEvent(m_view, ev);
            return TRUE;
        case Key_Left:
        case Key_Prior:
            ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, key->ascii(),
                               key->state());
            QApplication::postEvent(m_view, ev);
            return TRUE;
        case Key_Right:
        case Key_Next:
            ev = new QKeyEvent(QEvent::KeyPress, Key_Next, key->ascii(),
                               key->state());
            QApplication::postEvent(m_view, ev);
            return TRUE;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        update();
    }
    return NMQWidget::event(e);
}

KSAttributeWnd::~KSAttributeWnd()
{
}

void KSAttributeWnd::closeEvent(QCloseEvent *e)
{
    g_isMainWndFlag = FALSE;
    QTimer::singleShot(10, parentWidget(), SLOT(setFocusWnd()));
    NMQWidget::closeEvent(e);
}

void KSAttributeWnd::paintEvent(QPaintEvent *)
{
}
