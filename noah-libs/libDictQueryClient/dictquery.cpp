/*
 * dictquery.cpp: libDictQueryClient's DictQueryClient (see dictquery.h). A query
 * starts the target dictionary's program (with "-EXT") unless its QCop channel
 * NP1000/Dict_<name> is already registered, then sends the message there
 * (libDictQueryServer receives it).
 */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <qapplication.h>
#include <qcopchannel_qws.h>
#include <qpe/global.h>
#include <qpe/qcopenvelope_qws.h>
#include "dictquery.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#ifdef NOAH_HOST_ROOTFS
#include <qpe/noahfileops.h>
#endif
#include "newword.h"

/* The vendor's trace prints the source line numbers it had (748, 766). */
#define TRACE(line) printf("%s,%d\n", __PRETTY_FUNCTION__, line)

#define MAX_LAUNCH_TIMES 6

/* Each case: the channel name, the program, its argument. */
#define TARGET(name) \
    channel += name; \
    exe = name; \
    arg = "-EXT"; \
    break

/* Starts exe arg and waits up to 4.5 s for the channel. */
E_QueryResult DictQueryClient::LaunchEXE(QCString exe, QCString arg, QCString channel)
{
#ifdef NOAH_HOST_ROOTFS
    if (!noahCanExecute(exe))   /* else 4.5 s of waiting */
        return QUERY_FAIL;
#endif
    Global::execute(exe, arg);
    TRACE(748);
    for (int iLaunchTimes = 1; iLaunchTimes < MAX_LAUNCH_TIMES; iLaunchTimes++) {
        puts("iLaunchTimes++ < MAX_LAUNCH_TIMES");
        if (QCopChannel::isRegistered(channel)) {
            puts("iLaunchTimes++ < MAX_LAUNCH_TIMES1");
            /* These are given more time to set up. */
            if (exe.find("ecdic") == 0 || exe.find("longman") == 0 || exe.find("gradedic") == 0)
                usleep(1500000);
            return QUERY_OK;
        }
        usleep(iLaunchTimes * 300000);
    }
    TRACE(766);
    return QUERY_FAIL;
}

/* "QueryOtherDictMessage": dict, index and word; only to these five. */
E_QueryResult DictQueryClient::Query(QString word, UINT32 index, E_NM_DICTNAME dict)
{
    QCString channel("NP1000/Dict_");
    QCString exe("");
    QCString arg("");

    switch (dict) {
    case DICT_USERDIC: TARGET("userdic");
    case DICT_PRODIC: TARGET("prodic");
    case DICT_CARTON: TARGET("cartondic");
    case DICT_MULTINATIONAL: TARGET("multinational");
    case DICT_SOUCI: TARGET("searchall");
    default:
        return QUERY_FAIL;
    }
    E_QueryResult ret = LaunchEXE(exe, arg, channel);
    QCopEnvelope e(channel, "QueryOtherDictMessage");
    e << (UINT16)dict;
    e << index;
    e << word;
    return ret;
}

/* "QueryWordMessage": the word. Vendor quirk: an id without a
   case still launches (an empty program name) and sends to "NP1000/Dict_". */
E_QueryResult DictQueryClient::Query(QString word, E_NM_DICTNAME dict)
{
    QCString channel("NP1000/Dict_");
    QCString exe("");
    QCString arg("");

    switch (dict) {
    case DICT_CONCISECE: TARGET("concisece");
    case DICT_LONGMAN: TARGET("longman");
    case DICT_LMDD: TARGET("lmdd_dict");
    case DICT_NEC: TARGET("newecdic");
    case DICT_NEWSTANDARD: TARGET("newstandard");
    case DICT_ECDIC: TARGET("ecdic");
    case DICT_EEDIC: TARGET("eedic");
    case DICT_MODERNCHI: TARGET("modernchi");
    case DICT_IDIOM: TARGET("idiomdic");
    case DICT_CHIDIC: TARGET("chidic");
    case DICT_ANCIENTCHI: TARGET("ancientchi");
    case DICT_HYDCD: TARGET("cedict");
    case DICT_GRADE: TARGET("gradedic");
    case DICT_ABBREV: TARGET("abbrevdic");
    case DICT_CB_HEADWORD: TARGET("standingdic");
    case DICT_CLASSDIC: TARGET("classdic");
    case DICT_USERDIC: TARGET("userdic");
    case DICT_NEWWORD: TARGET("newword");
    case DICT_NEWTECH:
    case DICT_NEWTECH2: TARGET("newtech");
    case DICT_PRODIC: TARGET("prodic");
    case DICT_CARTON: TARGET("cartondic");
    case DICT_GRAPHIC: TARGET("graphicdic");
    case DICT_LONGMAN2: TARGET("longman");     /* written twice (layout) */
    case DICT_MULTINATIONAL: TARGET("multinational");
    case DICT_SOUCI: TARGET("searchall");
    case DICT_HISTORY: TARGET("lsjl");
    case DICT_TRANSLATE: TARGET("translate");
    case DICT_SOUJU: TARGET("WDJK");
    default:
        break;
    }
    E_QueryResult ret = LaunchEXE(exe, arg, channel);
    QCopEnvelope e(channel, "QueryWordMessage");
    e << word;
    return ret;
}

