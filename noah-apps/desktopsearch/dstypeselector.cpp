// desktopsearch (np1501): chooses one of the file types, five at a time. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <qtextcodec.h>
#include <qfontmetrics.h>
#include <qstringlist.h>
#include <nsldsearch.h>
#include "dstypeselector.h"

DSTypeSelector::DSTypeSelector(QWidget *parent, const char *name)
    : QLabel(parent, name)
{
    m_label = new QLabel(this);
    m_left = new DSPictureBtn("dsleft_nor.png", "dsleft_clk.png", "dsleft_gry.png", this);
    m_right = new DSPictureBtn("dsright_nor.png", "dsright_clk.png", "dsright_gry.png", this);
    m_left->setFixedSize(16, 19);
    m_right->setFixedSize(16, 19);
    m_left->setBackgroundOrigin(ParentOrigin);
    m_right->setBackgroundOrigin(ParentOrigin);
    for (int i = 0; i < DS_TYPE_ITEMS; i++) {
        m_item[i] = new QRadioButton(m_label);
        m_item[i]->setFocusPolicy(NoFocus);
        m_item[i]->setFixedHeight(16);
        m_item[i]->setFont(QFont("noah", 12));
        m_item[i]->setBackgroundOrigin(ParentOrigin);
        m_item[i]->installEventFilter(this);
    }
    m_typeList.setAutoDelete(TRUE);
    setList();
    m_layout = new QHBoxLayout(this);
    m_layout->addWidget(m_left);
    m_layout->addWidget(m_label);
    m_layout->addWidget(m_right);
    connect(m_left, SIGNAL(clicked()), this, SLOT(leftBtnSlot()));
    connect(m_right, SIGNAL(clicked()), this, SLOT(rightBtnSlot()));
}

DSTypeSelector::~DSTypeSelector()
{
}

void DSTypeSelector::setList()
{
    m_first = 0;
    m_current = 0;
    if (m_typeList.isEmpty())
        puts("m_TypeList is empty");
    else
        m_typeList.clear();
    m_typeList.append("全部");
    QStringList types;
    NSLD_Search_classType(types);
    for (QStringList::Iterator it = types.begin(); it != types.end(); ++it) {
        m_typeList.append(QTextCodec::codecForName("gbk")->fromUnicode(*it));
        printf("type is %s\n", (const char *)(*it).local8Bit());
    }
    m_count = m_typeList.count();
    freshItem(m_first);
}

void DSTypeSelector::leftBtnSlot()
{
    if (m_first > 0)
        freshItem(--m_first);
}

void DSTypeSelector::rightBtnSlot()
{
    if (m_first < m_count - 1)
        freshItem(++m_first);
}

void DSTypeSelector::freshItem(int first)
{
    if (first > m_count - 1)
        return;
    QFontMetrics fm(m_item[0]->font());
    int left = 3;
    for (int i = 0; i < DS_TYPE_ITEMS; i++) {
        int n = first + i;
        if (n > m_count - 1)
            m_item[i]->hide();
        else {
            int w = fm.width(QTextCodec::codecForName("gbk")->toUnicode(m_typeList.at(first + i))) + 20;
            m_item[i]->show();
            m_item[i]->setText(QTextCodec::codecForName("gbk")->toUnicode(m_typeList.at(first + i)));
            m_item[i]->setGeometry(left, 0, w, 16);
            if (n == m_current)
                m_item[i]->setChecked(TRUE);
            else
                m_item[i]->setChecked(FALSE);
            left += w + 3;
        }
    }
}

bool DSTypeSelector::getType(QString &type)
{
    if (m_current == 0)
        type = QString::null;
    else
        type = QTextCodec::codecForName("gbk")->toUnicode(m_typeList.at(m_current));
    return FALSE;
}

void DSTypeSelector::resizeEvent(QResizeEvent *e)
{
    if (!e)
        return;
    QPoint pos(m_label->x(), m_label->y());
    QPixmap pix(m_label->width(), m_label->height());
    pix.fill(this, pos.x(), pos.y());
    m_label->setBackgroundPixmap(pix);
    for (int i = 0; i < DS_TYPE_ITEMS; i++)
        m_item[i]->setBackgroundPixmap(pix);
}

bool DSTypeSelector::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonPress || e->type() == QEvent::MouseButtonDblClick) {
        for (int i = 0; i < DS_TYPE_ITEMS; i++) {
            if (o == m_item[i]) {
                if (!((QRadioButton *)o)->isChecked()) {
                    m_current = m_first + i;
                    m_item[i]->setChecked(TRUE);
                    for (int j = 0; j < DS_TYPE_ITEMS; j++) {
                        if (i != j)
                            m_item[j]->setChecked(FALSE);
                    }
                }
                return TRUE;
            }
        }
    }
    return QObject::eventFilter(o, e);
}

void DSTypeSelector::setPixmap(QPixmap pix)
{
    setBackgroundPixmap(pix);
    m_left->setBackgroundPixmap(pix);
    m_right->setBackgroundPixmap(pix);
}
