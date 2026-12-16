/* VLFileBrowser — reconstruction (round 6a, 2026-12-16).
 *
 * Class skeleton + ctor INSTRUCTION-LEVEL; the method bodies land in
 * rounds 6b+ (full vendor map + C1 decode in vlfilebrowser.h).
 */

#include "vlfilebrowser.h"

#include <qheader.h>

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
    m_upButton = 0;
    m_view = 0;
    m_pkg = pkg;
    initUI();
    loadItem(m_root);
}

/* D1 @0x4dbe0c (420 B) / D0 @0x4dbfb0 (396 B) — PENDING [skeleton]:
 * the member cleanup list comes with 6b. The QList<VLNodeItem> and
 * the VLNodeItem root are compiler-managed members here (no leak). */
VLFileBrowser::~VLFileBrowser()
{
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
    setCaption(tr("实验范例浏览"));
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
    connect(m_view, SIGNAL(clicked(QListViewItem*)),
            this, SLOT(procIconViewItemClicked(QListViewItem*)));
    connect(m_view, SIGNAL(returnPressed(QListViewItem*)),
            this, SLOT(procIconViewItemClicked(QListViewItem*)));
}

/* initTitleWidgets @0x4d9c14 (1888 B) — CALL-FLOW-LEVEL (round 6b).
 * The UP button (@0x4d9ddc-0x4d9f60):
 *   parent = customBar()              (NK2Dialog::customBar() @0x439e88
 *                                      — the MyToolBar* at NK2Dialog +220)
 *   pixmaps = vleLoadPixmap("up"), vleLoadPixmap("up_clk"),
 *             vleLoadPixmap("up_gry") (@0x4d9dfc-0x4d9e3c — the name
 *                                      strings via += "_clk" @0x5ccf34 /
 *                                      "_gry" @0x5ccf40 onto "up"
 *                                      @0x5cfd64; vleLoadPixmap @0x522240
 *                                      (1216 B) is the VLE-side loader —
 *                                      skeleton pending)
 *   caption = tr("向上")              (@0x5cfd68 — VLFileBrowser::tr!)
 *   m_upButton = new NK2SkinButton(256 B)  (@0x4d9e68; the ctor ODR
 *                                      mismatch — four stack words written,
 *                                      a4-a6 never set — documented in
 *                                      nk2skinbutton.h)
 *   member +236                       (@0x4d9eb4)
 *   connect(m_upButton, SIGNAL(clicked()), this,
 *           SLOT(procTitleButtonClicked()))
 *                                      (@0x4d9f40: "2clicked()" @0x5cb764 /
 *                                       "1procTitleButtonClicked()"
 *                                       @0x5cecc0)
 * The rest of the 1888 B = the QString cleanup + the makeSharedNull
 * fallback paths (@0x4da09c+ — the [0x6467d4] shared-null guards). */
void VLFileBrowser::initTitleWidgets()
{
    m_upButton = new NK2SkinButton(customBar(),
                                   vleLoadPixmap(QString("up")),
                                   vleLoadPixmap(QString("up_clk")),
                                   vleLoadPixmap(QString("up_gry")),
                                   tr("向上"));
    connect(m_upButton, SIGNAL(clicked()),
            this, SLOT(procTitleButtonClicked()));
}

/* PENDING [skeletons] — vendor addresses/sizes:
 *   procUp             @0x4db344  (728 B)
 *   procEnter          @0x4dbbd4  (136 B)
 *   keyPressEvent      @0x4db61c   (84 B)
 *   procTitleButtonClicked @0x4d9930 (172 B)
 *   procIconViewItemClicked @0x4db670 (1380 B) */
void VLFileBrowser::procUp()
{
}

void VLFileBrowser::procEnter()
{
}

void VLFileBrowser::keyPressEvent(QKeyEvent*)
{
}

void VLFileBrowser::procTitleButtonClicked()
{
}

void VLFileBrowser::procIconViewItemClicked(QListViewItem*)
{
}

/* loadItem(VLNodeItem&) @0x4da8e4 (2656 B) — PENDING [structure
 * decoded, header]: the icon-view rebuild from the XML tree — QGList
 * local + QListView::ensureItemVisible/childCount/firstChild walks +
 * verticalScrollBar/setValue + the QList<T>::clear quirk slot
 * [0x644d9c] + QString copy/== ×6/×4 + currentItem/itemPos +
 * operator delete. The 6b round lights up getItemListByNode/
 * parseTagConfig together with this. */
void VLFileBrowser::loadItem(VLNodeItem&)
{
}

#include "vlfilebrowser.moc"