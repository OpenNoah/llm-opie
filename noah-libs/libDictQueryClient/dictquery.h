/*
 * dictquery.h: libDictQueryClient (the sending side of the cross-dictionary
 * query messages) and the dictionary ids, which libDictQueryServer shares.
 * It also includes the server's header (libDictQueryServer/dictqueryserver.h),
 * so the apps need only this one. The libraries ship without a header: the
 * declarations follow their symbols, the parameter and enumerator names are ours.
 */
#ifndef DICTQUERY_H
#define DICTQUERY_H

#include <qobject.h>
#include <qstring.h>

typedef unsigned int UINT32;
typedef unsigned short UINT16;

/* Dictionary ids (values as the vendor passes them). The ids with a query
   channel name come from libDictQueryServer (NP1000/Dict_<name>, see
   dictqueryserver.cpp); 39/40 and 2/44 share a channel. */
enum E_NM_DICTNAME {
    DICT_CONCISECE = 0, DICT_LMDD = 1, DICT_LONGMAN = 2,
    DICT_NEC = 3,                                               /* newecdic */
    DICT_NEWSTANDARD = 4, DICT_ECDIC = 5, DICT_EEDIC = 6, DICT_MODERNCHI = 7,
    DICT_IDIOM = 8, DICT_CHIDIC = 9, DICT_ANCIENTCHI = 10,
    DICT_HYDCD = 11,                                            /* cedict */
    /* 常备 (standingdic): 12 word-list headwords, 13..18 the entry lists
       (libdictDataParser: all CHANGBEIParser, the id kept in g_wCBDict) */
    DICT_CB_HEADWORD = 12, DICT_CB_IRRVERB = 13, DICT_CB_WORDHEAD = 14,
    DICT_CB_PLACENAME = 15, DICT_CB_WORDTAIL = 16, DICT_CB_PROVERB = 17,
    DICT_CB_PERSONNAME = 18,
    DICT_CLASSDIC = 19,
    DICT_GRADE = 20,                                            /* 分级词典 (gradedic) */
    DICT_USERDIC = 36, DICT_NEWWORD = 37, DICT_ABBREV = 38,
    DICT_NEWTECH = 39, DICT_NEWTECH2 = 40, DICT_PRODIC = 41, DICT_CARTON = 42,
    DICT_GRAPHIC = 43, DICT_LONGMAN2 = 44, DICT_MULTINATIONAL = 46,
    DICT_SOUCI = 56, DICT_HISTORY = 57,
    DICT_NONE = 58,                                             /* libDictQueryServer's initial id */
    DICT_TRANSLATE = 59, DICT_SOUJU = 60                        /* names ours: 56 search all (souci,
                                                                   channel searchall), 57 history
                                                                   (lsjl), 59 translate,
                                                                   60 search sentences (souju, WDJK) */
};

/* Names ours (values from the code). */
enum E_QueryResult {
    QUERY_OK = 0,
    QUERY_FAIL = 1          /* no channel: unknown id, or the program did not start */
};

class DictQueryClient
{
public:
    /* Sends the word ("QueryWordMessage") to the dictionary's server, starting
       the dictionary if needed. */
    static E_QueryResult Query(QString word, E_NM_DICTNAME dict);
    /* "QueryWordIndexMessage": opens the entry with this index. */
    static E_QueryResult Query(UINT32 index, E_NM_DICTNAME dict);
    /* "QueryOtherDictMessage" (userdic, prodic, cartondic, multinational,
       searchall only). */
    static E_QueryResult Query(QString word, UINT32 index, E_NM_DICTNAME dict);
    /* Opens the word book dialog for the entry; lang 1: Chinese word book,
       else English. Vendor quirk: declared int (the apps are compiled so) but
       returns no value. */
    static int AddWordToNewWord(UINT16 lang, UINT32 index, E_NM_DICTNAME dict);
    /* Starts exe with arg; waits until channel is registered. */
    static E_QueryResult LaunchEXE(QCString exe, QCString arg, QCString channel);
};

#include "../libDictQueryServer/dictqueryserver.h"

#endif
