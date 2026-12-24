/* vlfilebrowser.cpp: the browser for the experiments in a lab package. */
#include "vlfilebrowser.h"

#include <qheader.h>
#include "vlinstructor.h"  /* the ITEM path opens the instructor */
#include <qnamespace.h>   /* qDebug */

/* C1 @0x4dc2c8 (432 B) — INSTRUCTION-LEVEL (header documents the
 * vendor sequence):
 *   NK2Dialog(parent, name, 1, true, 0) — the vendor's mangled ctor
 *   takes (QWidget*, char const*, char, bool, uint); ours takes
 *   (uint flags, bool, uint) — same values at the same positions.
 *   vtable stores: [this] = _ZTV+8, [this+36] = _ZTV+452,
 *   [this+168] = _ZTV+496 — compiler-generated for the conforming
 *   single-inheritance form (the vendor's secondary/tertiary vptr
 *   stores belong to the nk2 MI pattern — documented, not reproduced,
 *   same call as NK2MessageBox's secondary vtable).
 *   Members: the QList<VLNodeItem> at +248 (QGList ctor + the
 *   QList<VLNodeItem> vtable) and the VLNodeItem root at +280 (the
 *   DEFAULT ctor — the ""×3 asymmetry) are compiler-generated member
 *   inits; m_pkg = the ctor's first arg (@0x4dc370).
 *   Then initUI() (@0x4dc374) and loadItem(m_root) (@0x4dc38c). */
VLFileBrowser::VLFileBrowser(VLPackage* pkg, QWidget* parent,
                             const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    /* No m_upButton/m_view zeroing in the vendor (Ghidra, 2026-12-18):
     * initUI() assigns both. */
    m_pkg = pkg;
    initUI();
    loadItem(m_root);
}

VLFileBrowser::~VLFileBrowser()
{
    /* D1 @0x4dbfb4 (2026-12-18; was empty): unmount the package's ISO
     * (m_pkg +244, no null check), then the members/base */
    m_pkg->umountISO();
}

/* initUI @0x4da374 (520 B) — CALL-FLOW-LEVEL (round 6b), decoded:
 *   setCaption(tr("实验范例浏览"))   (@0x5cf8bc — the title "实验范例浏览"
 *                                    "Experiment Example Browser"; the
 *                                    vendor calls vtable[30] directly —
 *                                    the virtual lands the same)
 *   setFixedSize(320, 240)            (@0x4da418 — the browser's fixed size)
 *   initTitleWidgets()                (@0x4da434)
 *   m_view = new QListView(this, 0)   (@0x4da44c: new(196) = sizeof
 *                                      (QListView) + QListView(parent, name);
 *                                      member +240 @0x4da488)
 *   m_view->move(0, 0)                (@0x4da484: vtable[47] =
 *                                      QWidget::move(int,int))
 *   m_view->setFixedSize(320, 214)    (@0x4da4a0)
 *   initIconView()                    (@0x4da4b8)
 * The tail (@0x4da4e4+) = QString cleanup + exception path. */
void VLFileBrowser::initUI()
{
    setCaption(tr("\xca\xb5\xd1\xe9\xb7\xb6\xc0\xfd\xe4\xaf\xc0\xc0"));  /* GBK "实验范例浏览" */
    setFixedSize(320, 240);
    initTitleWidgets();
    m_view = new QListView(this, 0);
    m_view->move(0, 0);
    m_view->setFixedSize(320, 214);
    initIconView();
}

/* initIconView @0x4d99dc (568 B) — INSTRUCTION-LEVEL (round 6b):
 *   setFocusProxy(m_view)             (@0x4d9a08: vtable[37] on the box)
 *   m_view->header()->hide()          (@0x4d9a28 QListView::header() +
 *                                      vtable[40] = hide — the header
 *                                      is hidden; addColumn supplies the
 *                                      visible column)
 *   m_view->addColumn("Name", -1)     (@0x4d9a64: vtable[140] =
 *                                      QListView::addColumn(QString const&,
 *                                      int); "Name" @0x5cfd30)
 *   m_view->setAllColumnsShowFocus(1) (@0x4d9ae0: vtable[152])
 *   m_view->setColumnWidth(0, 300)    (@0x4d9b00: vtable[144])
 *   m_view->setSelectionMode(Single)  (@0x4d9b18: the imported
 *                                      QListView::setSelectionMode, 0 =
 *                                      Single per qlistview.h:247)
 *   m_view->setSorting(-1, true)      (@0x4d9b38: vtable[155])
 *   connect(m_view, SIGNAL(clicked(QListViewItem*)), this,
 *           SLOT(procIconViewItemClicked(QListViewItem*)))
 *                                      (@0x4d9b54: "2clicked(QListViewItem*)"
 *                                       @0x5cf68c / "1procIconViewItemClicked
 *                                       (QListViewItem*)" @0x5cfd38)
 *   connect(m_view, SIGNAL(returnPressed(QListViewItem*)), this,
 *           SLOT(procIconViewItemClicked(QListViewItem*)))
 *                                      (@0x4d9b74: "2returnPressed(...)"
 *                                       @0x5cf6cc — the Enter key routes
 *                                       to the SAME slot) */
