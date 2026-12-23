/*
 * wbglobal.h: the state newword shares between its windows (exported by the
 * vendor binary under these names), and the word book functions of
 * libDictEngine that dictengine.h does not declare.
 */
#ifndef WBGLOBAL_H
#define WBGLOBAL_H

#include <qstring.h>
#include <dictengine.h>

extern E_WB_Dict language;          /* the chosen word book: English or Chinese (wbentrywnd.cpp) */
extern QString WB_opiepath;         /* getenv("OPIEDIR") (wbentrywnd.cpp) */
extern int iMark;                   /* the group WBAddWnd renames, 0: add a new one (wbmainwnd.cpp) */
extern int id;                      /* the same if that group is the default one */
extern char buffer[WB_NAME_LEN];    /* the name of the group to rename */
extern char nameBuffer[WB_NAME_LEN];    /* the name of the opened group */

/* The GBK codec. */
#define GBK_CODEC QTextCodec::codecForName("gbk")

extern "C" {
int WBDefaultGroupCacel(E_WB_Dict dict);
int WBSetDefaultGroup(E_WB_Dict dict, const char *name);
int WBDeleteAGroup(E_WB_Dict dict, const char *name);
int WBRenameAGroup(E_WB_Dict dict, const char *oldName, const char *newName);
int WBDeleteWordFromGroup(E_WB_Dict dict, const char *group, tagWord *word);
int WBReadWordListFromGroup(E_WB_Dict dict, const char *group, unsigned short num, unsigned short *count,
                            tagWord *buf, unsigned short size);
}

/* Whether name, a line of the group list, is the default group def. The
   vendor compares the length of def only, so that "alphabet" counted as
   "alpha" (NOAH_HOST_PORT: a mark of the default group may follow, no more). */
#ifdef NOAH_HOST_PORT
bool wbIsDefault(const char *def, const char *name);
#else
#define wbIsDefault(def, name) (memcmp(def, name, strlen(def)) == 0)
#endif

#endif
