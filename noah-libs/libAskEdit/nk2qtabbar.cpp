// NK2QTabBar: Qt 2.3.10's QTabBar with pictures instead of texts, twelve to a page (libAskEdit.so).
// After qtabbar.cpp of Qt/Embedded 2.3.10, Copyright (C) 1992-2000 Trolltech AS (GPL).
#include "nk2qtabbar.h"
#include "askeditconst.h"
#include "picturedata.h"

#include <qaccel.h>
#include <qapplication.h>
#include <qbitmap.h>
#include <qiconset.h>
#include <qpainter.h>
#include <qtabbar.h>
#include <qtoolbutton.h>

const int TABS_PER_PAGE = 12;
const int PICTURE_WIDTH = 24;
const int PICTURE_HEIGHT = 21;

static QColor selectedColor("#3975D6");

struct NK2QTabPrivate
{
    int id;
    int focus;
    QAccel *a;
    NK2QTabBar::Shape s;
    QToolButton *rightB;
    QToolButton *leftB;
    bool scrolls;
};

NK2QTab::~NK2QTab()
{
}

NK2QTabBar::NK2QTabBar(QWidget *parent, const char *name)
    : QWidget(parent, name, WRepaintNoErase | WResizeNoErase)
{
    page = 0;
    d = new NK2QTabPrivate;
    d->id = 0;
    d->focus = 0;
    d->a = new QAccel(this, "tab accelerators");
    d->s = RoundedAbove;
    d->scrolls = FALSE;

    QIconSet left;
    left.setPixmap(QPixmap(qembed_findData("png/tbleft.png")), QIconSet::Automatic, QIconSet::Normal);
    left.setPixmap(QPixmap(qembed_findData("png/tbleft_clk.png")), QIconSet::Automatic, QIconSet::Active);
    left.setPixmap(QPixmap(qembed_findData("png/tbleft_gry.png")), QIconSet::Automatic, QIconSet::Disabled);
    QIconSet right;
    right.setPixmap(QPixmap(qembed_findData("png/tbright.png")), QIconSet::Automatic, QIconSet::Normal);
    right.setPixmap(QPixmap(qembed_findData("png/tbright_clk.png")), QIconSet::Automatic, QIconSet::Active);
    right.setPixmap(QPixmap(qembed_findData("png/tbright_gry.png")), QIconSet::Automatic, QIconSet::Disabled);
    if (left.pixmap(QIconSet::Automatic, QIconSet::Normal).isNull() || right.pixmap(QIconSet::Automatic, QIconSet::Normal).isNull()) {
        d->leftB = new QToolButton(LeftArrow, this);
        d->rightB = new QToolButton(RightArrow, this);
    } else {
        d->leftB = new QToolButton(this);
        d->rightB = new QToolButton(this);
        d->leftB->setOffIconSet(left);
        d->leftB->setAutoRepeat(TRUE);
        d->rightB->setOffIconSet(right);
        d->rightB->setAutoRepeat(TRUE);
    }
    connect(d->leftB, SIGNAL(clicked()), this, SLOT(scrollTabs()));
    d->leftB->hide();
    connect(d->rightB, SIGNAL(clicked()), this, SLOT(scrollTabs()));
    d->rightB->hide();
    l = new QList<NK2QTab>;
    lstatic = new QList<NK2QTab>;
    lstatic->setAutoDelete(TRUE);
    setFocusPolicy(TabFocus);
    setSizePolicy(QSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed));
    connect(d->a, SIGNAL(activated(int)), this, SLOT(setCurrentTab(int)));
}

NK2QTabBar::~NK2QTabBar()
{
    delete d;
    d = 0;
    delete l;
    l = 0;
    delete lstatic;
    lstatic = 0;
}

int NK2QTabBar::addTab(NK2QTab *newTab)
{
    return insertTab(newTab);
}

int NK2QTabBar::insertTab(NK2QTab *newTab, int index)
{
    newTab->id = d->id++;
    l->insert(0, newTab);
    if (index < 0 || index > int(lstatic->count()))
        lstatic->append(newTab);
    else
        lstatic->insert(index, newTab);
    layoutTabs();
    updateArrowButtons();
    makeVisible(tab(currentTab()));
    int p = QAccel::shortcutKey(newTab->label);
    if (p)
        d->a->insertItem(p, newTab->id);
    return newTab->id;
}

void NK2QTabBar::removeTab(NK2QTab *t)
{
    l->remove(t);
    lstatic->remove(t);
    layoutTabs();
    updateArrowButtons();
    makeVisible(tab(currentTab()));
    update();
}

