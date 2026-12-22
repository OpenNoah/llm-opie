// HBFolderSelected (see hbfolderselected.h).

#include "hbfolderselected.h"
#include <qlistview.h>
#include <qheader.h>
#include <qvbox.h>
#include <qhbox.h>
#include <qpushbutton.h>
#include <qpe/qpeapplication.h>
#include "hbpublic.h"

void HBFolderSelected::timerEvent(QTimerEvent *)
{
    killTimers();
    QListViewItem *after = 0;
    for (QStringList::ConstIterator it = m_list->begin(); it != m_list->end(); ++it) {
        QListViewItem *item = new QListViewItem(m_listView, after);
        item->setText(0, *it);
        item->setPixmap(0, m_folderPix);
        after = item;
    }
    m_listView->setCurrentItem(m_listView->firstChild());
    m_listView->setSelected(m_listView->firstChild(), true);
}

void HBFolderSelected::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape)
        close();
    NK2Window::keyPressEvent(e);
}

void HBFolderSelected::procItemClicked(QListViewItem *item)
{
    if (!item)
        return;
    m_selected = item->text(0);
    close();
}

void HBFolderSelected::procOkClicked()
{
    procItemClicked(m_listView->currentItem());
}

void HBFolderSelected::initUI()
{
    setCaption(tr("select one folder from %1 results").arg(m_list->count()));
    clearWFlags(WStyle_ContextHelp);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    setFixedSize(320, 194);
    QVBox *box = new QVBox(this, 0, 0, true);
    setCentralWidget(box);
    m_listView = new QListView(box, 0);
    m_listView->header()->hide();
    m_listView->addColumn(QString("Path"));
    m_listView->setAllColumnsShowFocus(true);
    m_listView->setSelectionMode(QListView::Single);
    m_listView->setSorting(-1, true);
    QHBox *buttons = new QHBox(box, 0, 0, true);
    buttons->setFixedHeight(24);
    m_btnOk = new QPushButton(tr("Ok"), buttons, 0);
    m_btnCancel = new QPushButton(tr("Cancel"), buttons, 0);
    m_btnOk->setFixedWidth(60);
    m_btnCancel->setFixedWidth(60);
    connect(m_btnOk, SIGNAL(clicked()), this, SLOT(procOkClicked()));
    connect(m_btnCancel, SIGNAL(clicked()), this, SLOT(close()));
    QFont font(m_listView->font());
    font.setPointSize(16);
    m_listView->setFont(font);
    connect(m_listView, SIGNAL(clicked(QListViewItem *)), this, SLOT(procItemClicked(QListViewItem *)));
    connect(m_listView, SIGNAL(doubleClicked(QListViewItem *)), this, SLOT(procItemClicked(QListViewItem *)));
    connect(m_listView, SIGNAL(returnPressed(QListViewItem *)), this, SLOT(procItemClicked(QListViewItem *)));
    m_folderPix = hbLoadPixmap(QString("folder"));
}

HBFolderSelected::HBFolderSelected(const QStringList &list, QWidget *parent, const char *name)
    : NK2Window(parent, "folderselected", 0, 0), m_selected(""), m_list(&list)
{
    initUI();
    startTimer(50);
}

QString HBFolderSelected::selected(const QStringList &list, QWidget *parent)
{
    QString folder = QString::null;
    HBFolderSelected *w = new HBFolderSelected(list, parent, 0);
    w->exec(true);
    folder = w->selectedFolder();
    delete w;
    return folder;
}

HBFolderSelected::~HBFolderSelected()
{
}
