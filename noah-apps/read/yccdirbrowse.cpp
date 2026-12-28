// YccDirBrowse (see yccdirbrowse.h).

#include "yccdirbrowse.h"
#include <string.h>
#include <qlistview.h>
#include <qheader.h>
#include <qlayout.h>
#include <qtimer.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccfilebrowse.h"
#include "yccjtjqfilebrowse.h"

YccDirBrowse::YccDirBrowse(unsigned int offset, QWidget *parent, char *title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    SetCustomButtons(1);
#ifdef __mips__
    strcpy(m_path, title);
#else
    m_path[0] = 0;
    strncat(m_path, title, sizeof(m_path) - 1);             // vendor: no check
#endif
    m_layout = new QVBoxLayout(this);
    m_view = new QListView(this);
    m_layout->addWidget(m_view);
    m_view->addColumn(tr("名称"), 20);
    m_view->addColumn(tr("大小"), 280);
    m_view->addColumn("", 80);
    m_view->setAllColumnsShowFocus(TRUE);
    m_view->setVScrollBarMode(QScrollView::AlwaysOn);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->header()->hide();
    connect(m_view, SIGNAL(clicked( QListViewItem * )), this, SLOT(clickListViewItem( QListViewItem * )));
    connect(m_view, SIGNAL(returnPressed ( QListViewItem * )), this, SLOT(clickListViewItem( QListViewItem * )));
    init(offset);
    showMaximized();
}

YccDirBrowse::~YccDirBrowse()
{
}

void YccDirBrowse::init(unsigned int offset)
{
    char title[256];
    int i, j, n;
    if (!yccFR.createDirData(offset))
        return;
    initListView();
    memset(title, 0, sizeof(title));
    if (strlen(m_path) > 20) {
        // the first directory, "..." and the last one
        n = 0;
        for (i = 0; m_path[i] != 0 && m_path[i] != '/' && i < 10; i++) {
            if ((signed char)m_path[i] < 0) {
                title[n] = m_path[i];
                n++;
                i++;
            }
            title[n] = m_path[i];
            n++;
        }
        strcat(title, "...");
        j = strlen(m_path);
        while (j > n && m_path[j] != '/') {
            if ((signed char)m_path[j] < 0)
                j--;
            j--;
        }
        n = strlen(title);
#ifdef __mips__
        for (i = j + 1; m_path[i] != 0; i++, n++)
#else
        for (i = j + 1; m_path[i] != 0 && n < 255; i++, n++)    // vendor: no check
#endif
            title[n] = m_path[i];
    } else {
        strcpy(title, m_path);
    }
    setCaption(YCC_GBK(title));
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void YccDirBrowse::initListView()
{
    QPixmap pix;
    switch (tdd.type) {
    case 1:
        YCC_LOAD(pix, "folder.png");
        break;
    case 4:
        YCC_LOAD(pix, "txt.png");
        break;
    }
    m_view->clear();
    QListViewItem *item = NULL;
    for (unsigned int i = 0; i < tdd.num; i++) {
        if (item == NULL)
            item = new QListViewItem(m_view);
        else
            item = new QListViewItem(m_view, item);
        item->setPixmap(0, pix);
        item->setText(1, YCC_GBK(tdd.name[i]));
        item->setText(2, QString::number(i));
    }
    m_view->setCurrentItem(m_view->firstChild());
    m_view->setSelected(m_view->firstChild(), TRUE);
}

void YccDirBrowse::clickListViewItem(QListViewItem *item)
{
    if (!item)
        return;
    bool ok = TRUE;
    int i = item->text(2).toInt(&ok);
    if (tdd.type == 1) {
        m_last = item->text(1);
#ifdef __mips__
        strcat(m_path, "/");
        strcat(m_path, QTextCodec::codecForName("GBK")->fromUnicode(m_last));
#else
        strncat(m_path, "/", sizeof(m_path) - 1 - strlen(m_path));  // vendor: no check
        strncat(m_path, QTextCodec::codecForName("GBK")->fromUnicode(m_last), sizeof(m_path) - 1 - strlen(m_path));
#endif
        init(tdd.offset[i]);
    } else if (tdd.type == 4) {
        startFileBrowse(tdd.offset[item->text(2).toInt(&ok)], item->text(1));
    }
}

void YccDirBrowse::startFileBrowse(int index, QString title)
{
    if (defaultType == YCC_JTJQ) {
        YccJtjqFileBrowse dlg(index, this, QTextCodec::codecForName("GBK")->fromUnicode(title), FALSE, 1, FALSE);
        dlg.setName("fileBrowse1");
        dlg.exec(FALSE);
    } else {
        YccFileBrowse dlg(index, this, title, FALSE, 1, FALSE);
        dlg.setName("fileBrowse2");
        dlg.exec(FALSE);
    }
}

void YccDirBrowse::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        if (tdd.parent == 0xffffffff) {
            QDialog::keyPressEvent(e);
            return;
        }
        int i = strlen(m_path);
        while (i > 0 && m_path[i] != '/') {
            m_path[i] = 0;
            i--;
        }
        if (i >= 0)
            m_path[i] = 0;
        init(tdd.parent);
        QListViewItem *item = m_view->firstChild();
        while (item && item->text(1) != m_last)
            item = item->nextSibling();
        if (item)
            m_view->setSelected(item, TRUE);
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    } else
        QDialog::keyPressEvent(e);
}

QImage YccDirBrowse::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString name;
    if (b == WindowDecorationInterface::ExtraA) {
        if (tdd.parent != 0xffffffff)
            name += state & QWSButton::MouseOver && state & QWSButton::Clicked ? "up_clk.png" : "up.png";
        else
            name += state & QWSButton::MouseOver && state & QWSButton::Clicked ? "up_clk.png" : "up.png";
    }
    return QImage(YCC_PIC(name));
}

void YccDirBrowse::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (tdd.parent == 0xffffffff) {
            QTimer::singleShot(10, this, SLOT(closeDialog()));
        } else {
            int i = strlen(m_path);
            while (i > 0 && m_path[i] != '/') {
                m_path[i] = 0;
                i--;
            }
            if (i >= 0)
                m_path[i] = 0;
            init(tdd.parent);
            QListViewItem *item = m_view->firstChild();
            while (item && item->text(1) != m_last)
                item = item->nextSibling();
            if (item)
                m_view->setSelected(item, TRUE);
        }
        break;
    default:
        break;
    }
}

#ifdef NOAH_HOST_RESIZE
// The names get the room; the third column, the entry's number, stays out of sight.
void YccDirBrowse::resizeEvent(QResizeEvent *e)
{
    NMQDialog::resizeEvent(e);
    m_view->setColumnWidth(1, QMAX(width() - 40, 280));
}
#endif

void YccDirBrowse::closeDialog()
{
    close();
}
