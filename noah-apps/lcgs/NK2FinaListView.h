#ifndef NK2FINALISTVIEW_H
#define NK2FINALISTVIEW_H

#include <qlistview.h>
#include <qstringlist.h>
#include "pimrecord.h"

class QHeader;
class QLabel;

// The list of the records: date, kind, sum, the sum once more for the sorting (hidden
// column 3) and the number of the record (hidden column 4).
class NK2FinaListView : public QListView
{
    Q_OBJECT
public:
    NK2FinaListView(QWidget *parent = 0, const char *name = 0);
    ~NK2FinaListView();

    void NK2FinaListShow(const QValueList<int> list);
    static QStringList getCurRecordData(unsigned long id);

public slots:
    void NK2FinaNewRecord();
    void NK2FinaAmendCurRec();
    void NK2FinaDelCurRec();
    void NK2FinaScanRec(QListViewItem *item);
    void NK2PimDelRecForFull();

private slots:
    void DealWithScanRecKey(int key);
    void toSort(int section);

signals:
    void DataBaseChaged();

protected:
    void resizeEvent(QResizeEvent *e);

private:
    void showOneRecordTitle(unsigned long id);
    QValueList<PimRecordCell> initRecordData();
    QValueList<PimRecordCell> ReadRecordData(unsigned long id);
    void SaveFinaRecord(long id, QValueList<PimRecordCell> &record);
    void showDBErrorMessage(long error);

    QString formatSumStringForSort(QString sum);

    QHeader *m_header;
    bool m_ascending;
    QLabel *m_deleting;
#ifdef NOAH_HOST_PORT
    unsigned long m_deleteId;
#endif
};

#endif
