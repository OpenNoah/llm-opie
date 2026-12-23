/*
 * cdentrywnd.h: CDEntryWnd, the main window of 分类百科 (classdic): the
 * list of the top categories.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 232); names are ours.
 */
#ifndef CDENTRYWND_H
#define CDENTRYWND_H

#include <nmqwidget.h>
#include "cdglobal.h"
#include "clsfyengine.h"

class ListBox;
class QListBoxItem;

class CDEntryWnd : public NMQWidget
{
    Q_OBJECT
public:
    CDEntryWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CDEntryWnd();

    void initList();

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void pressKeyOk();
    void pressKeyReturn();
    void procDictListClicked(QListBoxItem *item);

private:
    ListBox *m_pList;               /* +0xc8 */
    unsigned int m_count;           /* +0xcc items in the list */
    unsigned int m_addr;            /* +0xd0 the root node (0) */
    int m_index;                    /* +0xd4 the item opened last */
    int m_unused[3];                /* +0xd8 never touched */
    ClsfyInvty *m_pInvty;           /* +0xe4 the root node's items */
};

#endif
