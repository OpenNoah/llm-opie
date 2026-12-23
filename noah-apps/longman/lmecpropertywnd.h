/*
 * lmecpropertywnd.h: LmecPropertyWnd, the list window of an entry's related
 * words (derivatives, phrases, compare, synonyms, see also).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 224); names are ours.
 */
#ifndef LMECPROPERTYWND_H
#define LMECPROPERTYWND_H

#include <nmqwidget.h>
#include "nmgui.h"
#include "lmecfont.h"

class QListBox;
class QListBoxItem;

/* A word list of the data file (unaligned; the engine copies it). */
struct LmecAttr
{
    unsigned char count;
    unsigned int entry[64];         /* entry indexes */
} __attribute__((packed));          /* 257 bytes */

class LmecPropertyWnd : public NMQWidget
{
    Q_OBJECT
public:
    /* offset: of the attribute in its part (iFlag tells which) */
    LmecPropertyWnd(unsigned int offset, QWidget *parent = 0, const char *name = 0, WFlags f = 0,
                    bool hasTaskBar = FALSE);
    ~LmecPropertyWnd();
    void initWordList();

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

protected slots:
    void procWordListClicked(QListBoxItem *item);

public:
    QListBox *m_pList;              /* +0xc8 */
    unsigned int m_group;           /* +0xcc the group to show when not m_bAll */
    int m_i0d0;                     /* +0xd0 never used */
    bool m_bAll;                    /* +0xd4 all groups of the attribute */
    LmecAttr *m_pAttr;              /* +0xd8 */
    unsigned int m_offset;          /* +0xdc */
};

#endif
