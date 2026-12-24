#include <qlayout.h>
#include "NK2Card.h"
#include "NK2CardFResult.h"
#include "NK2CardListView.h"

NK2CardFResult::NK2CardFResult(const QValueList<int> &list, QWidget *parent, const char *name, bool modal, WFlags f,
                               bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    qt_vendor_reserved = TRUE;
    setName("NK2CardFResult");
    m_list = new NK2CardListView(this);
    m_list->move(0, 0);
    m_layout = new QHBoxLayout(this, 0, 0, "ListViewLayout");
    m_layout->addWidget(m_list);
    m_list->NK2CardListShow(list);
    m_list->setFocus();
    m_list->setCurrentItem(m_list->firstChild());
    connect(m_list, SIGNAL(DataBaseChaged()), this, SLOT(slots_DataBaseChaged()));
}

NK2CardFResult::~NK2CardFResult()
{
}

void NK2CardFResult::slots_DataBaseChaged()
{
    close();
    emit DataBaseChaged();
}
