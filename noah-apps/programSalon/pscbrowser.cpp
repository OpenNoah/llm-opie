#include <qdir.h>
#include "pssourceinfo.h"
#include "psreader.h"
#include "pscbrowser.h"
#include <qfile.h>
#include <qheader.h>
#include "nk2skinbutton.h"
#include "programsalon.h"
#include "nk2tabbar.h"          // not needed; with it the compiler makes the same code as the vendor's
#include <stdio.h>

class PSCListViewItem : public QListViewItem
{
public:
    // type 0: a folder; 1: a sample program
    PSCListViewItem(QString name, int type, QListView *view, QListViewItem *after)
        : QListViewItem(view, after)
    {
        m_name = name;
        m_type = type;
        if (m_type == 1) {
            if (m_name.right(4) == gs_projectExt)
                m_name = m_name.left(m_name.length() - 4);
            setText(0, m_name);
            setPixmap(0, psLoadPixmap("bdpfilesmall"));
        } else {
            setText(0, m_name);
            setPixmap(0, psLoadPixmap("foldersmall"));
        }
    }

    QString name() { return m_name; }
    int type() { return m_type; }

private:
    QString m_name;
    int m_type;
};
void PSCBrowser::procEnter()
{
    QListViewItem *item = m_view->currentItem();
    if (!item) {
        item = m_view->firstChild();
        if (!item)
            return;
    }
    procIconViewItemClicked(item);
}

void PSCBrowser::procIconViewItemClicked(QListViewItem *item)
{
    if (!item)
        return;
    if (((PSCListViewItem *)item)->type() == 0) {
        m_dir = m_dir + "/" + ((PSCListViewItem *)item)->name();
        loadItem(m_dir, "");
    } else if (((PSCListViewItem *)item)->type() == 1) {
        QString path = m_dir + "/" + ((PSCListViewItem *)item)->name();
        PSSourceInfo dlg(path, true, 0, "pssourceinfo");
        dlg.exec(true);
    }
}

PSCBrowser::PSCBrowser(PSCReader *reader, QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    m_reader = reader;
    if (reader->isValid() == 0)
        m_dir = m_reader->mountPoint();
    else
        m_dir = "";
    initUI();
    loadItem(m_dir, "");
}

void PSCBrowser::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape || e->key() == Key_Return)
        procUp();
    else
        NK2Dialog::keyPressEvent(e);
}

void PSCBrowser::procUp()
{
    if (m_dir == m_reader->mountPoint()) {
        accept();
    } else {
        QString name("");
        int i = m_dir.findRev('/');
        if (i != -1) {
            name = m_dir.right(m_dir.length() - i - 1);
            m_dir = m_dir.left(i);
        }
        loadItem(m_dir, name);
    }
}

// Shows a folder of the package; current: the name of the line to select
void PSCBrowser::loadItem(QString &dir, QString current)
{
    m_view->clear();
    if (!m_reader)
        return;

    QDir d(dir);
    QListViewItem *last = 0;
    d.setFilter(QDir::Dirs);
    printf("dirs count: %d\n", d.count());
    for (uint i = 0; i < d.count(); i++) {
        if (d[i] != "." && d[i] != "..") {
            QString file = dir + "/" + d[i] + "/" + d[i] + gs_projectExt;
            PSCListViewItem *item;
            if (QFile::exists(file))
                item = new PSCListViewItem(d[i], 1, m_view, last);
            else
                item = new PSCListViewItem(d[i], 0, m_view, last);
            m_view->ensureItemVisible(item);
            last = item;
        }
    }

    if (m_view->childCount() > 0) {
        if (current == "") {
            m_view->setCurrentItem(m_view->firstChild());
            m_view->setSelected(m_view->firstChild(), TRUE);
            m_view->verticalScrollBar()->setValue(0);
        } else {
            for (QListViewItem *item = m_view->firstChild(); item; item = item->nextSibling()) {
                if (current == ((PSCListViewItem *)item)->name()) {
                    m_view->setCurrentItem(item);
                    m_view->setSelected(item, TRUE);
                    m_view->verticalScrollBar()->setValue(m_view->itemPos(item));
                    break;
                }
            }
            if (!m_view->currentItem()) {
                m_view->setCurrentItem(m_view->firstChild());
                m_view->setSelected(m_view->firstChild(), TRUE);
                m_view->verticalScrollBar()->setValue(0);
            }
        }
    }
}

PSCBrowser::~PSCBrowser()
{
    m_reader->umount();
    losetupLoop();
}

void PSCBrowser::initUI()
{
    setCaption(m_reader->name());
#ifdef NOAH_HOST_RESIZE
    resize(320, 214);
#else
    setFixedSize(320, 240);
#endif
    initTitleWidgets();
    m_view = new QListView(this);
    m_view->move(0, 0);
#ifdef NOAH_HOST_RESIZE
    m_view->resize(320, 214);
#else
    m_view->setFixedSize(320, 214);
#endif
    initIconView();
}

void PSCBrowser::initTitleWidgets()
{
    static const char *names[] = { "up" };
    static const char *texts[] = { "向上" };
    QString normal, clicked, gray;
    for (int i = 0; i < 1; i++) {
        normal = clicked = gray = names[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_button[i] = new NK2SkinButton(customBar(), psLoadPixmap(normal), psLoadPixmap(clicked),
                                        psLoadPixmap(gray), tr(texts[i]));
        connect(m_button[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void PSCBrowser::initIconView()
{
    setFocusProxy(m_view);
    m_view->header()->hide();
    m_view->addColumn("Name");
    m_view->setAllColumnsShowFocus(TRUE);
    m_view->setColumnWidth(0, 300);
    m_view->setSelectionMode(QListView::Single);
    m_view->setSorting(-1);
    connect(m_view, SIGNAL(clicked(QListViewItem *)), this, SLOT(procIconViewItemClicked(QListViewItem *)));
    connect(m_view, SIGNAL(returnPressed(QListViewItem *)), this, SLOT(procIconViewItemClicked(QListViewItem *)));
}

void PSCBrowser::procTitleButtonClicked()
{
    qDebug("%s", __FUNCTION__);
    typedef void (PSCBrowser::*FUNC)();
    static FUNC funcs[] = { &PSCBrowser::procUp, &PSCBrowser::procEnter };     // only the first is used
    for (int i = 0; i < 1; i++) {
        if (sender() == m_button[i]) {
            (this->*funcs[i])();
            break;
        }
    }
}
