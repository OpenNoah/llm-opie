/*
 * nmcommondefs.h: libNMCommonWidget's shared enums and the picture lookup.
 * Private to the library (the apps use nmcommonwidget.h). The enum type
 * names follow the library's symbols; the enumerator names are ours.
 */
#ifndef NMCOMMONDEFS_H
#define NMCOMMONDEFS_H

#include <qstring.h>

/* $OPIEDIR + name (dictqembed.cpp). */
QString Dict_qembed_findData(const char *name);

/* Icon button ids: rows of the picture table in nmbuttonpics_p.h. */
enum E_ButtonFlag {
    BTN_SYNC = 0, BTN_EXAMPLE, BTN_USAGE, BTN_PHRASE, BTN_SENTENCE, BTN_DERIVATIVE,
    BTN_WORDROOT, BTN_CLASSIFICATION, BTN_EXTEND, BTN_PHONETIC, BTN_BILINGUAL, BTN_SEEALSO,
    BTN_PICTURE, BTN_BIGFONT, BTN_COMPOUND, BTN_SYNONYM, BTN_ANTONYM, BTN_DISCRIMINATION,
    BTN_WORDBUILDING, BTN_CHINESE, BTN_ENGLISH, BTN_COMPARE, BTN_EXPLANATION, BTN_IDIOM,
    BTN_NONE                    /* 24: picName falls back to row 0 */
};

/* Icon button picture states: columns of the picture table. */
enum E_ButtonClickState {
    BTN_PRESSED = 0,            /* normal picture */
    BTN_RELEASED = 1,           /* _clk picture */
    BTN_DISABLED = 2,           /* _gry picture */
    BTN_STATE_NONE = 3          /* picName falls back to [0][0] */
};

/* NMMainfunWidget ids (4 items). */
enum E_MainfunFlag {
    MAINFUN_NEWWORD, MAINFUN_HISTORY, MAINFUN_SETTING, MAINFUN_ABOUT, MAINFUN_NONE
};

/* NMMainNewwordWidget ids (2 items). */
enum E_MainNewwordFlag {
    MAINNEWWORD_FIRST, MAINNEWWORD_SECOND, MAINNEWWORD_NONE
};

/* NMFollowList::setWidget placement: left or right of the scroll bar. */
enum E_FollowlistLayoutFlag {
    FOLLOWLIST_LEFT, FOLLOWLIST_RIGHT
};

#endif
