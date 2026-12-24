// The window of 公式学习 (formula). Reconstructed from the vendor's binary.
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <iostream>
#include <qapplication.h>
#include <qimage.h>
#include <qlabel.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include "formula.h"
#include "dir.h"
#include "driver.h"
#include "formdirview.h"
#include "formpictureview.h"
#include "formtextview.h"
#include "formview.h"
#include "nk2button.h"

static QString s_background("bg.png");
static QString s_button("bt_1.png");
static QString s_buttonPressed("bt_1_clk.png");
static QString s_hand("pionter.png");

NK2Formula::NK2Formula(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    NOAH_VIEW_SCALED(this)
    setFixedSize(320, 214);
    setCaption(tr("公式学习"));
    QCopEnvelope("QPE/TaskBar", "showTaskBar()");
    QCopChannel::send("QPE/IME", "imeUnableShow()");
    initUI();
}

NK2Formula::~NK2Formula()
{
    delete m_title;
    m_title = 0;
    delete m_buttons[0];
    m_buttons[0] = 0;
    delete m_buttons[1];
    m_buttons[1] = 0;
    delete m_buttons[2];
    m_buttons[2] = 0;
    delete m_buttons[3];
    m_buttons[3] = 0;
    delete m_buttons[4];
    m_buttons[4] = 0;
    delete m_buttons[5];
    m_buttons[5] = 0;
    delete m_buttons[6];
    m_buttons[6] = 0;
    delete m_buttons[7];
    m_buttons[7] = 0;
    delete m_driver;
    m_driver = 0;
}

bool NK2Formula::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        QCopEnvelope("QPE/TaskBar", "showTaskBar()");
    }
    return QWidget::event(e);
}

void NK2Formula::closeEvent(QCloseEvent *e)
{
    QCopChannel::send("QPE/IME", "imeEnableShow()");
    QWidget::closeEvent(e);
}

void NK2Formula::initUI()
{
    QPixmap background;
    background.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + s_background));
    setBackgroundPixmap(background);
    m_hand = 0;
    m_index = 0;
    m_handPixmap.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + s_hand));
    m_title = new QLabel(tr("数理化公式"), this);
    m_title->setGeometry(108, 10, 102, 18);
    m_title->setBackgroundOrigin(ParentOrigin);
    m_title->setBackgroundPixmap(background);
    QPixmap normal;
    QPixmap pressed;
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + s_button));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/formu/" + s_buttonPressed));
    m_buttonWidth = normal.width();
    m_buttonHeight = normal.height();
    m_space = m_x = (background.width() - normal.width() * 2) / 3;
    m_buttons[0] = new NK2Button(normal, pressed, "常用数学常量", this, "mainWindow");
    m_buttons[0]->setGeometry(m_x, 50, m_buttonWidth, m_buttonHeight);
    m_buttons[1] = new NK2Button(normal, pressed, "小学数学", this, "mainWindow");
    m_buttons[1]->setGeometry(m_x, 83, m_buttonWidth, m_buttonHeight);
    m_buttons[2] = new NK2Button(normal, pressed, "初中数学", this, "mainWindow");
    m_buttons[2]->setGeometry(m_x, 116, m_buttonWidth, m_buttonHeight);
    m_buttons[3] = new NK2Button(normal, pressed, "高中数学", this, "mainWindow");
    m_buttons[3]->setGeometry(m_x, 149, m_buttonWidth, m_buttonHeight);
    m_buttons[4] = new NK2Button(normal, pressed, "初中物理", this, "mainWindow");
    m_buttons[4]->setGeometry(m_x + m_buttonWidth + m_space, 50, m_buttonWidth, m_buttonHeight);
    m_buttons[5] = new NK2Button(normal, pressed, "高中物理", this, "mainWindow");
    m_buttons[5]->setGeometry(m_x + m_buttonWidth + m_space, 83, m_buttonWidth, m_buttonHeight);
    m_buttons[6] = new NK2Button(normal, pressed, "初中化学", this, "mainWindow");
    m_buttons[6]->setGeometry(m_x + m_buttonWidth + m_space, 116, m_buttonWidth, m_buttonHeight);
    m_buttons[7] = new NK2Button(normal, pressed, "高中化学", this, "mainWindow");
    m_buttons[7]->setGeometry(m_x + m_buttonWidth + m_space, 149, m_buttonWidth, m_buttonHeight);
    m_group.insert(m_buttons[0]);
    m_group.insert(m_buttons[1]);
    m_group.insert(m_buttons[2]);
    m_group.insert(m_buttons[3]);
    m_group.insert(m_buttons[4]);
    m_group.insert(m_buttons[5]);
    m_group.insert(m_buttons[6]);
    m_group.insert(m_buttons[7]);
    showHand(0);
    connect(&m_group, SIGNAL(clicked(int)), this, SLOT(dealFormula(int)));
    connect(&m_group, SIGNAL(clicked(int)), this, SLOT(showHand(int)));
    m_driver = new NK2Driver();
    m_dir = m_driver->getCurrDir();
}

