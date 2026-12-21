/*
 * newword.h: libDictQueryClient's "save to word book" dialog (newword),
 * which DictQueryClient::AddWordToNewWord opens. The word book API it uses
 * (WB*, E_WB_Dict, tagWord) is libDictEngine's, declared in dictengine.h.
 * The library ships without a header: the class follows its symbols,
 * vtable and code, the parameter, member and enumerator names are ours.
 */
#ifndef NEWWORD_H
#define NEWWORD_H

#include <nmqdialog.h>
#include "dictquery.h"
#include "../libDictEngine/dictengine.h"

class QListBox;
class QListBoxItem;

/* $OPIEDIR, read when the library is loaded. */
extern QString WB_opiepath;

/* 236 bytes. */
class newword : public NMQDialog
{
    Q_OBJECT
public:
    newword(QWidget *parent = 0, const char *name = 0, WFlags fl = 0);
    ~newword();
    void initTitleList(E_WB_Dict dict, tagWord word);

protected:
    void closeEvent(QCloseEvent *e);
    bool event(QEvent *e);

protected slots:
    void procTitleListClicked(QListBoxItem *item);

private:
    QListBox *m_list;           /* +0xd4 the word book's groups */
    int m_current;              /* +0xd8 the group last saved to (written, never read) */
    UINT16 m_groupNum;          /* +0xdc */
    E_WB_Dict m_dict;           /* +0xe0 */
    tagWord m_word;             /* +0xe4 */
};

#endif
