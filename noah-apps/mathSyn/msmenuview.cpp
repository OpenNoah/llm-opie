#include "msmenuview.h"
#include "mskecbutton.h"
#include "msglobal.h"
#include <iostream>

MSMenuView::~MSMenuView()
{
}

void MSMenuView::FocusButtonBackward()
{
    int count = m_buttons.count() - 1;
    m_iCurrent--;
    if (m_iCurrent > 0) {
        if (m_iCurrent == count - 1) {
            if (!m_buttons.at(m_iCurrent)->isEnabled()) {
                for (int i = 0; i < count; i++) {
                    if (m_buttons.at(i)->isEnabled()) {
                        m_iCurrent = i;
                        FocusButton(m_iCurrent);
                        return;
                    }
                }
                return;
            }
        } else {
            while (true) {
                if (m_iCurrent >= count)
                    return;
                if (m_buttons.at(m_iCurrent)->isEnabled())
                    break;
                m_iCurrent--;
            }
        }
        FocusButton(m_iCurrent);
        return;
    }
    if (m_iCurrent == 0 && m_buttons.at(m_iCurrent)->isEnabled()) {
        FocusButton(m_iCurrent);
        return;
    }
    if (m_iCurrent == -2 && m_buttons.at(0)->isEnabled()) {
        FocusButton(0);
        return;
    }
    for (int i = count - 1; i >= 0; i--) {
        if (m_buttons.at(i)->isEnabled()) {
            m_iCurrent = i;
            FocusButton(m_iCurrent);
            return;
        }
    }
}

void MSMenuView::FocusButtonForward()
{
    int count = m_buttons.count() - 1;
    int last = m_buttons.count() - 2;
    m_iCurrent++;
    if (m_iCurrent >= last) {
        for (int i = 0; i < count; i++) {
            if (m_buttons.at(i)->isEnabled()) {
                m_iCurrent = i;
                FocusButton(m_iCurrent);
                return;
            }
        }
        return;
    }
    for (int i = m_iCurrent; i < count; i++) {
        if (i == last) {
            if (m_buttons.at(i)->isEnabled()) {
                m_iCurrent = last;
                FocusButton(m_iCurrent);
                return;
            }
            for (int j = 0; j < count; j++) {
                if (m_buttons.at(j)->isEnabled()) {
                    m_iCurrent = j;
                    FocusButton(m_iCurrent);
                    return;
                }
            }
        } else if (m_buttons.at(i)->isEnabled()) {
            m_iCurrent = i;
            FocusButton(m_iCurrent);
            return;
        }
    }
}

void MSMenuView::clear()
{
    m_buttons.setAutoDelete(true);
    m_buttons.clear();
}

int MSMenuView::AddItem(QString text)
{
    int x = (width() - m_iBtnWidth) / 3;
    MSKecButton *button = new MSKecButton(1, text, m_pPage);
    m_buttons.append(button);
    int h = (m_iBtnHeight + m_iSpacing) * m_buttons.count();
    button->move(x, h + m_iTop - m_iBtnHeight);
    resizeContents(contentsWidth(), h + m_iTop);
    button->show();
    m_pPage->setFixedSize(viewport()->width(), h + m_iTop);
    connect(button, SIGNAL(clicked()), this, SLOT(onButtonClicked()));
    return m_buttons.count() - 1;
}

MSMenuView::MSMenuView(QWidget *parent, const char *name)
    : QScrollView(parent, name)
{
    m_iBtnWidth = 280;
    m_iBtnHeight = 38;
    m_iCurrent = -1;
    m_iTop = 0;
    m_iSpacing = 0;
    m_iFirst = 0;
    if (parent)
        setFont(parent->font());
    setHScrollBarMode(AlwaysOff);
    m_pPage = new QWidget(viewport());
    addChild(m_pPage);
    m_pPage->setBackgroundPixmap(getLocalImg("background"));
}

MSKecButton *MSMenuView::getFocusButton()
{
    return m_buttons.at(m_iCurrent);
}

void MSMenuView::FocusButton(int index)
{
    if (index < 0 || (uint)index >= m_buttons.count())
        return;
    m_iCurrent = index;
    ensureVisible(m_buttons.at(m_iCurrent)->x() + m_buttons.at(m_iCurrent)->height() / 2,
                  m_buttons.at(m_iCurrent)->y() + m_buttons.at(m_iCurrent)->width() / 2);
    m_buttons.at(m_iCurrent)->setFocus();
}

void MSMenuView::onButtonClicked()
{
    m_iCurrent = m_buttons.find((MSKecButton *)sender());
    int index = m_iCurrent - m_iFirst;
    if (m_iFirst > 0) {
        qDebug("order emit=%d", index);
        ButtonClicked(index < 0 ? -1 : index);
    } else {
        ButtonClicked(m_iCurrent);
    }
    qDebug("btn clicked=%d", m_iCurrent);
}

void MSMenuView::removeItem(MSKecButton *button)
{
    disconnect(button, SIGNAL(clicked()), this, SLOT(onButtonClicked()));
}
