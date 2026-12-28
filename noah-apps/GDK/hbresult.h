// HBResult: the result window of the search in all packs (text or points of knowledge), and of a list of themes of the
// open pack. Ten themes a page. GDK's own version of the class in WikiHandPublic.
//
// Reconstructed from the GDK binary. Names of functions and statics are the vendor's (dynamic symbols); member and
// parameter names and the enum names ours.

#ifndef HBRESULT_H
#define HBRESULT_H

#include <qvaluelist.h>
#include "nk2window.h"
#include "nk2noh.h"
#include "gdkpublic.h"

class QFrame;
class QHBoxLayout;
class QIconView;
class NK2SkinButton;
class NK2SpinBox;
class WSTextBrowser;

#define GDK_MAX_PACKS 100

class HBResult : public NK2Window
{
    Q_OBJECT
public:
    enum E_ResultType {
        EIT_NORMAL = 0,     // text search
        EIT_SENIOR,         // search in the points of knowledge
        EIT_SAME            // a given list of themes of the open pack
    };

    // kinds: for EIT_SENIOR: [1..6]: search in the T_NOH_KP 0..5. packs: the packs, their files as the items' keys.
    HBResult(bool *kinds, QIconView *packs, E_ResultType type, const QString &keyword, QWidget *parent = 0,
             const char *name = 0);
    // items is copied.
    HBResult(E_ResultType type, tagFileItemStruct *items, ulong count, QWidget *parent = 0, const char *name = 0);
    ~HBResult();

    static void showWindow(bool *kinds, QIconView *packs, E_ResultType type, const QString &keyword,
                           QWidget *parent = 0, const char *name = 0);
    static void showWindow(tagFileItemStruct *items, ulong count, QWidget *parent = 0, const char *name = 0);

    void setResultList(tagFileItemStruct *items, ulong count);

private slots:
    void startSearch();
    void showSame();
    void procLinkClicked(const QString &link);
    void procPageFirst();
    void procPageUp();
    void procPageDown();
    void procPageLast();
    void procPageGoTo();
    void startShowPage();

protected:
    virtual void keyPressEvent(QKeyEvent *e);
    virtual void closeEvent(QCloseEvent *e);
    virtual void showEvent(QShowEvent *e);

private:
    void initUI();
    void initStatusBar();
    void showPageInfo(ulong page, ulong count);
    void showPage(ulong page);
    bool searchNormal();
    bool searchSenior();
    bool initEngine(const QString &file);
    // Unreferenced in the vendor binary.
    int resumeSearchResult(ulong index);
    // Joins the packs' results (result: malloc'ed).
    int GetResult(ulong count, tagFileItemStruct **results, tagFileItemStruct **result);
    // The next (at most) count of the joined results.
    int GetNextPageResult(ulong count, tagFileItemStruct **result);

    WSTextBrowser *m_textView;
    QIconView *m_packs;
    QString m_packFiles[GDK_MAX_PACKS];
    E_ResultType m_type;
    QString m_keyword;
    QString m_fileName;                 // never used
    tagFileItemStruct m_item;           // never used
    tagBookInfoStruct m_bookInfo;       // never used
    QString m_unused;
    QValueList<tagFileItemStruct> m_results;
    ulong m_pageCount;
    ulong m_curPage;
    ulong m_count;                      // the number of results found
    ulong m_searchFlag;                 // NK2_NOH_Search()'s, see resumeSearchResult()
    NK2SkinButton *m_btnFirst;
    NK2SkinButton *m_btnUp;
    NK2SkinButton *m_btnDown;
    NK2SkinButton *m_btnLast;
    NK2SkinButton *m_btnGoTo;
    NK2SpinBox *m_spinPage;
    ulong m_packCount;
    ulong m_ends[GDK_MAX_PACKS];        // where the pack's results end in the list
    int m_found[GDK_MAX_PACKS];         // the pack has results
    bool m_kinds[7];
    QFrame *m_statusBar;
    QHBoxLayout *m_statusLayout;
    tagFileItemStruct *m_items;         // EIT_SAME
    ulong m_itemCount;
    int m_dark;                         // a dark theme

    static HBResult *s_pWinList;
    static HBResult *s_pSameList;
};

#endif // HBRESULT_H
