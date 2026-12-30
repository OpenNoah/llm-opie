/*
 * wmreviewlist.h: WMReviewList, the groups that are to be studied again. Title bar buttons: delete all, delete one.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef WMREVIEWLIST_H
#define WMREVIEWLIST_H

#include <nmqdialog.h>

class QListView;
class QListViewItem;
class WMWordRecite;
struct WMItem;

class WMReviewList : public NMQDialog
{
    Q_OBJECT
public:
    WMReviewList(QWidget *parent = 0, const char *name = 0);
    ~WMReviewList();
    void initReview();
    QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button button);
    int GetButtonIntervalWidth(WindowDecorationInterface::Button button);
    QString GetButtonTip(WindowDecorationInterface::Button button);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void paintEvent(QPaintEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

public slots:
    void procClicked(QListViewItem *item);
    void procDeleteAll();
    void procDelete();

private:
    WMWordRecite *m_recite;         /* +0xd4 */
    QListView *m_list;              /* +0xd8 */
    unsigned int m_num;             /* +0xdc */
    WMItem *m_items;                /* +0xe0 */
};

#endif
