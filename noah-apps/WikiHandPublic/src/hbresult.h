// HBResult: the result windows of HandBookcase and WikipediaSearch (which defines
// WIKIPEDIASEARCH in its hbpublic.h). One class serves the search result list
// (paged, ten items a page), the advanced search results, the text view of a book file
// ("content": TTS, bookmark, txtview options and find in the title bar) and the list of
// files that mention a lemma. At most three are shown at a time (top, middle and bottom
// window; see hideShowWindow()).
//
// Reconstructed from the HandBookcase binary. Names of functions and statics are the
// vendor's (dynamic symbols); member and parameter names, the enum names other than
// EIT_NORMAL (a vendor log message) and the names of the unreferenced members are ours.

#ifndef HBRESULT_H
#define HBRESULT_H

#include <qvaluelist.h>
#include "nk2window.h"
#include "nk2noh.h"
#include "hbpublic.h"

class QFrame;
class QHBoxLayout;
class NK2SkinButton;
class NK2SpinBox;
class NK2TTS;
class WSTextBrowser;
class TranslateCanceler;

class HBResult : public NK2Window
{
    Q_OBJECT
public:
    enum E_ResultType {
        EIT_NORMAL = 0,     // keyword search
        EIT_SENIOR,         // advanced search (tagBookInfoStruct)
        EIT_CONTENT,        // the text of a file
        EIT_MENTION,        // the files that mention a lemma
        EIT_LIST            // a given result list (shown as EIT_NORMAL)
    };

    HBResult(E_ResultType type, const QString &keyword, QWidget *parent = 0,
             const char *name = 0);
    HBResult(E_ResultType type, const tagBookInfoStruct &info, QWidget *parent = 0,
             const char *name = 0);
    // A text window of item (unreferenced in HandBookcase).
    HBResult(E_ResultType type, tagFileItemStruct item, const QString &keyword,
             QWidget *parent = 0, const char *name = 0);
    ~HBResult();

    static void freeWindow();
    static void setFontSize(ulong size);
    static ulong getFontSize();
    static void setTextPosition(ulong pos);
    static void windowClosed(HBResult *w);
    static void hideShowWindow(HBResult *w);
    // Opens file item in txtview (the reader), with keyword highlighted. WikipediaSearch
    // and ChineseSearch: in a text window (EIT_CONTENT).
    static void showWindow(const QString &keyword, tagFileItemStruct item, QWidget *parent,
                           const char *name);
    static void showWindow(const tagBookInfoStruct &info, QWidget *parent = 0,
                           const char *name = 0);
    static void showWindow(E_ResultType type, const QString &keyword, QWidget *parent = 0,
                           const char *name = 0);
    // Opens the file named name: directly if found once, else a list.
    static void enterLemma(const QString &name, QWidget *parent = 0, const char *wname = 0);

    void setResultList(tagFileItemStruct *items, ulong count);

    // Shows another file in this window (unreferenced in HandBookcase).
    void change(tagFileItemStruct item, const QString &keyword);
    // The files that mention this one (unreferenced in HandBookcase).
    void procBtnLinkClicked();
    // Unreferenced in the vendor binary and empty (name ours).
    void reserved();

public slots:
    void showAndActive();
    void stopTTS();
    void stopTTS2();

private slots:
    void startSearch();
    void procTitleButtonClicked();
    void procLinkClicked(const QString &link);
    void procPageFirst();
    void procPageUp();
    void procPageDown();
    void procPageLast();
    void procPageGoTo();
    void startShowPage();
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            bool selected);
    void procTranslate();

protected:
    virtual bool event(QEvent *e);
    virtual void keyPressEvent(QKeyEvent *e);
    virtual void closeEvent(QCloseEvent *e);
    virtual void showEvent(QShowEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    void initStatusBar();
    void loadConfig();
    void changeTextViewFont();
    void disableTitleButtons();
    void enableTitleButtons();
    void showPageInfo(ulong page, ulong count);
    void showPage(ulong page);
    bool searchNormal();
    bool searchSenior();
    int searchIndex();
    int resumeSearchResult(ulong index);
    void disposeString(QString &str);
    void procAddBookmark();
    void procTTS();
    void procBtnFindClicked();
public:
    void runTTS();      // the TTS thread's body

private:
// an enum here, a macro there: that way both programs come out as the vendor's
#ifdef WIKIPEDIASEARCH
    enum { TITLE_BUTTONS = 5 };         // TTS, save, option, link, search (EIT_CONTENT)
#else
#define TITLE_BUTTONS 4         // TTS, bookmark, option, search (EIT_CONTENT)
#endif
    NK2SkinButton *m_titleButtons[TITLE_BUTTONS];
    WSTextBrowser *m_textView;
    E_ResultType m_type;
    QString m_keyword;
    QString m_fileName;                 // EIT_CONTENT: the file's name (the caption)
    tagFileItemStruct m_item;           // EIT_CONTENT: the file
    tagBookInfoStruct m_bookInfo;       // EIT_SENIOR
    NK2TTS *m_tts;                      // EIT_CONTENT
    QString m_findText;                 // the last text found (initially the first keyword)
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
    QFrame *m_statusBar;
    QHBoxLayout *m_statusLayout;
    void *m_reserved[2];                // never used
    TranslateCanceler *m_canceler;
    QString m_translateWord;
    bool m_busy;                        // a title button is being handled

    static HBResult *s_pWinList;
    static HBResult *s_pWinText;
    static HBResult *s_pWinMention;
    static HBResult *s_pTopWindow;
    static HBResult *s_pMidWindow;
    static HBResult *s_pBottomWindow;
    static int s_parentInputMethodHint;
    static ulong s_dwTextPosition;
    static ulong s_dwCurFontSize;
};

#endif // HBRESULT_H
