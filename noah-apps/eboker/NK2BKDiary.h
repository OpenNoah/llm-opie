#ifndef NK2BKDIARY_H
#define NK2BKDIARY_H

#include <qwidget.h>
#include "NK2BKDefine.h"
#include "pimrecord.h"

class QHBoxLayout;
class QHeader;
class QLabel;
class QListView;
class QListViewItem;
class QVBoxLayout;
class NKBButton;

// 日志: the list of all pages of the diary.
class NK2BKDiary : public QWidget
{
    Q_OBJECT
public:
    NK2BKDiary(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NK2BKDiary();

    static QValueList<int> getRecordNoList();
    static QStringList getCurRecordData(unsigned long id);
    static QValueList<PimRecordCell> ReadRecordData(unsigned long id);

signals:
    void DataBaseChaged();

public slots:
    void listAllRecord();
    void NK2PimDelRecForFull();

private slots:
    void toNK2BoKeNewRecord();
    void toNK2BoKeScanRecord(QListViewItem *item);
    void toNK2BoKeDealWithRecord(QListViewItem *item, const QPoint &pos, int column);
    void to_DelRecord(QListViewItem *item);

protected:
    void resizeEvent(QResizeEvent *e);

private:
    void creatChildWidget();
    void NK2BoKeListShow(const QValueList<int> &list);
    void showOneRecordTitle(unsigned long id);
    void NK2BoKeAmendRecord(QListViewItem *item);
    void NK2DelRecord(QListViewItem *item);
    void showDBErrorMessage(long error);

    QLabel *m_title;
    NKBButton *m_writeBtn;
    QListView *m_list;
    QHBoxLayout *m_titleLayout;
    QVBoxLayout *m_layout;
    QHeader *m_header;
    QLabel *m_deleting;
    QListViewItem *m_delItem;
#ifdef NOAH_HOST_PORT
    unsigned long m_deleteId;
#endif
};

#endif
