/*
 * refertodialog.h: XHSYReferToDialog, the list window of modernchi
 * (现代汉语) for an entry's see-also, synonym and antonym lists; choosing a
 * word shows its entry in the entry window (the dialog's parent).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 252); names are ours.
 */
#ifndef REFERTODIALOG_H
#define REFERTODIALOG_H

#include <nmqwidget.h>
#include "xhsyglobal.h"
#include "xhsyengine.h"
#include "xhparser.h"

class QListBox;
class QListBoxItem;

/* The list shown (the vendor's spelling). */
enum E_RERFER_WINDOW_ID {
    REFER_SEEALSO = 0, REFER_SYNONYM = 1, REFER_ANTONYM = 2     /* names ours */
};

class XHSYReferToDialog : public NMQWidget
{
    Q_OBJECT
public:
    /* imageIndex: the see-also entry of a clicked image (0-based), or -1
       for the whole list. */
    XHSYReferToDialog(int imageIndex, QWidget *parent = 0, char *name = 0, WFlags f = 0,
                      bool hasTaskBar = FALSE);
    ~XHSYReferToDialog();

    void displayWidget(int num, int addr, E_RERFER_WINDOW_ID id);
    void display(E_RERFER_WINDOW_ID id);
    void procReturnPress();

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

private slots:
    void procSelected(QListBoxItem *item);

signals:
    void clicked(INT32 index);

private:
    XHSYParser *m_pParser;          /* +0xc8 */
    QListBox *m_pList;              /* +0xcc */
    QString m_unused;               /* +0xd0 never used (vendor) */
    int m_seeAddr;                  /* +0xd4 */
    int m_index;                    /* +0xd8 the entry index of the chosen word */
    int m_imageIndex;               /* +0xdc */
    int m_synoNum;                  /* +0xe0 */
    int m_synoAddr;                 /* +0xe4 */
    int m_synoIndex;                /* +0xe8 */
    int m_reveNum;                  /* +0xec */
    int m_reveAddr;                 /* +0xf0 */
    int m_reveIndex;                /* +0xf4 */
    unsigned int m_seeNum;          /* +0xf8 */
};

#endif
