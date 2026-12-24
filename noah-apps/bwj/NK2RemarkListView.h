#ifndef NK2REMARKLISTVIEW_H
#define NK2REMARKLISTVIEW_H

#include <qlistview.h>
#include <qstringlist.h>
#include "pimrecord.h"

class QLabel;

// The list of the notes: date, subject and (hidden column 2) number of the record.
class NK2RemarkListView : public QListView
{
    Q_OBJECT
public:
    NK2RemarkListView(QWidget *parent = 0, const char *name = 0);
    ~NK2RemarkListView();

    void NK2RemarkListShow(const QValueList<int> &list);
    static QStringList getCurRecordData(unsigned long id);

public slots:
    void NK2RemarkNewRecord();
    void NK2RemarkAmendCurRec();
    void NK2RemarkDelCurRec();
    void NK2RemarkScanRec(QListViewItem *item);
    void NK2PimDelRecForFull();

private slots:
    void DealWithScanRecKey(int key);

signals:
    void DataBaseChaged();

protected:
    void resizeEvent(QResizeEvent *e);

private:
    void showOneRecordTitle(unsigned long id);
    QValueList<PimRecordCell> initRecordData();
    QValueList<PimRecordCell> ReadRecordData(unsigned long id);
    void SaveRemarkRecord(long id, QValueList<PimRecordCell> &record);
    void showDBErrorMessage(long error);

    QLabel *m_deleting;
#ifdef NOAH_HOST_PORT
    unsigned long m_deleteId;
#endif
};

#endif
