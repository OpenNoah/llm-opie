/*
 * parsefactory.cpp: ParseFactory (see parsefactory.h). The cases in the
 * vendor's block order, two parsers with two equal cases each as in the
 * vendor's code; the font size is 16 except for the 12-pixel dictionaries.
 */
#include "parsefactory.h"
#include "xhsyparser.h"
#include "longmanentryparser.h"
#include "lmddentryparser.h"
#include "gradeparser.h"
#include "oxparser.h"
#include "necentryparser.h"
#include "nkbparser.h"
#include "engengparser.h"
#include "ntparser.h"
#include "ntceparser.h"
#include "dmparser.h"
#include "chsparser.h"
#include "gcparser.h"
#include "lmceparser.h"
#include "changbeiparser.h"
#include "idiomparser.h"

#include <qpe/qpeapplication.h>

/* The entry list of the last CHANGBEIParser made (see changbeiparser.h). */
unsigned short g_wCBDict;

ParserBase *ParseFactory::Produce(E_NM_DICTNAME dict)
{
    QString qpeDir = QPEApplication::qpeDir();
    QString dir = qpeDir + "/pics/np1000/dict/";
    ParserBase *p = 0;
    switch (dict) {
    case DICT_MODERNCHI:
        p = new XHSYParser(dir, 16);
        break;
    case DICT_CHIDIC:
        p = new XHSYParser(dir, 16);
        break;
    case DICT_LONGMAN:
    case DICT_ECDIC:
        p = new LongmanEntryParser(dir, 16);
        break;
    case DICT_GRAPHIC:
    case DICT_LONGMAN2:
        p = new LongmanEntryParser(dir, 16);
        break;
    case DICT_LMDD:
        p = new LmddEntryParser(dir, 16);
        break;
    case DICT_GRADE:
        p = new GradeParser(dir, 16);
        break;
    case 45:
        p = new OXParser(dir, 12);
        break;
    case DICT_NEC:
        p = new NECEntryParser(dir, 16);
        break;
    case DICT_NEWSTANDARD:
        p = new NkbParser(dir, 16);
        break;
    case DICT_EEDIC:
    case DICT_ABBREV:
        p = new EngEngParser(dir, 16);
        break;
    case DICT_NEWTECH:
        p = new NTParser(dir, 12);
        break;
    case DICT_NEWTECH2:
        p = new NTCEParser(dir, 12);
        break;
    case DICT_CARTON:
        p = new DMParser(dir, 16);
        break;
    case DICT_CONCISECE:
        p = new CHSParser(dir, 12);
        break;
    case DICT_ANCIENTCHI:
        p = new GCParser(dir, 16);
        break;
    case DICT_HYDCD:
        p = new LmceParser(dir, 12);
        break;
    case DICT_CB_HEADWORD:
    case DICT_CB_IRRVERB:
    case DICT_CB_WORDHEAD:
    case DICT_CB_PLACENAME:
    case DICT_CB_WORDTAIL:
    case DICT_CB_PROVERB:
    case DICT_CB_PERSONNAME:
        g_wCBDict = dict;
        p = new CHANGBEIParser(dir, 12);
        break;
    case DICT_IDIOM:
        p = new IDIOMParser(dir, 16);
        break;
    default:
        break;
    }
    return p;
}
