#include "SelectPackageUI.h"

#include <VBarList.h>
#include <VIcon2Button.h>
#include <qlabel.h>
#include <qmovie.h>
#include <qtimer.h>
#include <qvaluelist.h>
#include <stdio.h>

#include "SelectPackageControl.h"

// Keeps the page open while a search is running
class SelectPackageUIEF : public QObject
{
public:
    SelectPackageUIEF(QObject *parent) : QObject(parent) {}

protected:
    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::KeyPress && ((QKeyEvent *)e)->key() == Qt::Key_Escape) {
            printf("key escape\n");
            if (parent() && parent()->inherits("SelectPackageUI"))
                return ((SelectPackageUI *)parent())->control()->isSearching();
        }
        return FALSE;
    }
};

struct SelectPackageUIPrivate
{
    ~SelectPackageUIPrivate()
    {
        if (items)
            delete items;
        if (icons)
            delete icons;
    }
    VIcon2Button *back;
    VIcon2Button *search;
    VIcon2Button *help;
    VIcon2Button *up;
    VIcon2Button *down;
    VBarList *list;
    QList<VBarListItem> *items;
    QList<QPixmap> *icons;
    QLabel *wait;
    SelectPackageUIEF *filter;
};

SelectPackageUI::SelectPackageUI(List<Package> *packages, SelectPackageControl *control, E_PL_FunctionMode mode)
    : NMFullscreenDialog(), d(0), m_control(control), m_mode(mode)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new SelectPackageUIPrivate;
    d->filter = new SelectPackageUIEF(this);
    installEventFilter(d->filter);
    d->back = new VIcon2Button(PL_PIC "pl_button_back.png", PL_PIC "pl_button_back_on.png", this);
    d->back->move(2, 5);
    d->search = new VIcon2Button(PL_PIC "pl_button_searchpackage.png", PL_PIC "pl_button_searchpackage_on.png", this);
    d->search->move(209, 5);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(288, 5);
    d->up = new VIcon2Button(PL_PIC "pl_scrollup.png", PL_PIC "pl_scrollup_gry.png", this);
    d->up->move(261, 60);
    d->down = new VIcon2Button(PL_PIC "pl_scrolldown.png", PL_PIC "pl_scrolldown_gry.png", this);
    d->down->move(261, 188);
    d->items = new QList<VBarListItem>;
    d->items->setAutoDelete(TRUE);
    d->icons = new QList<QPixmap>;
    d->icons->setAutoDelete(TRUE);
    d->wait = new QLabel(this);
    d->wait->setMovie(QMovie(PL_PIC "pl_searching.gif"));
    d->wait->setGeometry(181, 5, 26, 26);
    d->wait->setBackgroundColor(QColor(255, 181, 49));
    d->wait->hide();
    d->icons->append(new QPixmap(PL_PIC "pl_icon_diploma.png"));
    d->icons->append(new QPixmap(PL_PIC "pl_icon_pencil.png"));
    bindData(packages);
    d->list = new VBarList(*d->items, this);
    d->list->setGeometry(22, 58, 220, 168);
    d->list->setIconList(d->icons);
    connect(d->back, SIGNAL(clicked()), this, SLOT(procClose()));
    connect(d->up, SIGNAL(clicked()), d->list, SLOT(scrollUp()));
    connect(d->down, SIGNAL(clicked()), d->list, SLOT(scrollDown()));
    connect(d->list, SIGNAL(clicked(int)), this, SLOT(select(int )));
    connect(d->search, SIGNAL(clicked()), this, SLOT(procSearchClick()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
    connect(d->list, SIGNAL(helpClicked(int)), this, SLOT(procHelpClicked(int)));
}

SelectPackageUI::~SelectPackageUI()
{
    if (d)
        delete d;
}

void SelectPackageUI::bindData(List<Package> *packages)
{
    QValueList<QColor> colors;
    colors << QColor(229, 229, 229);
    colors << QColor(245, 245, 245);
    d->items->clear();
    if (packages) {
        int i = 0;
        for (Package *p = packages->list->first(); p; p = packages->list->next()) {
            if (p->getMID() == -1)
                continue;
            QColor color = colors[i % colors.count()];
            d->items->append(new VBarListItem(p->getName(), color));
            i++;
        }
    }
}

void SelectPackageUI::updateView(List<Package> *packages)
{
    bindData(packages);
    d->list->refresh();
}

void SelectPackageUI::select(int index)
{
    m_control->select(index);
}

void SelectPackageUI::procSearchClick()
{
    if (m_control->isSearching())
        return;
    d->wait->show();
    QTimer::singleShot(150, this, SLOT(procSearch()));
}

void SelectPackageUI::procSearch()
{
    m_control->searchPackage();
    d->wait->hide();
}

void SelectPackageUI::procClose()
{
    m_control->closeView();
}

void SelectPackageUI::procHelpClicked(int index)
{
    m_control->openPkgHelp(index);
}

bool SelectPackageUI::event(QEvent *e)
{
    return NMFullscreenDialog::event(e);
}
