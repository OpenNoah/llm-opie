#include "msscoredlg.h"
#include "msbutton.h"
#include <qlabel.h>
#include <iostream>

MSScoreDlg::MSScoreDlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    m_iScore = 0;
    m_iMaxScore = 0;
    m_iMinScore = 0;
    if (parent)
        setFont(parent->font());
    m_pScoreDecBtn = new MSButton(this);
    m_pScoreDecBtn->setText(tr("-"));
    m_pScoreDecBtn->setFixedSize(20, 20);
    m_pScoreAddBtn = new MSButton(this);
    m_pScoreAddBtn->setText(tr("+"));
    m_pScoreAddBtn->setFixedSize(20, 20);
    m_pScoreLabel = new QLabel("0", this);
    m_pScoreLabel->setFixedSize(60, 20);
    m_pScoreLabel->setAlignment(AlignCenter);
    m_pTextLabel = new QLabel(this);
    m_pTextLabel->setTextFormat(AutoText);
    m_pOkBtn = new MSButton(this);
    m_pOkBtn->setFixedSize(30, 20);
    m_pOkBtn->setText(tr("确定"));
    connect(m_pScoreDecBtn, SIGNAL(clicked()), this, SLOT(scoreDecBtnClicked()));
    connect(m_pScoreAddBtn, SIGNAL(clicked()), this, SLOT(scoreAddBtnClicked()));
    connect(m_pOkBtn, SIGNAL(clicked()), this, SLOT(onOK()));
}

void MSScoreDlg::scoreDecBtnClicked()
{
    if (m_iScore > m_iMinScore) {
        m_iScore--;
        m_pScoreLabel->setText(QString::number(m_iScore));
    }
}

void MSScoreDlg::scoreAddBtnClicked()
{
    if (m_iScore < m_iMaxScore) {
        m_iScore++;
        m_pScoreLabel->setText(QString::number(m_iScore));
    }
}

void MSScoreDlg::Extend(int width, int height)
{
    setFixedSize(width, height);
    m_pTextLabel->setFixedSize(width, 40);
    m_pTextLabel->move(0, 0);
    m_pTextLabel->show();
    m_pScoreLabel->move((width - m_pScoreLabel->width()) / 2, m_pTextLabel->height());
    m_pScoreLabel->show();
    m_pScoreDecBtn->move(m_pScoreLabel->x() - m_pScoreDecBtn->width() - 20, m_pScoreLabel->y());
    m_pScoreDecBtn->show();
    m_pScoreAddBtn->move(m_pScoreLabel->x() + m_pScoreLabel->width() + 20, m_pScoreLabel->y());
    m_pScoreAddBtn->show();
    m_pOkBtn->move((width - m_pOkBtn->width()) / 2, m_pScoreDecBtn->y() + 30);
    m_pOkBtn->show();
}

MSScoreDlg::~MSScoreDlg()
{
}

void MSScoreDlg::onOK()
{
    accept();
}
