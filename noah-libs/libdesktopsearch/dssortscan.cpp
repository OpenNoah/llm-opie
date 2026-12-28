// libdesktopsearch.so (np1501): all types, then the files without a type. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <string>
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
#include <SearchEngine.h>
#include "dssortscan.h"
#include "listsometype.h"
#include "dstip.h"
#include "dsicons.h"
#include "nsldsearch.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#include "dsrows.h"
#endif

QStringList strListAllFilePath;                             // the opened files
#ifdef __mips__
#define DS_NEXT
#else
#define DS_NEXT --
#endif
std::vector<QString> g_AFile;                               // the files without a type
std::vector<std::string> g_ATypeFile;                       // the files of an index
std::vector<QString> g_strFileS;                            // the rows of a page
std::vector<std::vector<QString> > g_strPageFileS;          // the pages

void DSSortScan::showListType()
{
    m_list->clear();
    for (int i = (int)g_strPageFileS[m_page].size() - 1; i >= 0; i--) {
        QString file = g_strPageFileS[m_page][i].stripWhiteSpace();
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

void DSSortScan::listType()
{
    g_strFileS.erase(g_strFileS.begin(), g_strFileS.end());
    for (int i = 0; i < (int)g_strPageFileS.size(); i++)
        g_strPageFileS[i].erase(g_strPageFileS[i].begin(), g_strPageFileS[i].end());
    g_strPageFileS.erase(g_strPageFileS.begin(), g_strPageFileS.end());
    m_total = 0;
    QStringList dirs;
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        m_sd = TRUE;
        dirs.append(tr(DS_DIR_USRDISK));
        dirs.append(tr(DS_DIR_SD));
    } else {
        m_sd = FALSE;
        dirs.append(tr(DS_DIR_USRDISK));
    }
    g_AFile.erase(g_AFile.begin(), g_AFile.end());
    QStringList types;
    types.clear();
    for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
        if (*it == tr(DS_DIR_USRDISK)) {
            g_ATypeFile.erase(g_ATypeFile.begin(), g_ATypeFile.end());
            if (NSLD_Search_GetIndexFiles(NSLD_INDEX_USRDISK, g_ATypeFile)) {
                puts("get file failed~");
                return;
            }
        } else {
            g_ATypeFile.erase(g_ATypeFile.begin(), g_ATypeFile.end());
            if (NSLD_Search_GetIndexFiles(NSLD_INDEX_SD, g_ATypeFile)) {
                puts("get file failed~");
                return;
            }
        }
        for (int i = 0; i < (int)g_ATypeFile.size(); i++)
            g_AFile.push_back(g_ATypeFile[i].c_str());
        QFile file(*it + "type.dat");
        if (!file.exists()) {
            puts("sortscan is not exists");
            continue;
        }
        if (!file.open(IO_ReadOnly)) {
            puts("read file failed~");
            return;
        }
        QTextStream ts(&file);
        while (!ts.atEnd()) {
            QString line = ts.readLine().stripWhiteSpace();
            int pos = line.find("<br>");
            QString name = line.left(pos);
            QString date = line.right(line.length() - pos - 4);
            if (NSLD_Search_compare(types, name) == -1) {
                types.append(name);
                if (g_strFileS.size() != DS_PAGE_ROWS) {
                    g_strFileS.push_back(name);
                    m_total++;
                } else {
                    g_strPageFileS.push_back(g_strFileS);
                    g_strFileS.erase(g_strFileS.begin(), g_strFileS.end());
                    g_strFileS.push_back(name);
                    m_total++;
                }
            }
        }
        file.close();
    }
    // Drop the files that have a type
    for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
        for (QStringList::Iterator type = types.begin(); type != types.end(); ++type) {
            QFile file(*it + *type + ".dat");
            if (file.exists()) {
                if (!file.open(IO_ReadOnly)) {
                    printf("read %s file failed~\n", (*type).latin1());
                    return;
                }
                QTextStream ts(&file);
                QStringList files;
                files.clear();
                while (!ts.atEnd()) {
                    QString line = ts.readLine().stripWhiteSpace();
                    files.append(line);
                }
                file.close();
                for (QStringList::Iterator f = files.begin(); f != files.end(); ++f) {
                    for (int i = 0; i < (int)g_AFile.size(); i++) {
                        if (QString::fromLocal8Bit(g_AFile[i].latin1()) == *f)
                            g_AFile.erase(g_AFile.begin() + i DS_NEXT);     // vendor: skips the next one
                    }
                }
                continue;
            }
            printf("%s is not exists\n", (*type).latin1());
        }
    }
    if (g_AFile.size()) {
        for (int i = 0; i < (int)g_AFile.size(); i++) {
            QString name = QTextCodec::codecForName("gbk")->toUnicode(g_AFile[i].stripWhiteSpace());
            if (g_strFileS.size() != DS_PAGE_ROWS) {
                g_strFileS.push_back(name);
                m_total++;
            } else {
                g_strPageFileS.push_back(g_strFileS);
                g_strFileS.erase(g_strFileS.begin(), g_strFileS.end());
                g_strFileS.push_back(name);
                m_total++;
            }
        }
    }
    if (g_strFileS.size()) {
        g_strPageFileS.push_back(g_strFileS);
        g_strFileS.erase(g_strFileS.begin(), g_strFileS.end());
    }
#ifdef NOAH_HOST_RESIZE
    dsRepage(g_strPageFileS, dsRows(m_list), m_page);
