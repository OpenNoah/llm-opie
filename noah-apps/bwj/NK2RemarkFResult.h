#ifndef NK2REMARKFRESULT_H
#define NK2REMARKFRESULT_H

#include <qvaluelist.h>
#include <nmqdialog.h>

class QHBoxLayout;
class NK2RemarkListView;

// The notes that were found.
class NK2RemarkFResult : public NMQDialog
{
    Q_OBJECT
public:
    NK2RemarkFResult(const QValueList<int> &list, QWidget *parent = 0, const char *name = 0, bool modal = FALSE,
                     WFlags f = 0);
    ~NK2RemarkFResult();

private slots:
    void slots_DataBaseChaged();

signals:
    void DataBaseChaged();

private:
    NK2RemarkListView *m_list;
    QHBoxLayout *m_layout;
};

#endif
