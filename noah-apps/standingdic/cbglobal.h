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

#endif