void NK2Formula::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        return;
    case Key_Enter:
        dealFormulaProg(m_index);
        break;
    case Key_Left:
        if (m_index > 3)
            m_index -= 4;
        else if (m_index != 0)
            m_index += 3;
        else
            m_index = 7;
        break;
    case Key_Up:
        if (m_index == 0)
            m_index = 7;
        else
            m_index--;
        break;
    case Key_Right:
        if (m_index < 4)
            m_index += 4;
        else if (m_index != 7)
            m_index -= 3;
        else
            m_index = 0;
        break;
    case Key_Down:
        if (m_index != 7)
            m_index++;
        else
            m_index = 0;
        break;
    default:
        QWidget::keyPressEvent(e);
        return;
    }
    showHand(m_index);
    m_group.setButton(m_index);
}

void NK2Formula::dealFormula(int index)
{
    dealFormulaProg(index);
}

void NK2Formula::showHand(int index)
{
    if (m_hand) {
        delete m_hand;
        m_hand = 0;
    }
    m_hand = new NK2Button(m_handPixmap, m_handPixmap, "", this, "mainWindow");
    if (index < 4)
        m_hand->setGeometry(m_x - m_handPixmap.width() - 5, 50 + index % 4 * 33 + (m_buttonHeight - m_handPixmap.height()) / 2,
                            m_handPixmap.width(), m_handPixmap.height());
    else
        m_hand->setGeometry(m_x - m_handPixmap.width() + m_buttonWidth + m_space - 5,
                            50 + index % 4 * 33 + (m_buttonHeight - m_handPixmap.height()) / 2,
                            m_handPixmap.width(), m_handPixmap.height());
    m_hand->show();
}

void NK2Formula::dealFormulaProg(int index)
{
    m_index = index;
    m_dir = m_driver->getCurrDir();
    m_dir->setSelectCurrIndex(index);
    switch (m_dir->getNextDirMarker()) {
    case 0: {
        int addr = m_dir->getNextDirAddr();
        m_driver->enterIntoNewDir(addr);
        m_dir = m_driver->getCurrDir();
        NK2FormDirView *w = new NK2FormDirView(m_driver, m_dir, this, "mainWindow", true, 0);
        w->showMaximized();
        w->exec(false);
        delete w;
        break;
    }
    case 1: {
        NK2FormView *w = new NK2FormView(m_driver, m_dir, this, "mainWindow", true, 0);
        w->showMaximized();
        w->exec(false);
        delete w;
        break;
    }
    case 2: {
        NK2FormPictureView *w = new NK2FormPictureView(m_driver, m_dir, this, "mainWindow", true, 0);
        w->showMaximized();
        w->exec(false);
        delete w;
        break;
    }
    case 3: {
        NK2FormTextView *w = new NK2FormTextView(m_driver, m_dir, this, "mainWindow", true, 0);
        w->showMaximized();
        w->exec(false);
        delete w;
        break;
    }
    }
}
