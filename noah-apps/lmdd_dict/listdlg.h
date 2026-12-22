/*
 * listdlg.h: LmddListDlg, the attribute list window of 朗文当代
 * (lmdd_dict): the entry's word roots, derived words, phrases, antonyms or
 * compared words (choosing one shows that entry), or its explanations
 * (choosing one shows the entry from that explanation on).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours. The type names LIST_STATE and tagLmddWord are in the
 * vendor's mangled names; the enumerator names are ours.
 */
#ifndef LISTDLG_H
#define LISTDLG_H

#include <nmqwidget.h>
#include "lmddglobal.h"

class QListBox;
class QListBoxItem;
struct tagLmddWord;

/* The entry window's footer buttons (0 and 1 open content windows, see
   CONTENT_STATE). */
enum LIST_STATE {
    LIST_LIJ = 0,                   /* 例句 (no list) */
    LIST_YONGF = 1,                 /* 用法 (no list) */
    LIST_CIG = 2,                   /* 词根 "Etyma" */
    LIST_PAIS = 3,                  /* 派生 "Derive" */
    LIST_PIANY = 4,                 /* 片语 "Phrase" */
    LIST_FANY = 5,                  /* 反义 "Antonym" */
    LIST_BIJ = 6,                   /* 比较 "Compare" */
    LIST_SHIY = 7                   /* 释义 "Explain" */
};

class LmddListDlg : public NMQWidget
{
    Q_OBJECT
public:
    LmddListDlg(LIST_STATE state, tagLmddWord *word, QWidget *parent = 0, const char *name = 0,
                WFlags f = 0, bool hasTaskBar = FALSE);
    ~LmddListDlg();

    int selected();
    void initializeUI();
    void initialize();

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void paintEvent(QPaintEvent *e);

private slots:
    void ItemClicked(QListBoxItem *item);

private:
    QListBox *m_pList;              /* +0xc8 */
    int m_selected;                 /* +0xcc the chosen entry index, or the
                                       explanation's line; -1: none */
    UINT32 m_wordIndex;             /* +0xd0 the entry the list is of */
    tagLmddWord *m_pBuf;            /* +0xd4 a copy of the entry (malloc) */
    LIST_STATE m_state;             /* +0xd8 */
};

#endif