void NK2QTabBar::setTabEnabled(int id, bool enabled)
{
    NK2QTab *t;
    for (t = l->first(); t; t = l->next()) {
        if (t && t->id == id) {
            if (t->enabled != enabled) {
                t->enabled = enabled;
                d->a->setItemEnabled(t->id, enabled);
                QRect r(t->r);
                if (!enabled && id == currentTab()) {
                    QPoint p1(t->r.center()), p2;
                    int m = 2147483647;
                    int distance;
                    // look for the closest enabled tab - measure the
                    // distance between the centers of the two tabs
                    for (NK2QTab *n = l->first(); n; n = l->next()) {
                        if (n->enabled) {
                            p2 = n->r.center();
                            distance = (p2.x() - p1.x()) * (p2.x() - p1.x()) +
                                       (p2.y() - p1.y()) * (p2.y() - p1.y());
                            if (distance < m) {
                                t = n;
                                m = distance;
                            }
                        }
                    }
                    if (t->enabled) {
                        r = r.unite(t->r);
                        l->append(l->take(l->findRef(t)));
                        emit selected(t->id);
                    }
                }
                updateMask();
                repaint(r);
            }
            return;
        }
    }
}

bool NK2QTabBar::isTabEnabled(int id) const
{
    NK2QTab *t;
    for (t = l->first(); t; t = l->next()) {
        if (t && t->id == id)
            return t->enabled;
    }
    return FALSE;
}

QSize NK2QTabBar::sizeHint() const
{
    NK2QTab *t = l->first();
    if (t) {
        QRect r(t->r);
        while ((t = l->next()) != 0)
            r = r.unite(t->r);
        return r.size().expandedTo(QApplication::globalStrut());
    } else {
        return QSize(0, 0).expandedTo(QApplication::globalStrut());
    }
}

QSize NK2QTabBar::minimumSizeHint() const
{
    return QSize(d->rightB->sizeHint().width() * 2 + 75, sizeHint().height());
}

QSizePolicy NK2QTabBar::sizePolicy() const
{
    return QWidget::sizePolicy();
}

void NK2QTabBar::paint(QPainter *p, NK2QTab *t, bool) const
{
    if (t->pix.isNull())
        t->pix.load(qembed_findData((SYMBOL_SYS_PATH + t->name + ".png").latin1()));
    QRect r(t->r);
    p->setFont(font());

    int iw = PICTURE_WIDTH;
    int ih = PICTURE_HEIGHT;
    if (!t->label.isEmpty())
        iw += 2;
    int w = iw + p->fontMetrics().width(t->label) + 4 + style().pixelMetric(QStyle::TabHMargin);
    int h = QMAX(p->fontMetrics().height() + 4, ih);
    paintLabel(p, QRect(r.left() + (r.width() - w) / 2,
                        r.top() + (r.height() - h) / 2,
                        w, h), t, t->id == keyboardFocusTab());
}

void NK2QTabBar::paintLabel(QPainter *p, const QRect &br, NK2QTab *t, bool) const
{
    QPixmap pixmap = t->pix;
    p->drawPixmap(br.left() + 6, br.center().y() - 10, pixmap);
    if (currentTab() == t->id) {
        QPen pen = p->pen();
        p->setPen(selectedColor);
        p->drawRect(br.left() + 6, br.center().y() - 9, 24, 20);
        p->setPen(pen);
    }
}

void NK2QTabBar::updateMask()
{
    if (!autoMask())
        return;

    QBitmap bm(size());
    bm.fill(color0);

    QPainter p;
    p.begin(&bm, this);
    p.setBrush(color1);
    p.setPen(color1);

    // RE: vendor: the style gets an NK2QTab as a QTab, whose members lie elsewhere.
    NK2QTab *t;
    t = l->first();
    do {
        NK2QTab *n = l->next();
        if (t)
            style().drawTabMask(&p, (QTabBar *)this, (QTab *)t, n == 0);
        t = n;
    } while (t != 0);

    p.end();

    setMask(bm);
}

void NK2QTabBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);

    if (backgroundMode() == X11ParentRelative) {
        erase();
    } else {
        if (!testWState(WState_GlobalBrushOrigin))
            p.setBrushOrigin(rect().bottomLeft());
        p.fillRect(0, 0, width(), height(),
                   QBrush(colorGroup().brush(QColorGroup::Background)));
    }

    start = page * TABS_PER_PAGE;
    stop = page * TABS_PER_PAGE + TABS_PER_PAGE - 1;
    int last = lstatic->count() - 1;
    if (stop > last)
        stop = last;
    if (stop < start) {
        stop = 0;
        start = 0;
        return;
    }
    resetTabRect();
    for (int i = start; i <= stop; i++) {
        NK2QTab *t = lstatic->at(i);
        if (t) {
            if (t->pix.isNull())
                t->pix.load(qembed_findData((SYMBOL_SYS_PATH + t->name + ".png").latin1()));
            paint(&p, t, i == last);
        }
    }
}

