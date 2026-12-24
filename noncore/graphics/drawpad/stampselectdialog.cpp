#include "stampselectdialog.h"

#include "qembed.h"

#include <qlayout.h>
#include <qpainter.h>
#include <qpushbutton.h>

const char* nameArray[] = {
    "stamp_01", "stamp_02", "stamp_03", "stamp_04", "stamp_05", "stamp_06",
    "stamp_07", "stamp_08", "stamp_09", "stamp_10", "stamp_11", "stamp_12",
    "stamp_13", "stamp_14", "stamp_15", "stamp_16", "stamp_17", "stamp_18"
};

StampSelectDialog::StampSelectDialog(QWidget* parent, const char* name)
    : NMQDialog(parent, name, true, 0, true)
{
    setCaption(tr("印章"));
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    setFixedSize(200, 100);
    SetCustomButtons(0);
    m_stamp = nameArray[0];

    m_pStamps = new QWidget(this);
    m_pGrid = new QGridLayout(m_pStamps, 3, 6, 3, 2);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 6; j++) {
            QString stamp(nameArray[i * 6 + j]);
            addStamp(stamp, i, j);
        }
    }

    m_pEnterBtn = new QPushButton(tr("确定"), this, "EnterBtn");
    m_pEnterBtn->setFixedSize(50, 21);
    m_pEnterBtn->setFont(QFont("times", 14, 50));

    m_pCancelBtn = new QPushButton(tr("取消"), this, "CancelBtn");
    m_pCancelBtn->setFixedSize(50, 21);
    m_pCancelBtn->setFont(QFont("times", 14, 50));

    connect(m_pEnterBtn, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_pCancelBtn, SIGNAL(clicked()), this, SLOT(reject()));

    QHBoxLayout* layout = new QHBoxLayout();
    layout->addStretch();
    layout->addWidget(m_pStamps);
    layout->addStretch();

    QHBoxLayout* layout2 = new QHBoxLayout();
    layout2->addStretch();
    layout2->addWidget(m_pEnterBtn);
    layout2->addStretch();
    layout2->addWidget(m_pCancelBtn);
    layout2->addStretch();

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(layout);
    mainLayout->addLayout(layout2);
    mainLayout->addStretch();
}

StampSelectDialog::~StampSelectDialog()
{
}

void StampSelectDialog::addStamp(const QString& stamp, int row, int col)
{
    m_pButton = new StampPanelButton(stamp, m_pStamps);
    connect(m_pButton, SIGNAL(selected(const QString& )), this, SLOT(buttonSelected(const QString&)));
    m_pGrid->addWidget(m_pButton, row, col);
}

QString StampSelectDialog::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return QString("");
}

void StampSelectDialog::buttonSelected(const QString& stamp)
{
    m_stamp = stamp;
}

void StampSelectDialog::enterBtnClicked()
{
    emit stampSelected(m_stamp);
    accept();
}

void StampSelectDialog::ButtonClicked(WindowDecorationInterface::Button)
{
}

StampPanelButton::StampPanelButton(const QString& stamp, QWidget* parent, const char* name)
    : QFrame(parent, name)
{
    m_stamp = stamp;
    QPixmap pixmap;
    pixmap.convertFromImage(qembed_findImage(m_stamp.ascii()));
    setBackgroundPixmap(pixmap);
    setFixedSize(26, 26);
    setActive(false);
}

StampPanelButton::~StampPanelButton()
{
}

void StampPanelButton::paintEvent(QPaintEvent* e)
{
    QFrame::paintEvent(e);
    QPainter painter;
    painter.begin(this);
    if (!m_active)
        painter.setPen(Qt::black);
    else
        painter.setPen(Qt::red);
    painter.drawRect(0, 0, 24, 24);
    painter.end();
}

void StampPanelButton::mouseReleaseEvent(QMouseEvent*)
{
    emit selected(m_stamp);
}

void StampPanelButton::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
}

void StampPanelButton::leaveEvent(QEvent*)
{
    setActive(false);
}

void StampPanelButton::enterEvent(QEvent*)
{
    setActive(true);
}

void StampPanelButton::setActive(bool active)
{
    m_active = active;
    if (m_active)
        setFrameStyle(Panel | Sunken);
    else
        setFrameStyle(NoFrame);
}
