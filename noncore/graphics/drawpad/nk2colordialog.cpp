#include "nk2colordialog.h"

#include <qlayout.h>
#include <qpainter.h>
#include <qpushbutton.h>

// red, green, blue
int p_ColorArray[30][3] = {
    { 255, 255, 255 }, { 200, 200, 200 }, { 150, 150, 150 }, { 100, 100, 100 }, { 50, 50, 50 },
    { 0, 0, 0 }, { 255, 0, 0 }, { 255, 128, 0 }, { 255, 255, 0 }, { 128, 255, 0 },
    { 0, 255, 0 }, { 0, 255, 128 }, { 128, 0, 0 }, { 128, 64, 0 }, { 128, 128, 0 },
    { 64, 128, 0 }, { 0, 128, 0 }, { 0, 128, 64 }, { 0, 255, 255 }, { 0, 128, 255 },
    { 0, 0, 255 }, { 128, 0, 255 }, { 255, 0, 255 }, { 255, 0, 128 }, { 0, 128, 128 },
    { 0, 64, 128 }, { 0, 0, 128 }, { 64, 0, 128 }, { 128, 0, 128 }, { 128, 0, 64 }
};

NK2ColorDialog::NK2ColorDialog(const QColor& color, QWidget* parent, const char* name)
    : NMQDialog(parent, name, true, 0, true)
{
    setFixedSize(200, 120);
    SetCustomButtons(0);
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    m_color = color;

    m_pColors = new QWidget(this);
    m_pColors->setBackgroundColor(Qt::white);
    m_pGrid = new QGridLayout(m_pColors, 5, 6, 3, 2);
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 6; j++)
            addColor(p_ColorArray[i * 6 + j], i, j);
    }
    m_id = m_lastId = 0;
    m_buttons[0]->setActive(true);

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
    layout->addWidget(m_pColors);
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

NK2ColorDialog::~NK2ColorDialog()
{
}

void NK2ColorDialog::addColor(const int* rgb, int row, int col)
{
    QColor color(rgb[0], rgb[1], rgb[2]);
    ColorPanelButton* button = new ColorPanelButton(color, row * 6 + col, m_pColors);
    connect(button, SIGNAL(selected(const QColor&, int)), this, SLOT(buttonSelected(const QColor&, int)));
    m_pGrid->addWidget(button, row, col);
    m_buttons[row * 6 + col] = button;
}

void NK2ColorDialog::keyPressEvent(QKeyEvent* e)
{
    m_lastId = m_id;
    switch (e->key()) {
    case Key_Up: {
        m_id = (m_id + 24) % 30;
        m_buttons[m_id]->setActive(true);
        QColor color(p_ColorArray[m_id][0], p_ColorArray[m_id][1], p_ColorArray[m_id][2]);
        buttonSelected(color, m_id);
        break;
    }
    case Key_Down: {
        m_id = (m_id + 36) % 30;
        m_buttons[m_id]->setActive(true);
        QColor color(p_ColorArray[m_id][0], p_ColorArray[m_id][1], p_ColorArray[m_id][2]);
        buttonSelected(color, m_id);
        break;
    }
    case Key_Left: {
        if (m_id % 6 == 0)
            m_id = m_id - 1 + 6;
        else
            m_id = m_id - 1;
        m_buttons[m_id]->setActive(true);
        QColor color(p_ColorArray[m_id][0], p_ColorArray[m_id][1], p_ColorArray[m_id][2]);
        buttonSelected(color, m_id);
        break;
    }
    case Key_Right: {
        if (m_id % 6 == 5)
            m_id = m_id - 5;
        else
            m_id += 1;
        m_buttons[m_id]->setActive(true);
        QColor color(p_ColorArray[m_id][0], p_ColorArray[m_id][1], p_ColorArray[m_id][2]);
        buttonSelected(color, m_id);
        break;
    }
    case Key_Enter:
        enterBtnClicked();
        return;
    default:
        QDialog::keyPressEvent(e);
        return;
    }
}

void NK2ColorDialog::buttonSelected(const QColor& color, int id)
{
    m_buttons[m_lastId]->setActive(false);
    m_id = m_lastId = id;
    m_color = color;
    emit colorSelected(m_color, id);
}

ColorPanelButton::ColorPanelButton(const QColor& color, int id, QWidget* parent, const char* name)
    : QFrame(parent, name)
{
    m_color = color;
    m_id = id;
    setFixedSize(24, 24);
    setActive(false);
}

ColorPanelButton::~ColorPanelButton()
{
}

void ColorPanelButton::paintEvent(QPaintEvent* e)
{
    QFrame::paintEvent(e);
    QPainter painter;
    painter.begin(this);
    painter.fillRect(2, 2, 20, 20, QBrush(m_color));
    painter.setPen(Qt::black);
    painter.drawRect(2, 2, 20, 20);
    painter.end();
}

void ColorPanelButton::mouseReleaseEvent(QMouseEvent*)
{
    emit selected(m_color, m_id);
}

void ColorPanelButton::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
}

QString NK2ColorDialog::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return QString("");
}

void NK2ColorDialog::enterBtnClicked()
{
    if (m_id == 0) {
        QColor color(p_ColorArray[0][0], p_ColorArray[0][1], p_ColorArray[0][2]);
        emit colorSelected(color, m_id);
    }
    accept();
}

void NK2ColorDialog::ButtonClicked(WindowDecorationInterface::Button)
{
}

void ColorPanelButton::leaveEvent(QEvent*)
{
    if (!m_active)
        setFrameStyle(NoFrame);
}

void ColorPanelButton::enterEvent(QEvent*)
{
    if (!m_active)
        setFrameStyle(Panel | Sunken);
}

void ColorPanelButton::setActive(bool active)
{
    m_active = active;
    if (m_active)
        setFrameStyle(Panel | Sunken);
    else
        setFrameStyle(NoFrame);
}