void VLFileBrowser::initIconView()
{
    setFocusProxy(m_view);
    m_view->header()->hide();
    m_view->addColumn("Name", -1);
    m_view->setAllColumnsShowFocus(true);
    m_view->setColumnWidth(0, 300);
    m_view->setSelectionMode(QListView::Single);
    m_view->setSorting(-1, true);
    connect(m_view, SIGNAL(clicked(QListViewItem *)),
            this, SLOT(procIconViewItemClicked(QListViewItem *)));
    connect(m_view, SIGNAL(returnPressed(QListViewItem *)),
            this, SLOT(procIconViewItemClicked(QListViewItem *)));
    /* the spelling "QListViewItem *" (with the space) is the vendor's
     * literal; Qt 2 strips whitespace when matching */
}

void VLFileBrowser::initTitleWidgets()
{
    static const char* names[] = { "up" };
    static const char* texts[] = { "\xcf\xf2\xc9\xcf" };
    QString normal, clicked, gray;
    for (int i = 0; i < 1; i++) {
        normal = clicked = gray = names[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_upButton = new NK2SkinButton(customBar(), vlmLoadPixmap(normal), vlmLoadPixmap(clicked), vlmLoadPixmap(gray), tr(texts[i]));
        connect(m_upButton, SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

/* procTitleButtonClicked @0x4d9930 (172 B) — INSTRUCTION-LEVEL (round
 * 6d):
 *   qDebug("%s", "procTitleButtonClicked")   (@0x5cfd90 + "%s"
 *                                             @0x5cff5c)
 *   if ([box+32] == m_upButton)              (@0x4d996c-0x4d997c —
 *                                             the NK2Dialog clicked-
 *                                             title-widget field, our
 *                                             m_titleClicked)
 *       tail procUp(box)                     (via the {func,X} pair
 *                                             @0x63CB58 = {procUp, 0}:
 *                                             X = 0 → the vendor's
 *                                             generic dispatcher
 *                                             tail-calls procUp(box);
 *                                             the X&1 indirection
 *                                             ([[box+X>>1]+func][0])
 *                                             is vestigial — it would
 *                                             fault with the shipped
 *                                             data)
 *   else: plain return. */
void VLFileBrowser::procTitleButtonClicked()
{
    qDebug("%s", "procTitleButtonClicked");
    /* vendor [this+32] = QObject::sigSender: the inline sender()
     * (2026-12-18; was a never-set m_titleClicked, so this never fired) */
    /* The vendor calls through a pointer-to-member-function held in
     * .data.rel.ro (8 B, no symbol: {&VLFileBrowser::procUp, 0}) and tests its
     * virtual bit at run time; a function-local static const PMF gives
     * that (2026-12-18). The vendor branches to a shared epilogue where
     * ours duplicates it (block layout only). */
    typedef void (VLFileBrowser::*Fn)();
    static Fn fn[] = { &VLFileBrowser::procUp, &VLFileBrowser::procEnter };     /* only the first is used */
    for (int i = 0; i < 1; i++) {
        if (sender() == m_upButton) {
            (this->*fn[i])();
            break;
        }
    }
}

/* keyPressEvent @0x4db61c (84 B) — INSTRUCTION-LEVEL (round 6d):
 *   if (!e) return;                          (@0x4db628 → 0x4db668 jr ra)
 *   key = e->key()
 *   if (key == 4096 (Key_Escape) || 4100 (Key_Return))
 *       procUp();                            (@0x4db63c/0x4db64c →
 *                                             0x4db65c tail)
 *   else NK2Dialog::keyPressEvent(e);        (@0x4db648 — the vendor
 *                                             tails the NK2Dialog impl;
 *                                             ours now does too (keyPressBase folded in, 2026-12-18) —
 *                                             no virtual-recursion) */
void VLFileBrowser::keyPressEvent(QKeyEvent* e)
{
    if (!e)
        return;
    if (e->key() == 4096 || e->key() == 4100)
        procUp();
    else
        NK2Dialog::keyPressEvent(e);
}

/* procEnter @0x4dbbd4 (136 B) — INSTRUCTION-LEVEL (round 6d):
 *   it = m_view->currentItem()               (@0x4dbbf0)
 *   if (!it) { it = m_view->firstChild();    (@0x4dbc34)
 *              if (!it) return; }            (@0x4dbc4c)
 *   tail procIconViewItemClicked(it)         (@0x4dbc18-0x4dbc2c) */
void VLFileBrowser::procEnter()
{
    QListViewItem* it = m_view->currentItem();
    if (!it) {
        it = m_view->firstChild();
        if (!it)
            return;
    }
    procIconViewItemClicked(it);
}

/* the vendor's shared "current node" tracker — .bss QDomNode @0x647ea4
 * (written by procIconViewItemClicked's dir path @0x4db9bc and by
 * procUp @0x4db460; read in loadItem's isNull-gate region @0x4daa64) */
static QDomNode g_vlCurrentNode;

void VLFileBrowser::procUp()
{
    g_vlCurrentNode = m_root.node();
    if (g_vlCurrentNode.toElement().tagName() == "root") {   /* temps die before the branch */
        g_vlCurrentNode = QDomNode();
        accept();
        return;
    }
    QDomNode parent = m_root.node().parentNode();   /* virtual (vptr+24) */
    if (parent.isNull())
        accept();
    else {
        m_root.setNode(parent);
        loadItem(m_root);
    }
}

void VLFileBrowser::procIconViewItemClicked(QListViewItem* item)
{
    if (!item)
        return;

    QDomNode node = ((FileIconItem*)item)->nodeItem()->m_node;
    m_root.setNode(node);

    if (QString(m_root.m_strTag) != "item") {   /* the vendor compares a copy (0x4db6e0) */
        g_vlCurrentNode = QDomNode();
        loadItem(m_root);
    } else {
        QString labPath = m_pkg->m_strMountDir;
        labPath += "/";
        labPath += m_root.dirPath();
        VLInstructor ins(labPath, true, m_pkg, this, "vlinstructor");
        ins.exec();
        QDomNode up = ((FileIconItem*)item)->nodeItem()->node().parentNode();
        m_root.setNode(up);
    }
}

void VLFileBrowser::loadItem(VLNodeItem& node)
{
    m_view->clear();

    if (!m_pkg)
        return;              /* vendor: tail cleanup path @0x4dab40 */

    QList<VLNodeItem> unused;   /* sp+68: built and destroyed, never used */

    /* 0x4da990-0x4daa30 (2026-12-18): gated on the return value and the
     * count; index loop with at(i) */
    if (m_pkg->getItemListByNode(node, m_items) && m_items.count()) {
        QListViewItem* prev = 0;
        for (uint i = 0; i < m_items.count(); i++) {
            FileIconItem* item = new FileIconItem(m_items.at(i), m_view, prev);
            m_view->ensureItemVisible(item);
            prev = item;
        }
    }

    /* 0x4daa38-0x4daafc (2026-12-18): nothing more for an empty view; a
     * null tracker selects the first item and scrolls to the top */
    if (m_view->childCount() > 0) {
        if (g_vlCurrentNode.isNull()) {
            m_view->setCurrentItem(m_view->firstChild());
            m_view->setSelected(m_view->firstChild(), TRUE);
            m_view->verticalScrollBar()->setValue(0);
        } else {

            QListViewItem* s2 = m_view->firstChild();
            VLNodeItem curNode(g_vlCurrentNode);
            for (; s2; s2 = s2->nextSibling()) {
                VLNodeItem* in = ((FileIconItem*)s2)->nodeItem();
                if (in->tag() == curNode.tag() &&
                    in->name() == curNode.name() &&
                    in->dir() == curNode.dir()) {
                    m_view->setCurrentItem(s2);
                    m_view->setSelected(s2, TRUE);
                    m_view->verticalScrollBar()->setValue(m_view->itemPos(s2));
                    break;
                }
            }
            if (!m_view->currentItem()) {      /* no s2 test (a found item is current) */
                m_view->setCurrentItem(m_view->firstChild());
                m_view->setSelected(m_view->firstChild(), TRUE);
                m_view->verticalScrollBar()->setValue(0);
            }
        }
    }
}

