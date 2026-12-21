/*
 * cbglobal.h: the state standingdic shares between its windows. Exported
 * by the vendor binary under these names; defined in cbentrywnd.cpp
 * (CHANGBEI_g_inputmethod in cbinputwnd.cpp; the entry object's static
 * initialiser constructs the two QStrings).
 */
#ifndef CBGLOBAL_H
#define CBGLOBAL_H

#include <qstring.h>
#include <dictquery.h>

extern QString CAPTIONNAME;                 /* the chosen list's name, the windows' caption */
extern int FLAG;
extern bool g_flag;
extern E_NM_DICTNAME g_CBDict;              /* the parser id passed to ParseFactory::Produce */
extern QString CHANGBEI_opiepath;           /* getenv("OPIEDIR") */
extern unsigned short CHANGBEI_g_inputmethod;   /* the input widget's input method */

/* PROVISIONAL until dictquery.h names them (requested): the parser ids
   passed to ParseFactory::Produce. CB_DICT_HEADWORD parses the word list
   headwords of every list; the others (in g_CBDict) the entries. */
#define CB_DICT_HEADWORD   ((E_NM_DICTNAME)12)
#define CB_DICT_IRRVERB    ((E_NM_DICTNAME)13)
#define CB_DICT_WORDHEAD   ((E_NM_DICTNAME)14)
#define CB_DICT_PLACENAME  ((E_NM_DICTNAME)15)
#define CB_DICT_WORDTAIL   ((E_NM_DICTNAME)16)
#define CB_DICT_PROVERB    ((E_NM_DICTNAME)17)
#define CB_DICT_PERSONNAME ((E_NM_DICTNAME)18)

#endif
