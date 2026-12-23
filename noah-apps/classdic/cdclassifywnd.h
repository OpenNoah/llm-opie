/*
 * cdclassifywnd.h: CDClassifyWnd, the list of one category of classdic:
 * more categories or texts. Opens itself again for a category.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 236); names are ours.
 */
#ifndef CDCLASSIFYWND_H
#define CDCLASSIFYWND_H

#include <nmqwidget.h>
#include "cdglobal.h"
#include "clsfyengine.h"

class ListBox;
class QListBoxItem;

class CDClassifyWnd : public NMQWidget
{
    Q_OBJECT
public:
    CDClassifyWnd(unsigned int addr, QWidget *parent = 0, const char *name = 0, WFlags f = 0,
                  bool hasTaskBar = FALSE);
    ~CDClassifyWnd();

    void initList();

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void pressKeyOk();
    void procClassifyListClicked(QListBoxItem *item);

private:
    int m_unused1;                  /* +0xc8 never touched */
    int m_unused2;                  /* +0xcc set to 0, never read */
    ListBox *m_pList;               /* +0xd0 */
    int m_index;                    /* +0xd4 the item opened last */
    ClsfyInvty *m_pInvty;           /* +0xd8 the node's items */
    int m_unused3[2];               /* +0xdc never touched */
    unsigned int m_count;           /* +0xe4 items in the list */
    unsigned int m_addr;            /* +0xe8 the node */
};

#endif
