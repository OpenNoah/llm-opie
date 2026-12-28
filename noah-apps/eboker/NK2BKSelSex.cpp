#include <qlayout.h>
#include <qradiobutton.h>
#include "NK2BKSelSex.h"

NK2BKSelSex::NK2BKSelSex(QWidget *parent, const char *name)
    : QButtonGroup(parent, name)
{
    setFrameStyle(NoFrame);
    m_man = new QRadioButton(tr("男"), this);
    m_woman = new QRadioButton(tr("女"), this);
    m_btnLayout = new QHBoxLayout();
    m_btnLayout->addWidget(m_man);
    m_btnLayout->addWidget(m_woman);
    m_layout = new QVBoxLayout(this);
    m_layout->setAlignment(AlignVCenter);
    m_layout->addLayout(m_btnLayout);
    connect(this, SIGNAL(clicked(int )), this, SLOT(toSetFocus(int )));
    m_man->installEventFilter(this);
    m_woman->installEventFilter(this);
    setEdited(FALSE);
}

bool NK2BKSelSex::eventFilter(QObject *o, QEvent *e)
{
    if (o == m_man || o == m_woman) {
        if (e->type() == QEvent::KeyPress) {
            int key = ((QKeyEvent *)e)->key();
            if (key == Key_Up || key == Key_Down || key == Key_Return) {
                emit PE_ReturnPress(key);
                return TRUE;
            }
        }
    }
    return QObject::eventFilter(o, e);
}

NK2BKSelSex::~NK2BKSelSex()
{
    if (m_btnLayout) {
        delete m_btnLayout;
        m_btnLayout = 0;
    }
}

void NK2BKSelSex::toSetFocus(int id)
{
    find(id)->setFocus();
    setButton(id);
    setEdited(TRUE);
}

bool NK2BKSelSex::edited() const
{
    return m_edited;
}

void NK2BKSelSex::setEdited(bool edited)
{
    m_edited = edited;
}
