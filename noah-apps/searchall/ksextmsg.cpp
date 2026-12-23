/*
 * ksextmsg.cpp: see ksextmsg.h. Reconstructed from the vendor binary.
 */
#include <string.h>
#include <qtextcodec.h>
#include "ksextmsg.h"
#include "ksglobal.h"
#include "kssearchdict.h"
#include "nmmessagedialog.h"

#define KS_MAX_QUERY    64      /* characters of a word that is searched */

KSExtMsg::KSExtMsg(QObject *parent, const char *name)
    : QObject(parent, name)
{
    connect(DictQueryServer::Instance(DICT_SOUCI), SIGNAL(ReceiveMessage(const QString &)),
            this, SLOT(procReceiveMessage(const QString &)));
}

KSExtMsg::~KSExtMsg()
{
}

/* Vendor quirks: it switches the settings to the default dictionaries, which
   is saved; and every query leaves the last window to itself. */
void KSExtMsg::procReceiveMessage(const QString &word)
{
    g_KS_ptGlobalVar->text = QString(word);
    g_KS_ptGlobalVar->word = QString(QTextCodec::codecForName("gbk")->fromUnicode(word).data());
    if (word.length() > KS_MAX_QUERY) {
        NMMessageDialog::information(0, QObject::tr("No this word!"), 1100, 192, 56);
        return;
    }
    const QChar *p = g_KS_ptGlobalVar->word.unicode();
    g_KS_ptGlobalVar->language = KS_NMwcLan(g_KS_ptGlobalVar->text.at(0).unicode());
    if (g_KS_ptGlobalVar->language > KS_CHINESE) {
        NMMessageDialog::information(0, QObject::tr("No this word!"), 1100, 192, 56);
        return;
    }
    unsigned short c = p->unicode();
    memset(g_KS_ptGlobalVar->words, 0, KS_MAX_WORDS * sizeof(tagMetaHeadword));
    if (c < 0x80)
        g_KS_ptGlobalVar->language = KS_ENGLISH;
    else
        g_KS_ptGlobalVar->language = KS_CHINESE;
    g_KS_ptGlobalVar->mode = KS_MODE_DEFAULT;
    g_KS_ptGlobalVar->count = Meta_SearchWord(g_KS_ptGlobalVar->language, g_KS_ptGlobalVar->word.latin1(),
                                              KS_MAX_WORDS, g_KS_ptGlobalVar->words);
    if (g_KS_ptGlobalVar->count == 0) {
        NMMessageDialog::information(0, QObject::tr("No this word!"), 1100, 192, 56);
        return;
    }
    m_searchDict = new KSSearchDict(0, "searchall-SearchResult",
                                    Qt::WType_TopLevel | Qt::WStyle_Dialog);
    m_searchDict->init();
    m_searchDict->raise();
}
