#include "SelectGroupUI.h"

#include <VBarList.h>
#include <VIcon2Button.h>
#include <VTestButton.h>
#include <qlabel.h>
#include <qpalette.h>
#include <stdio.h>

#include "GroupTestLevel.h"
#include "SelectGroupControl.h"

struct SelectGroupUIPrivate
{
    SelectGroupUIPrivate() : title(0) {}
    ~SelectGroupUIPrivate()
    {
        if (items)
            delete items;
        if (icons)
            delete icons;
        if (title)
            delete title;
    }
    VIcon2Button *back;
    VIcon2Button *help;
    VIcon2Button *up;
    VIcon2Button *down;
    VTestButton *title;
    VBarList *list;
    QList<VBarListItem> *items;
    QList<QPixmap> *icons;
    QLabel *empty;
    QLabel *unsuitable;
};

SelectGroupUI::SelectGroupUI(List<Group> *groups, SelectGroupControl *control, E_PL_FunctionMode mode)
    : NMFullscreenDialog(), m_mode(mode), m_control(control), d(0)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new SelectGroupUIPrivate;
    d->empty = new QLabel(tr("没有任何可选项\n请插入带有同步课件的U盘/SD卡"), this);
    d->empty->setGeometry(22, 58, 220, 168);
    d->empty->hide();
    QPalette pal(d->empty->palette());
    QColorGroup cg(pal.active());
    cg.setColor(QColorGroup::Background, Qt::white);
    cg.setColor(QColorGroup::Foreground, Qt::black);
    pal.setActive(cg);
    d->empty->setPalette(pal);
    d->unsuitable = new QLabel(tr("没有任何可选项\n此课件不适用于口袋英语"), this);
    d->unsuitable->setGeometry(22, 58, 220, 168);
    d->unsuitable->hide();
    QPalette pal1(d->unsuitable->palette());
    QColorGroup cg1(pal1.active());
    cg1.setColor(QColorGroup::Background, Qt::white);
    cg1.setColor(QColorGroup::Foreground, Qt::black);
    pal1.setActive(cg1);
    d->unsuitable->setPalette(pal1);
    d->back = new VIcon2Button(PL_PIC "pl_button_back.png", PL_PIC "pl_button_back_on.png", this);
    d->back->move(2, 5);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(288, 5);
    d->up = new VIcon2Button(PL_PIC "pl_scrollup.png", PL_PIC "pl_scrollup_gry.png", this);
    d->up->move(261, 60);
    d->down = new VIcon2Button(PL_PIC "pl_scrolldown.png", PL_PIC "pl_scrolldown_gry.png", this);
    d->down->move(261, 188);
    QColor color(255, 211, 132);
    QRect rect(153, 5, 130, 26);
    d->title = new VTestButton(&rect, color, this);
    QPalette pal2(d->title->palette());
    QColorGroup cg2(pal2.active());
    cg2.setColor(QColorGroup::Text, QColor(97, 97, 97));
    pal2.setActive(cg2);
    d->title->setPalette(pal2);
    d->title->setGeometry(rect);
    d->title->setAlignmentFlags(Qt::AlignLeft);
    d->items = new QList<VBarListItem>;
    d->items->setAutoDelete(TRUE);
    d->icons = new QList<QPixmap>;
    d->icons->setAutoDelete(TRUE);
    d->icons->append(new QPixmap(PL_PIC "pl_icon_diploma.png"));
    d->icons->append(new QPixmap(PL_PIC "pl_icon_pencil.png"));
    connect(d->back, SIGNAL(clicked()), this, SLOT(procClose()));
    d->list = new VBarList(*d->items, this);
    d->list->setGeometry(22, 58, 220, 168);
    d->list->setIconList(d->icons);
    updateView(groups);
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
    connect(d->up, SIGNAL(clicked()), d->list, SLOT(scrollUp()));
    connect(d->down, SIGNAL(clicked()), d->list, SLOT(scrollDown()));
    connect(d->list, SIGNAL(clicked(int)), this, SLOT(select(int )));
}

SelectGroupUI::~SelectGroupUI()
{
    if (d)
        delete d;
}

void SelectGroupUI::bindData(List<Group> *groups)
{
    d->unsuitable->hide();
    if (groups == 0) {
        d->unsuitable->raise();
        d->unsuitable->show();
        printf("groups is null\n");
        return;
    }
    printf("enter %s\n", __PRETTY_FUNCTION__);
    d->items->clear();
    d->empty->hide();
    Account *account = gCurrentAccount;
    d->title->setText(groups->list->current()->ownerCategory()->getName());
    for (Group *g = groups->list->first(); g; g = groups->list->next()) {
        QColor color(204, 204, 204);
        QColor bar(197, 206, 0);
        if (m_mode == PL_Exercise) {
            int icon = 0;
            float ratio = 0;
            GroupExercise *exercise = g->getExerciseStat(account);
            if (exercise) {
                ratio = (float)exercise->getPassedCount() / exercise->getTotalCount();
                if (ratio == 1) {
                    bar = QColor(249, 206, 58);
                    icon = 0;
                } else {
                    icon = 1;
                }
                delete exercise;
            }
            d->items->append(new VBarListItem(g->getName(), color, bar, ratio, icon));
        } else if (m_mode == PL_Study) {
            d->items->append(new VBarListItem(g->getName(), color, bar));
        } else if (m_mode == PL_Test) {
            int level = 0;
            int trend = -1;
            GroupTestLevel *test = g->getTestLevel(gCurrentAccount);
            if (test) {
                level = test->getLevel();
                trend = test->getRise();
                delete test;
            }
            d->items->append(new VBarListItem(g->getName(), color, level, trend));
        }
    }
    if (d->items->count() == 0) {
        printf("no result\n");
        d->title->setText("");
        d->empty->raise();
        d->empty->show();
    }
    printf("leave %s\n", __PRETTY_FUNCTION__);
}

void SelectGroupUI::updateView(List<Group> *groups)
{
    printf("SelectGroupUI updateView\n");
    bindData(groups);
    d->list->refresh();
    printf("SelectGroupUI updateView ok\n");
}

void SelectGroupUI::select(int index)
{
    printf("void SelectGroupUI::select(int index)\n");
    VBarListItem *item = d->items->at(index);
    // RE: the same for finished groups
    if (item->m_ratio < 1)
        m_control->select(index);
    else
        m_control->select(index);
}

void SelectGroupUI::procClose()
{
    m_control->closeView();
}
