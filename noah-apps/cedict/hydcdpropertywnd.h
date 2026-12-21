/*
 * hydcdpropertywnd.h: HYDCDPropertyWnd, the "see also" list of an entry:
 * tapping a headword shows that entry in the parent HYDCDDetailWnd.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 220); names are ours.
 */
#ifndef HYDCDPROPERTYWND_H
#define HYDCDPROPERTYWND_H

#include <nmqwidget.h>

class QListBox;
class QListBoxItem;
class LmceParser;

class HYDCDPropertyWnd : public NMQWidget
{
    Q_OBJECT
public:
    HYDCDPropertyWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~HYDCDPropertyWnd();
    void initWordList();

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

protected slots:
    void procWordListClicked(QListBoxItem *item);

public:
    QListBox *m_pList;              /* +0xc8 */
    int m_index;                    /* +0xcc */
    short m_fontSize;               /* +0xd0 */
    LmceParser *m_pParser;          /* +0xd4 */
    unsigned char *m_pSeeAlso;      /* +0xd8 count byte + unaligned entry indexes */
};

#endif
