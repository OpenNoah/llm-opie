/* vlfilebrowser.cpp: the browser for the experiments in a lab package. */
#include "vlfilebrowser.h"
#include "vlcpub.h"
#include <qheader.h>
#include "vlinstructor.h"  /* the ITEM path opens the instructor */
#include <qpopupmenu.h>
#include <qnamespace.h>   /* qDebug */


VLFileBrowser::VLFileBrowser(VLPackage* pkg, QWidget* parent,
                             const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    m_pkg = pkg;
    initUI();
    loadItem(m_root);
}

VLFileBrowser::~VLFileBrowser()
{
    m_pkg->umountISO();
}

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
        m_upButton = new NK2SkinButton(customBar(), vlcLoadPixmap(normal), vlcLoadPixmap(clicked), vlcLoadPixmap(gray), tr(texts[i]));
        connect(m_upButton, SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void VLFileBrowser::procTitleButtonClicked()
{
    qDebug("%s", "procTitleButtonClicked");
    typedef void (VLFileBrowser::*Fn)();
    static Fn fn[] = { &VLFileBrowser::procUp, &VLFileBrowser::procEnter };     /* only the first is used */
    for (int i = 0; i < 1; i++) {
        if (sender() == m_upButton) {
            (this->*fn[i])();
            break;
        }
    }
}

void VLFileBrowser::keyPressEvent(QKeyEvent* e)
{
    if (!e)
        return;
    if (e->key() == 4096 || e->key() == 4100)
        procUp();
    else
        NK2Dialog::keyPressEvent(e);
}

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

    if (QString(m_root.m_strTag) != "item") {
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
        return;

    QList<VLNodeItem> unused;

    if (m_pkg->getItemListByNode(node, m_items) && m_items.count()) {
        QListViewItem* prev = 0;
        for (uint i = 0; i < m_items.count(); i++) {
            FileIconItem* item = new FileIconItem(m_items.at(i), m_view, prev);
            m_view->ensureItemVisible(item);
            prev = item;
        }
    }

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

