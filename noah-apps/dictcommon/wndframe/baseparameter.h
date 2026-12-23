/*
 * baseparameter.h: BaseParameter, what one window hands to the next one
 * through WndController (28 bytes). Every AbstractWnd owns one.
 *
 * Reconstructed from the vendor binary; member names are ours.
 */
#ifndef BASEPARAMETER_H
#define BASEPARAMETER_H

#include <qstring.h>

class BaseParameter
{
public:
    BaseParameter(int id = 0, bool keep = FALSE, QString text = QString::null, int index = -1,
                  int start = -1, unsigned int flags = (unsigned int)-1, bool single = FALSE,
                  bool restored = FALSE, bool fromList = FALSE);
    BaseParameter(const BaseParameter *p);      /* not used */
    ~BaseParameter();
    void SetParameter(const BaseParameter *p);

    int m_id;                   /* +0x00 not used */
    bool m_bKeep;               /* +0x04 the window keeps its state (never set) */
    QString m_text;             /* +0x08 not used */
    unsigned int m_flags;       /* +0x0c not used */
    int m_index;                /* +0x10 the entry's index */
    int m_start;                /* +0x14 -1: nothing (NM_WND_MainEntry::ProcParameter) */
    bool m_bSingle;             /* +0x18 opened by a query message: closing the window ends
                                   the program when no other one is active */
    bool m_bRestored;           /* +0x19 the window comes back (see Activate) */
    bool m_bFromList;           /* +0x1a set by the word list */
};

#endif
