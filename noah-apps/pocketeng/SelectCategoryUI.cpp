#include "SelectCategoryUI.h"

#include <VBarList.h>
#include <VIcon2Button.h>
#include <qlabel.h>
#include <qmovie.h>
#include <qpalette.h>
#include <qtimer.h>
#include <qvaluelist.h>
#include <stdio.h>

#include "SelectCategoryControl.h"

// Keeps the page open while a search is running
class SelectCategoryUIEF : public QObject
{
public:
    SelectCategoryUIEF(QObject *parent) : QObject(parent) {}

protected:
    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::KeyPress && ((QKeyEvent *)e)->key() == Qt::Key_Escape) {
            printf("key escape\n");
            if (parent() && parent()->inherits("SelectCategoryUI"))
                return ((SelectCategoryUI *)parent())->control()->isSearching();
        }
        return FALSE;
    }
};

struct SelectCategoryUIPrivate
{
    ~SelectCategoryUIPrivate()
    {
        if (items)
            delete items;
        if (icons)
            delete icons;
    }
    VIcon2Button *back;
    VIcon2Button *openPackage;
    VIcon2Button *openNFlash;
    VIcon2Button *help;
    VIcon2Button *up;
    VIcon2Button *down;
    VBarList *list;
    QList<VBarListItem> *items;
    QList<QPixmap> *icons;
    QLabel *wait;
    QLabel *empty;
    SelectCategoryUIEF *filter;
};

SelectCategoryUI::SelectCategoryUI(List<Category> *categories, SelectCategoryControl *control, E_PL_FunctionMode mode)
    : NMFullscreenDialog(), m_mode(mode), m_control(control), d(0)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new SelectCategoryUIPrivate;
    d->filter = new SelectCategoryUIEF(this);
    installEventFilter(d->filter);
    d->empty = new QLabel(tr("没有任何可选项\n请插入带有资源包的U盘/SD卡"), this);
    d->empty->setGeometry(22, 58, 220, 168);
    d->empty->hide();
    QPalette pal(d->empty->palette());
    QColorGroup cg(pal.active());
    cg.setColor(QColorGroup::Background, Qt::white);
    cg.setColor(QColorGroup::Foreground, Qt::black);
    pal.setActive(cg);
    d->empty->setPalette(pal);
    d->back = new VIcon2Button(PL_PIC "pl_button_back.png", PL_PIC "pl_button_back_on.png", this);
    d->back->move(2, 5);
    d->openPackage = new VIcon2Button(PL_PIC "pl_button_openpackage.png", PL_PIC "pl_button_openpackage_on.png", this);
    d->openPackage->move(209, 5);
    d->openNFlash = new VIcon2Button(PL_PIC "pl_button_opennflash.png", PL_PIC "pl_button_opennflash_on.png", this);
    d->openNFlash->move(107, 5);
    d->openNFlash->hide();
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(288, 5);
    d->wait = new QLabel(this);
    d->wait->setMovie(QMovie(PL_PIC "pl_searching.gif"));
    d->wait->setGeometry(79, 5, 26, 26);
    d->wait->setBackgroundColor(QColor(255, 181, 49));
    d->wait->hide();
    d->up = new VIcon2Button(PL_PIC "pl_scrollup.png", PL_PIC "pl_scrollup_gry.png", this);
    d->up->move(261, 60);
    d->down = new VIcon2Button(PL_PIC "pl_scrolldown.png", PL_PIC "pl_scrolldown_gry.png", this);
    d->down->move(261, 188);
    d->items = new QList<VBarListItem>;
    d->items->setAutoDelete(TRUE);
    d->icons = new QList<QPixmap>;
    d->icons->setAutoDelete(TRUE);
    d->icons->append(new QPixmap(PL_PIC "pl_icon_diploma.png"));
    d->icons->append(new QPixmap(PL_PIC "pl_icon_pencil.png"));
    d->list = new VBarList(*d->items, this);
    d->list->setGeometry(22, 58, 220, 168);
    d->list->setIconList(d->icons);
    updateView(categories);
    connect(d->back, SIGNAL(clicked()), this, SLOT(procClose()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
    connect(d->up, SIGNAL(clicked()), d->list, SLOT(scrollUp()));
    connect(d->down, SIGNAL(clicked()), d->list, SLOT(scrollDown()));
    connect(d->list, SIGNAL(clicked(int)), this, SLOT(select(int )));
    connect(d->openPackage, SIGNAL(clicked()), this, SLOT(procOpenPkg()));
    connect(d->openNFlash, SIGNAL(clicked()), this, SLOT(procOpenNFlashClick()));
    connect(d->list, SIGNAL(helpClicked(int)), this, SLOT(procHelpClicked(int)));
}

SelectCategoryUI::~SelectCategoryUI()
{
    if (d)
        delete d;
}

void SelectCategoryUI::bindData(List<Category> *categories)
{
    QValueList<QColor> colors;
    colors << QColor(255, 102, 102);
    colors << QColor(255, 153, 51);
    colors << QColor(51, 201, 255);
    colors << QColor(255, 204, 0);
    d->items->clear();
    d->empty->hide();
    if (categories) {
        int i = 0;
        for (Category *c = categories->list->first(); c; c = categories->list->next()) {
            QColor color = colors[i % colors.count()];
            d->items->append(new VBarListItem(c->getName(), color));
            i++;
        }
    }
    if (d->items->count() == 0) {
        d->empty->raise();
        d->empty->show();
    }
}

void SelectCategoryUI::updateView(List<Category> *categories)
{
    bindData(categories);
    d->list->refresh();
}

void SelectCategoryUI::select(int index)
{
    m_control->select(index);
}

void SelectCategoryUI::procOpenPkg()
{
    m_control->selectPackage(false);
}

void SelectCategoryUI::procOpenNFlashClick()
{
    if (m_control->isSearching())
        return;
    d->wait->show();
    QTimer::singleShot(350, this, SLOT(procOpenNFlashList()));
}

void SelectCategoryUI::procOpenNFlashList()
{
    m_control->openNFlashList();
    d->wait->hide();
}

void SelectCategoryUI::procClose()
{
    m_control->closeView();
}

void SelectCategoryUI::procHelpClicked(int index)
{
    m_control->openCatHelp(index);
}

bool SelectCategoryUI::event(QEvent *e)
{
    return NMFullscreenDialog::event(e);
}
