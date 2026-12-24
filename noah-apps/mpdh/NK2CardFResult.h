#ifndef NK2CARDFRESULT_H
#define NK2CARDFRESULT_H

#include <qvaluelist.h>
#include <nmqdialog.h>
#include "cardtables.h"

class QHBoxLayout;
class NK2CardListView;

// The cards that were found.
class NK2CardFResult : public NMQDialog
{
    Q_OBJECT
public:
    NK2CardFResult(const QValueList<int> &list, QWidget *parent = 0, const char *name = 0, bool modal = FALSE,
                   WFlags f = 0, bool hasTaskBar = TRUE);
    ~NK2CardFResult();

private slots:
    void slots_DataBaseChaged();

signals:
    void DataBaseChaged();

private:
    NK2CardListView *m_list;
    QHBoxLayout *m_layout;
};

#endif
