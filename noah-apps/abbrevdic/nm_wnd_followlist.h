/*
 * nm_wnd_followlist.h: NM_WND_FollowList, abbrevdic's word list: the input
 * line, eight headwords and a preview of the selected entry. With a * or ?
 * in the input the list shows the matches of the pattern.
 *
 * Reconstructed from the vendor binary (216 bytes); names of members and of
 * the private struct are ours.
 */
#ifndef NM_WND_FOLLOWLIST_H
#define NM_WND_FOLLOWLIST_H

#include "abstractwnd.h"

class QListBoxItem;
struct FollowListPrivate;

class NM_WND_FollowList : public AbstractWnd
{
    Q_OBJECT
public:
    NM_WND_FollowList(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~NM_WND_FollowList();
    virtual T_WndFlag Flag() const;
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);

protected:
    virtual int InitConstructData();
    virtual int FreeConstructData();
    virtual int InitActivateData();
    virtual int FreeActivateData();
    bool event(QEvent *e);

private:
    void showPreview();
    void showFollowWords(int index);
    void showDetail();
    void addToHistory();
    void searchAll();
    void updateSearchMode();
    void doNormalSearch(const QString &text);
    void doFuzzySearch(const QString &text);
    void fuzzySearchScroll(int value);
    void fuzzySearchForewardPage();     /* sic */
    void fuzzySearchBackwardPage();
    void fuzzySearchForewardOne();
    void fuzzySearchBackwardOne();

private slots:
    void procInputChanged(const QString &text);
    void procListHighlightChanged(QListBoxItem *item);
    void procListboxClicked(QListBoxItem *item);
    void procScrollBarValueChanged(int value);
    void ListPrevItem();
    void ListNextItem();
    void launchHistory();
    void launchWordbook();
    void procNotFound();

private:
    FollowListPrivate *d;               /* +0xd4 */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
