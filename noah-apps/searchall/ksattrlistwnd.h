/*
 * ksattrlistwnd.h: KSAttrListWnd, the list of the phrases, synonyms or
 * antonyms found (216 bytes); a click opens the entry in KSAttributeWnd.
 */
#ifndef KSATTRLISTWND_H
#define KSATTRLISTWND_H

#include <qmap.h>
#include <nmqwidget.h>
#include "ksglobal.h"
#include "lmddengine.h"

class QListView;
class QListViewItem;
class KSAttributeWnd;

/* Attributes of 新英汉's entries (GetOffsetFrmNewNEC, GetListDataFrmNewNEC);
   the numbers are KSKind's. */
enum { NEC_ATTR_PHRASE = 2, NEC_ATTR_SYNONYM = 3, NEC_ATTR_ANTONYM = 4 };

class KSAttrListWnd : public NMQWidget
{
    Q_OBJECT
public:
    KSAttrListWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0,
                  bool hasTaskBar = FALSE);
    ~KSAttrListWnd();

    void init();                            /* searches */

    /* The address of an attribute of entry index; 0: it has none. */
    unsigned int GetOffsetFrmNewNEC(unsigned int index, unsigned int attr);
    /* Append to the list. */
    void GetListDataFrmNewNEC(unsigned int addr, unsigned int attr);
    void GetPhraseDataFrmLangWen(tagLmddWord *entry);
    void GetReveDataFrmLangWen(tagLmddWord *entry);
    void GetListSynoDataFrmXH();
    void GetListReveDataFrmXH();

public slots:
    void procSearchByPhrase();
    void procSearchBySame();
    void procSearchByReverse();
    void procClicked(QListViewItem *item);
    void procSelectionChanged(QListViewItem *item);

protected:
    virtual bool event(QEvent *e);
    virtual void closeEvent(QCloseEvent *e);
    virtual void paintEvent(QPaintEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

public:
    KSAttributeWnd *m_attributeWnd;         /* +0xc8 set by KSMainWindow */
private:
    QListView *m_list;                      /* +0xcc column 0: 100 + the key in m_items */
    QMap<int, tagIndexMode *> *m_items;     /* +0xd0 */
    unsigned int m_count;                            /* +0xd4 */
};

#endif
