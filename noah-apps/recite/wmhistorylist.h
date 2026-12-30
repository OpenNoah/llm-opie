/*
 * wmhistorylist.h: WMHistoryList, the groups that were studied. Title bar buttons: delete all, delete one.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef WMHISTORYLIST_H
#define WMHISTORYLIST_H

#include <nmqdialog.h>

class QListView;
class QListViewItem;
class WMWordRecite;
struct WMItem;

class WMHistoryList : public NMQDialog
{
    Q_OBJECT
public:
    WMHistoryList(QWidget *parent = 0, const char *name = 0);
    ~WMHistoryList();
    void initHistory();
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