#endif
    m_pages = g_strPageFileS.size();
    m_list->clear();
    m_page = 0;
    if (m_pages) {
        for (int i = (int)g_strPageFileS[m_page].size() - 1; i >= 0; i--) {
            QString file = g_strPageFileS[m_page][i].stripWhiteSpace();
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
    } else {
        m_pages = 1;
        m_total = 0;
    }
    m_label->setText(tr("共有文件%1 第%2页 共%3页").arg(m_total).arg(m_page + 1).arg(m_pages));
    resetStatusButton();
}

void DSSortScan::createWidget()
{
    QVBoxLayout *lay = new QVBoxLayout(this, 0);
    m_list = new QListView(this);
#ifndef NOAH_HOST_RESIZE
    m_list->setFixedSize(320, 194);
#endif
    m_list->installEventFilter(this);
    connect(this, SIGNAL(click(QListViewItem *)), m_list, SIGNAL(clicked(QListViewItem *)));
    connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(openSomeType(QListViewItem *)));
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
}

#ifdef NOAH_HOST_RESIZE
void DSSortScan::resizeEvent(QResizeEvent *e)
{
    NMQDialog::resizeEvent(e);
    if (!m_list || g_strPageFileS.empty() || (int)g_strPageFileS[0].size() == dsRows(m_list))
        return;
    dsRepage(g_strPageFileS, dsRows(m_list), m_page);
    m_pages = g_strPageFileS.size();
    showListType();
    resetStatusButton();
}
#endif

DSSortScan::~DSSortScan()
{
}

void DSSortScan::listAllType()
{
    DSTip *tip = new DSTip(DSTip::SortScan, this, "tip");
    if (!tip)
        printf("分配内存有误");
    else
        tip->exec();
}

DSSortScan::DSSortScan(void (*fn)(const QStringList &), QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel)
{
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#else
    setFixedSize(320, 214);
#endif
    setCaption(tr("分类浏览"));
    setName("sortscan");
    m_fn = fn;
    init();
    createWidget();
    QTimer::singleShot(100, this, SLOT(listAllType()));
}

void DSSortScan::keyPressEvent(QKeyEvent *e)
{
    QListViewItem *item = m_list->currentItem();
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Return:
        emit click(item);
        break;
    case Key_Enter:
        emit click(item);
        break;
    default:
        QDialog::keyPressEvent(e);
        break;
    }
}

void DSSortScan::init()
{
    strListAllFilePath.clear();
    g_strFileS.erase(g_strFileS.begin(), g_strFileS.end());
    for (int i = 0; i < (int)g_strPageFileS.size(); i++)
        g_strPageFileS[i].erase(g_strPageFileS[i].begin(), g_strPageFileS[i].end());
    g_strPageFileS.erase(g_strPageFileS.begin(), g_strPageFileS.end());
    m_list = 0;
    m_status = 0;
    m_sd = FALSE;
    m_pages = 0;
    m_total = 0;
    m_page = 0;
    m_label = 0;
    m_up = 0;
    m_down = 0;
}

void DSSortScan::resetStatusButton()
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

bool DSSortScan::eventFilter(QObject *o, QEvent *e)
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

void DSSortScan::pageUp()
{
    if (m_page > 0) {
        m_page--;
        showListType();
        resetStatusButton();
    }
}

void DSSortScan::closeEvent(QCloseEvent *e)
{
    g_AFile.erase(g_AFile.begin(), g_AFile.end());
    g_ATypeFile.erase(g_ATypeFile.begin(), g_ATypeFile.end());
    int n = strListAllFilePath.count();
    int from = 0;
    if (n >= 30)
        from = n - 30;
    QStringList files;
    files.clear();
    for (int i = from; i < (int)strListAllFilePath.count(); i++)
        files.append(strListAllFilePath[i]);
    m_fn(files);
    QDialog::closeEvent(e);
}

void DSSortScan::openSomeType(QListViewItem *item)
{
    if (!item)
        return;
    QString name = item->text(0).stripWhiteSpace();
    QString path = item->text(1).stripWhiteSpace();
    QString file = path + name;
    QFileInfo fi(name);
    QString ext = fi.extension(FALSE);
    QStringList dirs;
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        dirs.append(tr(DS_DIR_USRDISK));
        dirs.append(tr(DS_DIR_SD));
    } else
        dirs.append(tr(DS_DIR_USRDISK));
    if (ext.isEmpty() && path.isEmpty()) {
        QStringList files;
        files.clear();
        for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
            QFile list(*it + name + ".dat");
            if (!list.exists())
                puts("sortscan some type not exists~");
            else {
                if (!list.open(IO_ReadOnly)) {
                    puts("read sortScan file failed~");
                    return;
                }
                QTextStream ts(&list);
                while (!ts.atEnd()) {
                    QString line = ts.readLine();
                    QFile f(line);
                    if (f.exists())
                        files.append(line);
                }
                list.close();
            }
        }
        if (files.count() == 0) {
            QMessageBox::warning(this, tr("提示"), tr("文件夹为空!"), tr("确定"));
            return;
        }
        m_listSomeType = new listSomeType(file, this);
        m_listSomeType->showMaximized();
        m_listSomeType->exec(FALSE);
        if (NSLD_Search_judgeSD()) {
            if (!m_sd)
                QTimer::singleShot(100, this, SLOT(listAllType()));
        } else {
            if (m_sd)
                QTimer::singleShot(100, this, SLOT(listAllType()));
        }
    } else {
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
    }
}

void DSSortScan::pageDown()
{
    if (m_page < m_pages - 1) {
        m_page++;
        showListType();
        resetStatusButton();
    }
}
