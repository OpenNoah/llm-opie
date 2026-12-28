#include "msmenuchooser.h"
#include "nk2pushbutton.h"
#include "msglobal.h"
#include <qapplication.h>
#include <qscrollview.h>
#include <iostream>

MSMenuChooser::MSMenuChooser(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true), m_pView(0)
{
    clearWFlags(WStyle_ContextHelp);
    m_pBox = 0;
    if (!name)
        setName("MSMenuChooser");
    if (parent)
        setFont(parent->font());
    SetCustomButtons(1);
    m_iFocus = -1;
    m_iWidth = 256;
    m_iHeight = 49;
    m_bakData.setAutoDelete(true);
    m_pView = 0;
    m_pButton = 0;
    m_pBox = 0;
}

MSMenuChooser::~MSMenuChooser()
{
}

MSMenuChooser *MSMenuChooser::getChooser(QWidget *parent)
{
    MSMenuChooser *dlg = new MSMenuChooser(parent);
    dlg->m_pView = new QScrollView(dlg, "m_pView");
    dlg->m_pBox = new QWidget(dlg->m_pView->viewport());
    dlg->m_pView->addChild(dlg->m_pBox);
    dlg->m_pView->viewport()->setBackgroundPixmap(getLocalImg("background"));
    dlg->m_pBox->setBackgroundPixmap(getLocalImg("background"));
    dlg->showMaximized();
    dlg->m_pView->setFixedSize(dlg->size());
    dlg->m_pBox->setFixedSize(dlg->m_pView->viewport()->size());
    return dlg;
}

int MSMenuChooser::run()
{
    m_iSelected = -1;
    connect(m_pButton, SIGNAL(clicked()), this, SLOT(onButtonClicked()));
    exec(true);
    return m_iSelected;
}

int MSMenuChooser::insertItem(QString text)
{
    if (!m_pView)
        return 0;
    return AddItem(text);
}

int MSMenuChooser::AddItem(QString text)
{
    int x = (m_pView->width() - m_iWidth) / 2;
    QPixmap normal = getLocalImg("filebd");
    QPixmap clk = getLocalImg("filebd_clk");
    m_pButton = new NK2PushButton(normal, clk, clk, m_pBox ? m_pBox : m_pView->viewport());
    connect(m_pButton, SIGNAL(clicked()), this, SLOT(onButtonClicked()));
    m_pButton->setButtonText(text);
    m_pButton->setFixedSize(m_iWidth, m_iHeight);
    int y = m_buttons.count() * (m_iHeight + 2);
    m_pButton->move(x, y + 3);
    m_buttons.append(m_pButton);
    m_pView->resizeContents(m_pView->contentsWidth(), y + m_iHeight);
    if (m_pBox)
        m_pBox->setFixedSize(m_pView->viewport()->width(), y + m_iHeight);
    m_pButton->show();
    return m_buttons.count() - 1;
}

QString MSMenuChooser::getBakData(int index)
{
    QString ret;
    if (m_bakData.at(index))
        ret = *m_bakData.at(index);
    return ret;
}

void MSMenuChooser::clear()
{
    m_buttons.setAutoDelete(true);
    m_buttons.clear();
}

void MSMenuChooser::onButtonClicked()
{
    m_iFocus = m_buttons.find((NK2PushButton *)sender());
    emit ButtonClicked(m_iFocus);
}

void MSMenuChooser::onSelected(int index)
{
    accept();
    m_iSelected = index;
}

NK2PushButton *MSMenuChooser::getFocusButton()
{
    return m_buttons.at(m_iFocus);
}

void MSMenuChooser::FocusButton(int index)
{
    if (index >= 0 && index < m_buttons.count()) {
        m_iFocus = index;
        m_pView->ensureVisible(m_buttons.at(m_iFocus)->x() + m_buttons.at(m_iFocus)->height() / 2,
                               m_buttons.at(m_iFocus)->y() + m_buttons.at(m_iFocus)->width() / 2);
        m_buttons.at(m_iFocus)->setFocus();
    }
}

void MSMenuChooser::FocusButtonForward()
{
    int count = m_buttons.count();
    if (m_iFocus == count - 1) {
        for (int i = 0; i < count; i++) {
            if (m_buttons.at(i)->isEnabled()) {
                m_iFocus = i;
                FocusButton(i);
                break;
            }
        }
    } else {
        for (int i = m_iFocus; i < count; i++) {
            int next = i + 1;
            if (next == count - 1) {
                if (!m_buttons.at(next)->isEnabled()) {
                    for (int j = 0; j < count; j++) {
                        if (m_buttons.at(j)->isEnabled()) {
                            next = j;
                            break;
                        }
                    }
                }
                m_iFocus = next;
                FocusButton(next);
                break;
            }
            if (m_buttons.at(next)->isEnabled()) {
                m_iFocus = next;
                FocusButton(next);
                break;
            }
        }
    }
}

void MSMenuChooser::FocusButtonBackward()
{
    int count = m_buttons.count();
    if (m_iFocus <= 0) {
        for (int i = count - 1; i >= 0; i--) {
            if (m_buttons.at(i)->isEnabled()) {
                m_iFocus = i;
                FocusButton(i);
                break;
            }
        }
    } else {
        if (m_iFocus == count - 1) {
            if (!m_buttons.at(m_iFocus)->isEnabled()) {
                for (int i = 0; i < count; i++) {
                    if (m_buttons.at(i)->isEnabled()) {
                        m_iFocus = i;
                        break;
                    }
                }
            }
            FocusButton(m_iFocus);
            return;
        }
        while (m_iFocus < count) {
            m_iFocus--;
            if (m_buttons.at(m_iFocus)->isEnabled()) {
                FocusButton(m_iFocus);
                break;
            }
        }
    }
}

QImage MSMenuChooser::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QString name = "";
    if (button == 4)
        name = getImageNameForSounder(down);
    return getLocalImg(name).convertToImage();
}

void MSMenuChooser::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

QString MSMenuChooser::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}
