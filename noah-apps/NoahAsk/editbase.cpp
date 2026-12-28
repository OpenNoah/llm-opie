// EditBase (see editbase.h).

#include "editbase.h"
#include <qapplication.h>
#include <qpixmap.h>
#include <qvbox.h>
#include "askpublic.h"
#include "ekqskinbutton.h"

EditBase::EditBase(QWidget *parent, char *name)
    : QWidget(parent, name)
{
    QPixmap background(320, 100);
    background.fill(parentWidget(), 0, 114);
    setBackgroundPixmap(background);
    m_buttons = new QVBox(this);
    m_buttons->setBackgroundOrigin(ParentOrigin);
    m_buttons->setBackgroundPixmap(background);
    QPixmap normal(nk2_qembed_findData("SEARCH_BTN_NOR.png"));
    QPixmap pressed(nk2_qembed_findData("SEARCH_BTN_CLK.png"));
    QPixmap disabled(nk2_qembed_findData("SEARCH_BTN_GRY.png"));
    m_search = new EKQSkinButton(tr("search"), m_buttons, normal, pressed, disabled);
    m_search->setFixedSize(41, 22);
    normal = QPixmap(nk2_qembed_findData("DEL_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("DEL_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("DEL_BTN_GRY.png"));
    m_delete = new EKQSkinButton(tr("delete"), m_buttons, normal, pressed, disabled);
    m_delete->setFixedSize(41, 22);
    connect(m_delete, SIGNAL(clicked()), this, SLOT(delete_clk()));
    connect(m_search, SIGNAL(clicked()), this, SLOT(StartSearch()));
}

EditBase::~EditBase()
{
}

void EditBase::StartSearch()
{
}

void EditBase::delete_clk()
{
    QApplication::sendEvent(focusWidget(), new QKeyEvent(QEvent::KeyPress, Key_Delete, 0, 0));
}

void EditBase::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter || e->key() == Key_Return)
        StartSearch();
    else
        QWidget::keyPressEvent(e);
}