NK2QTab *NK2QTabBar::selectTab(const QPoint &p) const
{
    NK2QTab *selected = 0;
    for (int i = start; i <= stop; i++) {
        NK2QTab *t = lstatic->at(i);
        if (t && t->r.contains(p)) {
            selected = t;
            break;
        }
    }
    return selected;
}

void NK2QTabBar::mousePressEvent(QMouseEvent *e)
{
    if (e->button() != LeftButton)
        return;
    NK2QTab *t = selectTab(e->pos());
    if (t != 0 && t == selectTab(e->pos()) && t->enabled) {
        setCurrentTab(t);
        emit clicked();
    }
}

void NK2QTabBar::mouseReleaseEvent(QMouseEvent *)
{
}

void NK2QTabBar::show()
{
    //  ensures that one tab is selected.
    NK2QTab *t = l->last();
    QWidget::show();
    if (t)
        emit selected(t->id);
}

int NK2QTabBar::currentTab() const
{
    const NK2QTab *t = l->getLast();
    return t ? t->id : -1;
}

void NK2QTabBar::setCurrentTab(int id)
{
    setCurrentTab(tab(id));
}

void NK2QTabBar::setCurrentTab(NK2QTab *tab)
{
    if (tab && l) {
        if (l->last() == tab)
            return;
        QRect r = l->last()->r;
        if (l->findRef(tab) >= 0)
            l->append(l->take());

        d->focus = tab->id;

        updateMask();
        if (tab->r.intersects(r)) {
            repaint(r.unite(tab->r));
        } else {
            repaint(r);
            repaint(tab->r);
        }
        makeVisible(tab);
        emit selected(tab->id);
    }
}

int NK2QTabBar::keyboardFocusTab() const
{
    return hasFocus() ? d->focus : -1;
}

void NK2QTabBar::keyPressEvent(QKeyEvent *e)
{
    //   The right and left arrow keys move a selector, the spacebar
    //   makes the tab with the selector active.  All other keys are
    //   ignored.
    int old = d->focus;
    if (e->key() == Key_Left) {
        // left - skip past any disabled ones
        if (d->focus > 0) {
            NK2QTab *t = lstatic->last();
            while (t && t->id != d->focus)
                t = lstatic->prev();
            do {
                t = lstatic->prev();
            } while (t && !t->enabled);
            if (t)
                d->focus = t->id;
        }
        if (d->focus < 0)
            d->focus = old;
    } else if (e->key() == Key_Right) {
        NK2QTab *t = lstatic->first();
        while (t && d->focus != t->id)
            t = lstatic->next();
        do {
            t = lstatic->next();
        } while (t && !t->enabled);

        if (t)
            d->focus = t->id;
        if (d->focus >= d->id)
            d->focus = old;
    } else {
        // other keys - ignore
        e->ignore();
        return;
    }

    // if the focus moved, repaint and signal
    if (old != d->focus) {
        setCurrentTab(d->focus);
    }
}

NK2QTab *NK2QTabBar::tab(int id)
{
    NK2QTab *t;
    for (t = l->first(); t; t = l->next())
        if (t && t->id == id)
            return t;
    return 0;
}

int NK2QTabBar::count() const
{
    return l->count();
}

QList<NK2QTab> *NK2QTabBar::tabList()
{
    return l;
}

NK2QTabBar::Shape NK2QTabBar::shape() const
{
    return d ? d->s : RoundedAbove;
}

void NK2QTabBar::setShape(Shape s)
{
    if (!d || d->s == s)
        return;
    d->s = s;
    updateMask();
    update();
}

void NK2QTabBar::layoutTabs()
{
    if (lstatic->isEmpty())
        return;
    int hframe, vframe, overlap;
    style().tabbarMetrics((QTabBar *)this, hframe, vframe, overlap);
    QFontMetrics fm = fontMetrics();
    int x = 0;
    QRect r;
    NK2QTab *t;
    for (t = lstatic->first(); t; t = lstatic->next()) {
        int lw = fm.width(t->label);
        int iw = PICTURE_WIDTH;
        int ih = PICTURE_HEIGHT;
        if (!t->label.isNull())
            iw += 2;
        int h = QMAX(fm.height(), ih);
        h = QMAX(h, QApplication::globalStrut().height());
        t->r.setRect(x, 0, iw + 2, PICTURE_HEIGHT);
        x += t->r.width() - overlap;
        r = r.unite(t->r);
    }
    for (t = lstatic->first(); t; t = lstatic->next())
        t->r.setHeight(r.height());
}