/* "QueryWordIndexMessage": dict and index. Unknown ids as above. */
E_QueryResult DictQueryClient::Query(UINT32 index, E_NM_DICTNAME dict)
{
    QCString channel("NP1000/Dict_");
    QCString exe("");
    QCString arg("");

    switch (dict) {
    case DICT_CONCISECE: TARGET("concisece");
    case DICT_LONGMAN: TARGET("longman");
    case DICT_LMDD: TARGET("lmdd_dict");
    case DICT_NEC: TARGET("newecdic");
    case DICT_NEWSTANDARD: TARGET("newstandard");
    case DICT_ECDIC: TARGET("ecdic");
    case DICT_EEDIC: TARGET("eedic");
    case DICT_MODERNCHI: TARGET("modernchi");
    case DICT_IDIOM: TARGET("idiomdic");
    case DICT_CHIDIC: TARGET("chidic");
    case DICT_ANCIENTCHI: TARGET("ancientchi");
    case DICT_HYDCD: TARGET("cedict");
    case DICT_GRADE: TARGET("gradedic");
    case DICT_ABBREV: TARGET("abbrevdic");
    case DICT_CB_HEADWORD: TARGET("standingdic");
    case DICT_CLASSDIC: TARGET("classdic");
    case DICT_USERDIC: TARGET("userdic");
    case DICT_NEWWORD: TARGET("newword");
    case DICT_NEWTECH:
    case DICT_NEWTECH2: TARGET("newtech");
    case DICT_PRODIC: TARGET("prodic");
    case DICT_CARTON: TARGET("cartondic");
    case DICT_GRAPHIC: TARGET("graphicdic");
    case DICT_LONGMAN2: TARGET("longman");     /* written twice (layout) */
    case DICT_MULTINATIONAL: TARGET("multinational");
    case DICT_SOUCI: TARGET("searchall");
    case DICT_HISTORY: TARGET("lsjl");
    default:
        break;
    }
    E_QueryResult ret = LaunchEXE(exe, arg, channel);
    QCopEnvelope e(channel, "QueryWordIndexMessage");
    e << (UINT16)dict;
    e << index;
    return ret;
}

/* Defined last: g++ then emits the functions in the vendor's order. Vendor quirk:
   returns no value (see dictquery.h). */
int DictQueryClient::AddWordToNewWord(UINT16 lang, UINT32 index, E_NM_DICTNAME dict)
{
    tagWord word;

    memset(&word, 0, sizeof(word));
    word.dwIndex = index;
    word.wDict = dict;
    newword *w = new newword(qApp->activeWindow(), 0,
                             Qt::WType_TopLevel | Qt::WType_Popup | Qt::WStyle_Dialog);
    w->initTitleList(lang == 1 ? WB_DICT_CHINESE : WB_DICT_ENGLISH, word);
#ifdef NOAH_HOST_RESIZE
    w->move(noahPopupPos(w->parentWidget(), 70, 60));
#else
    w->move(70, 60);
#endif
    w->show();
#if __GNUC__ > 4 || defined(__clang__)
    return 0;       /* newer g++ emits no return at all here: the call would crash */
#endif
}
