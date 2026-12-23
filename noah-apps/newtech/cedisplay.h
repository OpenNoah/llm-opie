/*
 * cedisplay.h: NTCEDisplay, the Chinese->English entry window of newtech:
 * the headword on top and its English equivalents below, each opening
 * its English->Chinese entry (NTDisplay); title buttons for the next and
 * previous entry, zoom and the word book.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 360); names are ours.
 */
#ifndef CEDISPLAY_H
#define CEDISPLAY_H

#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "ntglobal.h"

class QListBoxItem;
class NTDisplay;
class NTListBox;

class NTCEDisplay : public NMQWidget
{
    Q_OBJECT
public:
    NTCEDisplay(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~NTCEDisplay();

    void display();
    void initData();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void procSave();
    void procPrev();
    void procNext();
    void procZoom();
    void procPressed(QListBoxItem *item);

private:
    NTDisplay *m_pDisplay;          /* +0xc8 a new one per opened entry, never deleted (vendor) */
    NTListBox *m_pList;             /* +0xcc the English equivalents */
    NMQTextView *m_pHead;           /* +0xd0 the headword */
    unsigned int m_index;           /* +0xd4 the entry */
    unsigned short m_fontSize;      /* +0xd8 12, 16 or 24 */
    short m_row;                    /* +0xda the selected equivalent */
    unsigned short m_count;         /* +0xdc the number of equivalents, never read (vendor) */
    /* the entry record (NTCEGetWordContentByIndex, 0x86 bytes): */
    char m_headword[129];           /* +0xde GBK */
    unsigned char m_attrCount;      /* +0x15f the number of equivalents */
    int m_attrAddr;                 /* +0x160 where they are (NTCEGetAttrIndex); not long: part of the record */
    NMWndFooter *m_pFooter;         /* +0x164 */
};

#endif