// The places of the tabs of the page that is shown.
void NK2QTabBar::resetTabRect()
{
    if (lstatic->isEmpty())
        return;
    int hframe, vframe, overlap;
    style().tabbarMetrics((QTabBar *)this, hframe, vframe, overlap);
    QFontMetrics fm = fontMetrics();
    int x = 0;
    QRect r;
    int i;
    for (i = start; i <= stop; i++) {
        NK2QTab *t = lstatic->at(i);
        if (t) {
            int iw = PICTURE_WIDTH;
            int ih = PICTURE_HEIGHT;
            if (!t->label.isNull())
                iw += 2;
            int h = QMAX(fm.height(), ih);
            h = QMAX(h, QApplication::globalStrut().height());
            t->r.setRect(x, 0, iw + 2, PICTURE_HEIGHT);
            x += t->r.right() - t->r.left() - overlap + 2;
            r = r.unite(t->r);
        }
    }
    for (i = start; i <= stop; i++) {
        NK2QTab *t = lstatic->at(i);
        if (t)
            t->r.setHeight(r.height());
    }
}

void NK2QTabBar::styleChange(QStyle &old)
{
    layoutTabs();
    QWidget::styleChange(old);
}

void NK2QTabBar::focusInEvent(QFocusEvent *)
{
    NK2QTab *t = l->first();
    for (; t; t = l->next()) {
        if (t->id == d->focus) {
            QPainter p;
            p.begin(this);
            QRect r = t->r;
            p.setFont(font());

            int iw = PICTURE_WIDTH;
            int ih = PICTURE_HEIGHT;
            if (!t->label.isEmpty())
                iw += 2;
            int w = iw + p.fontMetrics().width(t->label) + 4 + style().pixelMetric(QStyle::TabHMargin);
            int h = QMAX(p.fontMetrics().height() + 4, ih);
            paintLabel(&p, QRect(r.left() + (r.width() - w) / 2,
                                 r.top() + (r.height() - h) / 2,
                                 w, h), t, TRUE);
            p.end();
        }
    }
}

void NK2QTabBar::focusOutEvent(QFocusEvent *)
{
    NK2QTab *t = l->first();
    for (; t; t = l->next()) {
        if (t->id == d->focus) {
            QPainter p;
            p.begin(this);
            p.setBrushOrigin(rect().bottomLeft());
            QRect r = t->r;
            p.setFont(font());

            int iw = PICTURE_WIDTH;
            int ih = PICTURE_HEIGHT;
            if (!t->label.isEmpty())
                iw += 2;
            int w = iw + p.fontMetrics().width(t->label) + 4 + style().pixelMetric(QStyle::TabHMargin);
            int h = QMAX(p.fontMetrics().height() + 4, ih);
            p.fillRect(QRect(r.left() + (r.width() - w) / 2 - 1,
                             r.top() + (r.height() - h) / 2 - 1,
                             w + 2, h + 2), colorGroup().brush(QColorGroup::Background));
            style().drawTab(&p, (QTabBar *)this, (QTab *)t, TRUE);
            paintLabel(&p, QRect(r.left() + (r.width() - w) / 2,
                                 r.top() + (r.height() - h) / 2,
                                 w, h), t, FALSE);
            p.end();
        }
    }
}

void NK2QTabBar::resizeEvent(QResizeEvent *)
{
    const int arrowWidth = 16;
    d->rightB->setGeometry(width() - arrowWidth, 0, arrowWidth, height());
    d->leftB->setGeometry(width() - 2 * arrowWidth, 0, arrowWidth, height());
    layoutTabs();
    updateArrowButtons();
    makeVisible(tab(currentTab()));
}

void NK2QTabBar::scrollTabs()
{
    if (sender() == d->leftB) {
        if (page > 0)
            page--;
    } else if (sender() == d->rightB) {
        if (page * TABS_PER_PAGE + TABS_PER_PAGE < lstatic->count() - 1)
            page++;
    }
    setCurrentTab(page * TABS_PER_PAGE);
}

void NK2QTabBar::makeVisible(NK2QTab *)
{
    update();
    updateArrowButtons();
}

void NK2QTabBar::updateArrowButtons()
{
    d->scrolls = TRUE;
    d->leftB->setEnabled(page > 0);
    d->rightB->setEnabled(page * TABS_PER_PAGE + TABS_PER_PAGE < lstatic->count() - 1);
    d->leftB->show();
    d->rightB->show();
}
