// libdesktopsearch.so (np1501): the files of a type. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <vector>
#include <qlayout.h>
#include <qheader.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qfontmetrics.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qtextstream.h>
#include <qtimer.h>
#include <qmessagebox.h>
#include "listsometype.h"
#include "dstip.h"
#include "dsicons.h"
#include "nsldsearch.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#include "dsrows.h"
#endif

extern QStringList strListAllFilePath;                      // dssortscan.cpp: the opened files
std::vector<QString> g_strFileSS;                           // the rows of a page
std::vector<std::vector<QString> > g_strPageFileSS;         // the pages

bool listSomeType::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *k = (QKeyEvent *)e;
        if (k->key() == Key_Left) {
            pageUp();
            return TRUE;
        } else if (k->key() == Key_Right) {
            pageDown();
            return TRUE;
        }
    }
    return QObject::eventFilter(o, e);
}

void listSomeType::pageUp()
{
    if (m_page > 0) {
        m_page--;
        showListType();
        resetStatusButton();
    }
}

void listSomeType::pageDown()
{
    if (m_page < m_pages - 1) {
        m_page++;
        showListType();
        resetStatusButton();
    }
}

void listSomeType::showListType()
{
    m_list->clear();
    for (int i = (int)g_strPageFileSS[m_page].size() - 1; i >= 0; i--) {
        QString file = g_strPageFileSS[m_page][i].stripWhiteSpace();
        QFileInfo fi(file);
        QString name = fi.fileName();
        QString path = "";
        if (file.find("/") != -1)
            path = file.left(file.length() - name.length());
        else
            path = "";
        QString ext = fi.extension(FALSE).lower();
        QPixmap pix;
        DS_LOAD_ICON(pix, ext, path)
        QListViewItem *item = new QListViewItem(m_list);
        item->setPixmap(0, pix);
        item->setText(0, name);
        item->setText(1, path);
        m_label->setText(tr("共有文件%1 第%2页 共%3页").arg(m_total).arg(m_page + 1).arg(m_pages));
    }
    m_list->setCurrentItem(m_list->firstChild());
    m_list->setSelected(m_list->firstChild(), TRUE);
}

listSomeType::listSomeType(QString &type, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel)
{
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#else
    setFixedSize(320, 240);
#endif
    m_type = type;
    setCaption(tr("分类浏览") + "/" + m_type);
    setName("listsometype");
    init();
    createWidget();
    QTimer::singleShot(100, this, SLOT(listAllType()));
}

void listSomeType::createWidget()
{
    QVBoxLayout *lay = new QVBoxLayout(this, 0);
    m_list = new QListView(this);
#ifndef NOAH_HOST_RESIZE
    m_list->setFixedSize(320, 194);
#endif
    m_list->installEventFilter(this);
    m_list->setItemMargin(2);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setFrameShape(QFrame::NoFrame);
#ifdef NOAH_HOST_RESIZE
    m_list->addColumn("fileName", 3000);
#else
    m_list->addColumn("fileName", 320);
#endif
    m_list->addColumn("filePath", 0);
    m_list->header()->hide();
    m_list->setSorting(-1);
    connect(this, SIGNAL(clickS(QListViewItem *)), m_list, SIGNAL(clicked(QListViewItem *)));
    connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(OpenType(QListViewItem *)));

    m_status = new QFrame(this);
    m_status->setFixedHeight(20);
    m_status->setBackgroundPixmap(QPixmap(DS_PICS + "dsstatus.png"));
    m_label = new QLabel(m_status);
    m_label->setFocusPolicy(QWidget::NoFocus);
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(*m_status->backgroundPixmap());
    QString text = "共有文件9999 第999页 共999页";
    QString one = "页";
    QFont font;
    QFontMetrics fm(font);
    int w = fm.width(text);
    int w1 = fm.width(one);
    m_label->setFixedWidth(w - w1);
    m_up = new NK2SkinButton(m_status, QIconSet(), tr("上一页"));
    m_up->setFocusPolicy(QWidget::NoFocus);
    connect(m_up, SIGNAL(clicked()), this, SLOT(pageUp()));
    m_up->hide();
    m_down = new NK2SkinButton(m_status, QIconSet(), tr("下一页"));
    m_down->setFocusPolicy(QWidget::NoFocus);
    connect(m_down, SIGNAL(clicked()), this, SLOT(pageDown()));
    m_down->hide();
    QHBoxLayout *row = new QHBoxLayout(m_status, 0, 2);
    row->addWidget(m_label);
    row->addWidget(m_up, 0, AlignRight);
    row->addWidget(m_down, 0, AlignRight);
    lay->addWidget(m_list);
    lay->addWidget(m_status);
#ifndef NOAH_HOST_RESIZE
    lay->addStretch();
#endif
}

