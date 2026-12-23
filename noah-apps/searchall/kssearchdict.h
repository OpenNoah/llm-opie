/*
 * kssearchdict.h: KSSearchDict, the result window (536 bytes): the list of
 * the matches on top, with the attributes of the 诺亚词霸 entry beside it if
 * there is one, and the text of the selected one below.
 */
#ifndef KSSEARCHDICT_H
#define KSSEARCHDICT_H

#include <qlist.h>
#include <qmap.h>
#include <nmqwidget.h>
#include "ksglobal.h"

class QListBox;
class QListBoxItem;
class QListView;
class QListViewItem;
class NMQTextView;
class CBDisplay;
class CBDisplayExam;

/* A match in a file of the multi-language dictionary (0x20c bytes). */
struct tagKSDictPathList {
    int dict;                               /* +0x000 DICT_MULTINATIONAL */
    unsigned int language;                  /* +0x004 Mul_GetDictID: MUL_* */
    unsigned int index;                     /* +0x008 */
    char path[256];                         /* +0x00c */
    char word[256];                         /* +0x10c as in the file */
} __attribute__((packed));

/* What the result window shows (ProcAddWidget, m_mode). */
enum {
    KS_SHOW_LIST = 0,                       /* the matches */
    KS_SHOW_ATTRS = 1,                      /* the attributes; not used */
    KS_SHOW_BOTH = 2
};

class KSSearchDict : public NMQWidget
{
    Q_OBJECT
public:
    KSSearchDict(QWidget *parent = 0, const char *name = 0, WFlags f = 0,
                 bool hasTaskBar = FALSE);
    ~KSSearchDict();

    void init();                            /* searches */
    void addDict();                         /* fills the list */
    void SearchInOtherDict();               /* the *.lan files */
    void SavePathToDictList(char *path);    /* the word's entries of one */
    QString GetDataByPath(char *path, unsigned int index);
    void displayWordList();
    void getDataAndDsp();
    QString getDictName(short i);
    QString getMulLangDictName(unsigned int language);
    void OverAgainConnect();

public slots:
    void procSelected(int i);
    void procSelectionChanged(QListViewItem *item);
    void procClicked(QListViewItem *item);
    bool isExtendExist() const;
    void ProcAddWidget(int mode);
    void procCBSelected(int i);
    void procCBPressed(QListBoxItem *item);
    void procCBSelectionChanged(QListBoxItem *item);
    QString parseExamString(const QString text);

protected:
    virtual bool event(QEvent *e);
    virtual void closeEvent(QCloseEvent *e);
    virtual void paintEvent(QPaintEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private:
    QList<tagKSDictPathList> m_paths;       /* +0x0c8 */
    char m_dir[256];                        /* +0x0e8 */
    int m_unused[2];                        /* +0x1e8 not used */
    QListView *m_list;                      /* +0x1f0 column 0: 100 + the row */
    NMQTextView *m_view;                    /* +0x1f4 */
    QMap<int, int> m_attrs;                 /* +0x1f8 row of m_attrList: attribute */
    bool m_extend;                          /* +0x1fc 诺亚词霸 has the word */
    int m_attrRow;                          /* +0x200 */
    QListBox *m_attrList;                   /* +0x204 */
    CBDisplayExam *m_examWnd;               /* +0x208 */
    CBDisplay *m_displayWnd;                /* +0x20c */
    int m_attrCount;                        /* +0x210 */
    int m_mode;                             /* +0x214 KS_SHOW_* */
#ifdef NOAH_HOST_RESIZE
    class NoahPage *m_page;
#endif
};

#endif
