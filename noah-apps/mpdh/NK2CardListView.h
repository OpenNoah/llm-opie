#ifndef NK2CARDLISTVIEW_H
#define NK2CARDLISTVIEW_H

#include <qlistview.h>
#include <qstringlist.h>
#include "pimrecord.h"
#include "cardtables.h"

class QHeader;
class QLabel;

// The list of the cards: name, the number chosen in the setup, picture and the number of
// the record (column 3, not shown).
class NK2CardListView : public QListView
{
    Q_OBJECT
public:
    NK2CardListView(QWidget *parent = 0, const char *name = 0);
    ~NK2CardListView();

    void NK2CardListShow(const QValueList<int> &list);
    static QStringList getCurRecordData(unsigned long id);

public slots:
    void NK2CardNewRecord();
    void NK2CardAmendCurRec();
    void NK2CardDelCurRec();
    void ToNK2CardScanRecord(QListViewItem *item);
    void NK2PimDelRecForFull();
    void clickCardScanRecord();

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
    void SaveCardRecord(long id, QValueList<PimRecordCell> &record);
    void showDBErrorMessage(long error);

    QHeader *m_header;
    QLabel *m_deleting;
#ifdef NOAH_HOST_PORT
    unsigned long m_deleteId;
#endif
};

#endif
