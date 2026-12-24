#include <qlayout.h>
#include "NK2RemarkFResult.h"
#include "NK2RemarkListView.h"

NK2RemarkFResult::NK2RemarkFResult(const QValueList<int> &list, QWidget *parent, const char *name, bool modal,
                                   WFlags f)
    : NMQDialog(parent, name, modal, f, TRUE)
{
    clearWFlags(WStyle_Minimize);
    qt_vendor_reserved = TRUE;
    setName("NK2RemarkFResult");
    m_list = new NK2RemarkListView(this);
    m_list->move(0, 0);
    m_layout = new QHBoxLayout(this, 0, 0, "ListViewLayout");
    m_layout->addWidget(m_list);
    m_list->NK2RemarkListShow(list);
    m_list->setFocus();
    m_list->setCurrentItem(m_list->firstChild());
    connect(m_list, SIGNAL(DataBaseChaged()), this, SLOT(slots_DataBaseChaged()));
}

NK2RemarkFResult::~NK2RemarkFResult()
{
}

void NK2RemarkFResult::slots_DataBaseChaged()
{
    emit DataBaseChaged();
    close();
}