void listSomeType::listType()
{
    g_strFileSS.erase(g_strFileSS.begin(), g_strFileSS.end());
    for (int i = 0; i < (int)g_strPageFileSS.size(); i++)
        g_strPageFileSS[i].erase(g_strPageFileSS[i].begin(), g_strPageFileSS[i].end());
    g_strPageFileSS.erase(g_strPageFileSS.begin(), g_strPageFileSS.end());
    m_total = 0;
    QString type = m_type;
    QStringList dirs;
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        dirs.append(tr(DS_DIR_USRDISK));
        dirs.append(tr(DS_DIR_SD));
    } else
        dirs.append(tr(DS_DIR_USRDISK));
    QStringList files;
    files.clear();
    for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
        QFile list(*it + type + ".dat");
        if (!list.exists())
            puts("list some type not exists");
        else {
            if (!list.exists()) {
                printf("%s is not exists\n", type.latin1());
                return;
            }
            if (!list.open(IO_ReadOnly)) {
                printf("read %s file failed~\n", QTextCodec::codecForName("GBK")->toUnicode(type).latin1());
                return;
            }
            QTextStream ts(&list);
            while (!ts.atEnd()) {
                QString line = ts.readLine().stripWhiteSpace();
                QFile f(line);
                if (f.exists())
                    files.append(line);
            }
            list.close();
        }
    }
    for (QStringList::Iterator it = files.begin(); it != files.end(); ++it) {
        QString file = (*it).stripWhiteSpace();
        if (g_strFileSS.size() == DS_PAGE_ROWS) {
            g_strPageFileSS.push_back(g_strFileSS);
            g_strFileSS.erase(g_strFileSS.begin(), g_strFileSS.end());
            g_strFileSS.push_back(file);
        } else
            g_strFileSS.push_back(file);
        m_total++;
    }
    if (g_strFileSS.size()) {
        g_strPageFileSS.push_back(g_strFileSS);
        g_strFileSS.erase(g_strFileSS.begin(), g_strFileSS.end());
    }
#ifdef NOAH_HOST_RESIZE
    dsRepage(g_strPageFileSS, dsRows(m_list), m_page);
#endif
    m_pages = g_strPageFileSS.size();
#ifndef __mips__                // vendor: reads a page that is not there
    if (!m_pages)
        return;
    m_list->clear();
#endif
    for (int i = (int)g_strPageFileSS[m_page].size() - 1; i >= 0; i--) {
        QString file = g_strPageFileSS[m_page][i].stripWhiteSpace();
        QFileInfo fi(file);
        QString name = fi.fileName();
        QString path = "";
        if (file.find("/") != -1)
            path = file.left(file.length() - name.length());
        else
            path = "";
        QString ext = fi.extension(FALSE).lower();
        QPixmap pix;
        DS_LOAD_ICON(pix, ext, path)
        QListViewItem *item = new QListViewItem(m_list);
        item->setPixmap(0, pix);
        item->setText(0, name);
        item->setText(1, path);
    }
    m_list->setCurrentItem(m_list->firstChild());
    m_list->setSelected(m_list->firstChild(), TRUE);
    m_label->setText(tr("共有文件%1 第%2页 共%3页").arg(m_total).arg(m_page + 1).arg(m_pages));
    resetStatusButton();
}

void listSomeType::OpenType(QListViewItem *item)
{
    if (!item)
        return;
    QString name = item->text(0).stripWhiteSpace();
    QString path = item->text(1).stripWhiteSpace();
    QString file = path + name;
    int r = NSLD_Search_execAPP(file);
    if (r == 1) {
        QMessageBox::warning(this, tr("提示"), tr("不能打开此文件!"), tr("确定"));
        return;
    } else if (r == -1) {
        QMessageBox::warning(this, tr("提示"), tr("不能打开此文件!"), tr("确定"));
        return;
    }
    if (NSLD_Search_compare(strListAllFilePath, file) == -1)
        strListAllFilePath.append(file);
#ifdef __mips__
    strListAllFilePath.append(file);        // vendor: the second time
#endif
}

#ifdef NOAH_HOST_RESIZE
void listSomeType::resizeEvent(QResizeEvent *e)
{
    NMQDialog::resizeEvent(e);
    if (!m_list || g_strPageFileSS.empty() || (int)g_strPageFileSS[0].size() == dsRows(m_list))
        return;
    dsRepage(g_strPageFileSS, dsRows(m_list), m_page);
    m_pages = g_strPageFileSS.size();
    showListType();
    resetStatusButton();
}
#endif

listSomeType::~listSomeType()
{
}

void listSomeType::listAllType()
{
    DSTip *tip = new DSTip(DSTip::SomeTypeList, this, "tip");
    if (!tip)
        printf("分配内存有误");
    else
        tip->exec();
}

void listSomeType::keyPressEvent(QKeyEvent *e)
{
    QListViewItem *item = m_list->currentItem();
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Return:
        emit clickS(item);
        break;
    case Key_Enter:
        emit clickS(item);
        break;
    default:
        QDialog::keyPressEvent(e);
        break;
    }
}

void listSomeType::resetStatusButton()
{
    m_up->show();
    m_down->show();
    m_up->setEnabled(TRUE);
    m_down->setEnabled(TRUE);
    if (m_page == 0)
        m_up->setEnabled(FALSE);
    if (m_page == m_pages - 1 || m_pages == 0)
        m_down->setEnabled(FALSE);
}

void listSomeType::init()
{
    m_list = 0;
    m_status = 0;
    m_pages = 0;
    m_total = 0;
    m_page = 0;
    m_label = 0;
    m_up = 0;
    m_down = 0;
}
