#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include "NK2BKSelEmotion.h"
#include "NK2SelEmotion.h"

NK2BKSelEmotion::NK2BKSelEmotion(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f, TRUE)
{
    setCaption(tr("插入表情"));
    clearWFlags(WStyle_Minimize);
    qt_vendor_reserved = TRUE;
    m_pages = 2;
    m_curPage = 1;
    m_table = new NK2SelEmotion(this);
    m_table->verticalScrollBar()->setLineStep(168);
    m_bar = new QWidget(this);
    m_bar->setFixedHeight(19);
    m_bar->setFont(QFont("times", 12));
    m_page = new QLabel(m_bar);
    m_page->setText(QString("%1/%2").arg(m_curPage).arg(m_pages));
    m_backBtn = new QPushButton(tr("上页"), m_bar);
    m_nextBtn = new QPushButton(tr("下页"), m_bar);
    m_backBtn->setFlat(TRUE);
    m_nextBtn->setFlat(TRUE);
    m_barLayout = new QHBoxLayout(m_bar);
    m_barLayout->setAlignment(AlignRight);
    m_barLayout->addWidget(m_page);
    m_barLayout->addSpacing(70);
    m_barLayout->addWidget(m_backBtn);
    m_barLayout->addWidget(m_nextBtn);
    m_layout = new QVBoxLayout(this, 3, 0);
    m_layout->addWidget(m_table);
    m_layout->addWidget(m_bar);
    QPalette pal;
    pal.setColor(QColorGroup::Button, white);
    m_backBtn->setPalette(pal);
    m_nextBtn->setPalette(pal);
    connect(m_table, SIGNAL(selected(const QString &)), this, SLOT(to_selected(const QString &)));
    connect(m_backBtn, SIGNAL(clicked()), this, SLOT(toBackPg()));
    connect(m_nextBtn, SIGNAL(clicked()), this, SLOT(toNextPg()));
}

void NK2BKSelEmotion::toBackPg()
{
    if (m_curPage > 1) {
        m_table->verticalScrollBar()->setValue(0);
        m_curPage--;
        m_page->setText(QString("%1/%2").arg(m_curPage).arg(m_pages));
    }
}

void NK2BKSelEmotion::toNextPg()
{
    if (m_curPage < m_pages) {
        m_table->verticalScrollBar()->setValue(168);
        m_curPage++;
        m_page->setText(QString("%1/%2").arg(m_curPage).arg(m_pages));
    }
}

NK2BKSelEmotion::~NK2BKSelEmotion()
{
}

void NK2BKSelEmotion::to_selected(const QString &file)
{
    emit selected(file);
    close();
}
