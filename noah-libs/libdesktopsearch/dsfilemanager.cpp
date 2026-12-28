// libdesktopsearch.so (np1501): the files of a type, and the files without one. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include <qapplication.h>
#include <qlayout.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qfontmetrics.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qtextstream.h>
#include <qtimer.h>
#include <qmessagebox.h>
#include <SearchEngine.h>
#include "dsfilemanager.h"
#include "dschangetype.h"
#include "dsdisplayinfo.h"
#include "dstip.h"
#include "dsicons.h"
#include "nsldsearch.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

std::vector<std::string> g_AllTypeFile;                     // the files of an index
QStringList g_AllFile;                                      // the files of all indexes
std::vector<QString> g_strFile;                             // the rows of a page
std::vector<std::vector<QString> > g_strPageFile;           // the pages

void DSFileManager::resetStatusButton()
{
    m_up->show();
    m_down->show();
    m_up->setEnabled(TRUE);
    m_down->setEnabled(TRUE);
    if (m_page == 0)
        m_up->setEnabled(FALSE);
    if (m_page == m_pages - 1 || m_pages == 0)
        m_down->setEnabled(FALSE);
    m_up->setFocusPolicy(QWidget::NoFocus);
    m_down->setFocusPolicy(QWidget::NoFocus);
    if (m_typeList->isVisible())
        m_typeList->setFocus();
    else
        m_noTypeList->setFocus();
}

// Shows the files of the type under the cursor of m_noTypeList.
void DSFileManager::clickSomeType()
{
    if (m_typeWidget->isVisible())
        return;
    m_fromNoType = TRUE;
    QFont font;
    QFontMetrics fm(font);
    int w = fm.width(tr("类别管理") + "/" + m_noTypeList->currentItem()->text(0).stripWhiteSpace());
    QString title = tr("类别管理") + "/" + m_noTypeList->currentItem()->text(0).stripWhiteSpace();
    if (w >= 166) {
        title.truncate(11);
        title = title + "...";
    }
    setCaption(title);
    SetCustomButtons(2);
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    m_type = m_noTypeList->currentItem()->text(0).stripWhiteSpace();
    for (int i = 0; i < DS_FILE_ROWS; i++)
        m_check[i]->setChecked(FALSE);
    m_all->setChecked(FALSE);
    m_typeShown = TRUE;
    m_files.clear();
    m_typeWidget->show();
    m_noTypeWidget->hide();
    readTypeListFile();
    resetStatusButton();
}

int DSFileManager::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

static const int buttonWidth[2] = { 61, 32 };

void DSFileManager::showListFile()
{
    QTimer::singleShot(100, this, SLOT(ListFileWidget()));
}

void DSFileManager::showListType()
{
    QListView *list = m_typeShown ? m_typeList : m_noTypeList;
    if (list->childCount() == 0)
        return;
    if (m_typeShown)
        m_typeList->clear();
    else
        m_noTypeList->clear();
    for (int i = (int)g_strPageFile[m_page].size() - 1; i >= 0; i--) {
        QString file = g_strPageFile[m_page][i].stripWhiteSpace();
        QString shown = QTextCodec::codecForName("GBK")->toUnicode(file.latin1());
        if (shown.left(12) == tr("/mnt/UsrDisk"))
            shown = shown.replace(0, 12, tr("本地磁盘"));
        else if (shown.left(8) == tr("/mnt/mmc"))
            shown = shown.replace(0, 8, tr("存储卡"));
        if (NSLD_Search_compare(m_files, shown) != -1) {
            m_marked[m_page * DS_FILE_ROWS + i] = TRUE;
            if (m_typeShown)
                m_check[i]->setChecked(TRUE);
            else
                m_check[i + DS_FILE_ROWS]->setChecked(TRUE);
        } else {
            m_marked[m_page * DS_FILE_ROWS + i] = FALSE;
            if (m_typeShown)
                m_check[i]->setChecked(FALSE);
            else
                m_check[i + DS_FILE_ROWS]->setChecked(FALSE);
        }
        QFileInfo fi(file);
        QString name = fi.fileName();
        QString path = "";
        if (file.find("/") != -1) {
            path = file.left(file.length() - name.length());
            if (path.left(12) == "/mnt/UsrDisk")
                path = path.replace(0, 12, "本地磁盘");
            else if (path.left(8) == "/mnt/mmc")
                path = path.replace(0, 8, "存储卡");
        } else
            path = "";
        QString ext = fi.extension(FALSE).lower();
        QPixmap pix;
        DS_LOAD_ICON(pix, ext, path)
        QListViewItem *item;
        if (m_typeShown)
            item = new QListViewItem(m_typeList);
        else
            item = new QListViewItem(m_noTypeList);
        item->setPixmap(0, pix);
        item->setText(0, QString(" ") + QTextCodec::codecForName("GBK")->toUnicode(name.latin1()));
        item->setText(1, QTextCodec::codecForName("GBK")->toUnicode(path.latin1()));
        m_label->setText(tr("共有文件%1 第%2页 共%3页").arg(m_total).arg(m_page + 1).arg(m_pages));
    }
    if (m_typeShown) {
        m_typeList->setCurrentItem(m_typeList->firstChild());
        m_typeList->setSelected(m_typeList->firstChild(), TRUE);
    } else {
        m_noTypeList->setCurrentItem(m_noTypeList->firstChild());
        m_noTypeList->setSelected(m_noTypeList->firstChild(), TRUE);
    }
}

bool DSFileManager::eventFilter(QObject *o, QEvent *e)
{
    if (o == m_typeList || o == m_noTypeList) {
        if (e->type() == QEvent::KeyPress) {
            switch (((QKeyEvent *)e)->key()) {
            case Key_Escape:
                if (m_fromNoType)
                    showListNoFile();
                else {
                    close();
                    break;
                }
                return TRUE;
            case Key_Enter:
                if (m_typeWidget->isVisible())
                    openSomeType(m_typeList->currentItem());
                else if (m_noTypeWidget->isVisible())
                    openSomeType(m_noTypeList->currentItem());
                return TRUE;
            case Key_Return:
                if (m_typeWidget->isVisible())
                    openSomeType(m_typeList->currentItem());
                else if (m_noTypeWidget->isVisible())
                    openSomeType(m_noTypeList->currentItem());
                return TRUE;
            case Key_Left:
                pageUp();
                return TRUE;
            case Key_Right:
                pageDown();
                return TRUE;
            }
        }
    }
    return QObject::eventFilter(o, e);
}

// Takes the check boxes of the page over to m_marked and m_files.
void DSFileManager::saveCheckBoxStatus()
{
    int n = m_total;
    if (n > DS_FILE_ROWS)
        n = DS_FILE_ROWS;
    for (int i = 0; i < n; i++) {
        if (m_typeShown) {
            QListViewItemIterator it(m_typeList);
            it += i;
            if (!it.current())
                return;
            if (m_check[i]->isChecked() && m_marked[m_page * DS_FILE_ROWS + i] != TRUE) {
                QListViewItemIterator item(m_typeList);
                item += i;
                if (item.current()->text(1).stripWhiteSpace().isEmpty()) {
                    QMessageBox::warning(this, tr("提示"), tr("这不是一个文件"), tr("确定"));
                    m_check[i]->setChecked(FALSE);
                    m_marked[m_page * DS_FILE_ROWS + i] = FALSE;
                    return;
                }
                m_marked[m_page * DS_FILE_ROWS + i] = TRUE;
                m_files.append(item.current()->text(1).stripWhiteSpace() + item.current()->text(0).stripWhiteSpace());
            } else if (!m_check[i]->isChecked() && m_marked[m_page * DS_FILE_ROWS + i] == TRUE) {
                QListViewItemIterator item(m_typeList);
                item += i;
                QString name = item.current()->text(0).stripWhiteSpace();
                QString path = item.current()->text(1).stripWhiteSpace();
                QString file = path + name;
                m_marked[m_page * DS_FILE_ROWS + i] = FALSE;
                if (NSLD_Search_compare(m_files, file) == -1)
                    puts("don't find the sentence");
                else
                    m_files.remove(file);
            } else if (m_check[i]->isChecked() && m_marked[m_page * DS_FILE_ROWS + i] == TRUE)
                m_marked[m_page * DS_FILE_ROWS + i] = TRUE;
            else
                m_marked[m_page * DS_FILE_ROWS + i] = FALSE;
        } else {
            QListViewItemIterator it(m_noTypeList);
            it += i;
            if (!it.current())
                return;
            if (m_check[i + DS_FILE_ROWS]->isChecked() && m_marked[m_page * DS_FILE_ROWS + i] != TRUE) {
                QListViewItemIterator item(m_noTypeList);
                item += i;
                if (item.current()->text(1).stripWhiteSpace().isEmpty()) {
                    QMessageBox::warning(this, tr("提示"), tr("这不是一个文件"), tr("确定"));
                    m_check[i + DS_FILE_ROWS]->setChecked(FALSE);
                    m_marked[m_page * DS_FILE_ROWS + i] = FALSE;
                    return;
                }
                m_marked[m_page * DS_FILE_ROWS + i] = TRUE;
                m_files.append(item.current()->text(1).stripWhiteSpace() + item.current()->text(0).stripWhiteSpace());
            } else if (!m_check[i + DS_FILE_ROWS]->isChecked() && m_marked[m_page * DS_FILE_ROWS + i] == TRUE) {
                QListViewItemIterator item(m_noTypeList);
                item += i;
                QString name = item.current()->text(0).stripWhiteSpace();
                QString path = item.current()->text(1).stripWhiteSpace();
                QString file = path + name;
                m_marked[m_page * DS_FILE_ROWS + i] = FALSE;
                if (NSLD_Search_compare(m_files, file) == -1)
                    puts("don't find the sentence");
                else
                    m_files.remove(file);
            } else if (m_check[i + DS_FILE_ROWS]->isChecked() && m_marked[m_page * DS_FILE_ROWS + i] == TRUE)
                m_marked[m_page * DS_FILE_ROWS + i] = TRUE;
            else
                m_marked[m_page * DS_FILE_ROWS + i] = FALSE;
        }
    }
}

QImage DSFileManager::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    bool pressed = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_typeShown) {
            if (m_typeList->childCount()) {
                if (pressed)
                    return QImage(DS_PICS + "change_clk.png");
                else
                    return QImage(DS_PICS + "change.png");
            }
            return QImage(DS_PICS + "change_gry.png");
        } else {
            if (m_noTypeList->childCount()) {
                if (pressed)
                    return QImage(DS_PICS + "join_clk.png");
                else
                    return QImage(DS_PICS + "join.png");
            }
            return QImage(DS_PICS + "join_gry.png");
        }
    case WindowDecorationInterface::ExtraB:
        if (m_typeList->childCount()) {
            if (pressed)
                return QImage(DS_PICS + "remove_clk.png");
            else
                return QImage(DS_PICS + "remove.png");
        }
        return QImage(DS_PICS + "remove_gry.png");
    default:
        return QImage();
    }
}

void DSFileManager::ListFileWidget()
{
    DSTip *tip = new DSTip(DSTip::FileWidget, this, "tip");
    if (!tip)
        printf("分配内存有误");
    else
        tip->exec();
}

// As many check boxes as there are rows in the list
void DSFileManager::showCheckBoxVisible()
{
    if (m_typeShown) {
        switch (m_typeList->childCount()) {
        case 0:
            m_check[0]->hide();
            m_check[1]->hide();
            m_check[2]->hide();
            m_check[3]->hide();
            m_check[4]->hide();
            m_check[5]->hide();
            break;
        case 1:
            m_check[0]->show();
            m_check[1]->hide();
            m_check[2]->hide();
            m_check[3]->hide();
            m_check[4]->hide();
            m_check[5]->hide();
            break;
        case 2:
            m_check[0]->show();
            m_check[1]->show();
            m_check[2]->hide();
            m_check[3]->hide();
            m_check[4]->hide();
            m_check[5]->hide();
            break;
        case 3:
            m_check[0]->show();
            m_check[1]->show();
            m_check[2]->show();
            m_check[3]->hide();
            m_check[4]->hide();
            m_check[5]->hide();
            break;
        case 4:
            m_check[0]->show();
            m_check[1]->show();
            m_check[2]->show();
            m_check[3]->show();
            m_check[4]->hide();
            m_check[5]->hide();
            break;
        case 5:
            m_check[0]->show();
            m_check[1]->show();
            m_check[2]->show();
            m_check[3]->show();
            m_check[4]->show();
            m_check[5]->hide();
            break;
        case 6:
            m_check[0]->show();
            m_check[1]->show();
            m_check[2]->show();
            m_check[3]->show();
            m_check[4]->show();
            m_check[5]->show();
            break;
        }
    } else {
        switch (m_noTypeList->childCount()) {
        case 0:
            m_check[6]->hide();
            m_check[7]->hide();
            m_check[8]->hide();
            m_check[9]->hide();
            m_check[10]->hide();
            m_check[11]->hide();
            break;
        case 1:
            m_check[6]->show();
            m_check[7]->hide();
            m_check[8]->hide();
            m_check[9]->hide();
            m_check[10]->hide();
            m_check[11]->hide();
            break;
        case 2:
            m_check[6]->show();
            m_check[7]->show();
            m_check[8]->hide();
            m_check[9]->hide();
            m_check[10]->hide();
            m_check[11]->hide();
            break;
        case 3:
            m_check[6]->show();
            m_check[7]->show();
            m_check[8]->show();
            m_check[9]->hide();
            m_check[10]->hide();
            m_check[11]->hide();
            break;
        case 4:
            m_check[6]->show();
            m_check[7]->show();
            m_check[8]->show();
            m_check[9]->show();
            m_check[10]->hide();
            m_check[11]->hide();
            break;
        case 5:
            m_check[6]->show();
            m_check[7]->show();
            m_check[8]->show();
            m_check[9]->show();
            m_check[10]->show();
            m_check[11]->hide();
            break;
        case 6:
            m_check[6]->show();
            m_check[7]->show();
            m_check[8]->show();
            m_check[9]->show();
            m_check[10]->show();
            m_check[11]->show();
            break;
        }
    }
}

#ifdef NOAH_HOST_RESIZE
void DSFileManager::resizeEvent(QResizeEvent *e)
{
    NMQDialog::resizeEvent(e);
    if (!m_header)
        return;
    const int more = width() - 320;
    m_header->resizeSection(0, 192 + more / 2);
    m_header->resizeSection(1, 100 + more - more / 2);
    m_typeList->setColumnWidth(0, 194 + more / 2);
    m_typeList->setColumnWidth(1, 95 + more - more / 2);
    m_noTypeList->setColumnWidth(0, 194 + more / 2);
    m_noTypeList->setColumnWidth(1, 95 + more - more / 2);
}
#endif

DSFileManager::~DSFileManager()
{
    if (m_marked)
        delete[] m_marked;
}

void DSFileManager::pageUp()
{
    if (m_page > 0) {
        m_page--;
        showListType();
        showCheckBoxVisible();
        for (int i = 0; i < DS_FILE_ROWS; i++) {
            if (m_marked[m_page * DS_FILE_ROWS + i] == TRUE) {
                if (m_typeShown)
                    m_check[i]->setChecked(TRUE);
                else
                    m_check[i + DS_FILE_ROWS]->setChecked(TRUE);
            } else {
                if (m_typeShown)
                    m_check[i]->setChecked(FALSE);
                else
                    m_check[i + DS_FILE_ROWS]->setChecked(FALSE);
            }
        }
        resetStatusButton();
    }
}

int DSFileManager::GetButtonWidth(WindowDecorationInterface::Button b)
{
    return buttonWidth[b % 2] + 5;
}

QString DSFileManager::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip = "";
    switch (b) {
#ifdef NOAH_HOST_PORT
    case WindowDecorationInterface::ExtraA: tip = m_typeShown ? tr("更改类别") : tr("加入类别"); break;
    case WindowDecorationInterface::ExtraB: tip = tr("移除文件"); break;
#else
    case WindowDecorationInterface::ExtraA: tip = tr("重命名类别"); break;     // vendor: the tips of DSTypeManager
    case WindowDecorationInterface::ExtraB: tip = tr("删除类别"); break;
#endif
    default: tip = NMTitleButtonsInterface::GetButtonTip(b); break;
    }
    return tip;
}

void DSFileManager::showListFileWidget()
{
    if (m_typeWidget->isVisible())
        return;
    QFont font;
    QFontMetrics fm(font);
    int w = fm.width(tr("类别管理") + "/" + m_name);
    QString title = tr("类别管理") + "/" + m_name;
    if (w >= 166) {
        title.truncate(11);
        title = title + "...";
    }
    setCaption(title);
    SetCustomButtons(2);
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    m_type = m_name;
    for (int i = 0; i < DS_FILE_ROWS; i++)
        m_check[i]->setChecked(FALSE);
    m_all->setChecked(FALSE);
    m_typeShown = TRUE;
    m_files.clear();
    m_typeWidget->show();
    m_noTypeWidget->hide();
    m_total = 0;
    readTypeListFile();
    resetStatusButton();
}

// A file: what is known about it. A type: its files.
void DSFileManager::openSomeType(QListViewItem *item)
{
    if (!item)
        return;
    if (item->text(1).isEmpty()) {
        QTimer::singleShot(100, this, SLOT(ListSomeFile()));
        return;
    }
    QString name = item->text(0).stripWhiteSpace();
    QString path = item->text(1).stripWhiteSpace();
    QString file = path + name;
    QString type = "";
    if (m_type.isEmpty())
        type = QTextCodec::codecForName("GBK")->toUnicode("全部");
    else
        type = m_type;
    DSDisplayInfo info(file, type, this, "msginfo");
    info.exec();
}

// By name, the paths of the files count only after it. Entries without a path are types.
void DSFileManager::sortColumnFirst()
{
    QStringList withPath, all, noPath;
    withPath.clear();
    all.clear();
    noPath.clear();
    for (int i = 0; i < (int)g_strPageFile.size(); i++)
        for (int j = 0; j < (int)g_strPageFile[i].size(); j++)
            all.append(g_strPageFile[i][j]);
    g_strFile.erase(g_strFile.begin(), g_strFile.end());
    for (int i = 0; i < (int)g_strPageFile.size(); i++)
        g_strPageFile[i].erase(g_strPageFile[i].begin(), g_strPageFile[i].end());
    g_strPageFile.erase(g_strPageFile.begin(), g_strPageFile.end());
    for (QStringList::Iterator it = all.begin(); it != all.end(); ++it) {
        if ((*it).find("/") == -1)
            noPath.append(*it);
        else {
            QFileInfo fi(*it);
            QString name = fi.fileName();
            QString path = (*it).left((*it).length() - name.length());
            QString s = name + "<br>" + path;
            withPath.append(s);
        }
    }
    withPath.sort();
    if (m_ascending) {
        for (QStringList::Iterator it = withPath.begin(); it != withPath.end(); ++it) {
            QString s = (*it).stripWhiteSpace();
            int pos = s.find("<br>");
            QString name = s.left(pos);
            QString path = s.right(s.length() - pos - 4);
            QString file = path + name;
            if (g_strFile.size() == DS_FILE_ROWS) {
                g_strPageFile.push_back(g_strFile);
                g_strFile.erase(g_strFile.begin(), g_strFile.end());
                g_strFile.push_back(file);
            } else
                g_strFile.push_back(file);
        }
        for (QStringList::Iterator it = noPath.begin(); it != noPath.end(); ++it) {
            if (g_strFile.size() != DS_FILE_ROWS)
                g_strFile.push_back((*it).stripWhiteSpace());
            else {
                g_strPageFile.push_back(g_strFile);
                g_strFile.erase(g_strFile.begin(), g_strFile.end());
                g_strFile.push_back((*it).stripWhiteSpace());
            }
        }
        if (g_strFile.size()) {
            g_strPageFile.push_back(g_strFile);
            g_strFile.erase(g_strFile.begin(), g_strFile.end());
        }
        m_ascending = FALSE;
    } else {
        for (int i = withPath.count() - 1; i >= 0; i--) {
            QString s = withPath[i].stripWhiteSpace();
            int pos = s.find("<br>");
            QString name = s.left(pos);
            QString path = s.right(s.length() - pos - 4);
            QString file = path + name;
            if (g_strFile.size() != DS_FILE_ROWS)
                g_strFile.push_back(file);
            else {
                g_strPageFile.push_back(g_strFile);
                g_strFile.erase(g_strFile.begin(), g_strFile.end());
                g_strFile.push_back(file);
            }
        }
        for (QStringList::Iterator it = noPath.begin(); it != noPath.end(); ++it) {
            if (g_strFile.size() != DS_FILE_ROWS)
                g_strFile.push_back((*it).stripWhiteSpace());
            else {
                g_strPageFile.push_back(g_strFile);
                g_strFile.erase(g_strFile.begin(), g_strFile.end());
                g_strFile.push_back((*it).stripWhiteSpace());
            }
        }
        if (g_strFile.size()) {
            g_strPageFile.push_back(g_strFile);
            g_strFile.erase(g_strFile.begin(), g_strFile.end());
        }
        m_ascending = TRUE;
    }
}

void DSFileManager::closeEvent(QCloseEvent *e)
{
    g_strFile.erase(g_strFile.begin(), g_strFile.end());
    for (int i = 0; i < (int)g_strPageFile.size(); i++)
        g_strPageFile[i].erase(g_strPageFile[i].begin(), g_strPageFile[i].end());
    g_strPageFile.erase(g_strPageFile.begin(), g_strPageFile.end());
    g_AllTypeFile.erase(g_AllTypeFile.begin(), g_AllTypeFile.end());
    g_AllFile.clear();
    QDialog::closeEvent(e);
}

void DSFileManager::showListNoTypeWidget()
{
    if (m_noTypeWidget->isVisible())
        return;
    m_name = m_firstName;
    m_fromNoType = FALSE;
    QString title = tr("类别管理") + "/" + m_name;
    setCaption(title);
    SetCustomButtons(1);
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    m_type = "";
    for (int i = 0; i < DS_FILE_ROWS; i++)
        m_check[i + DS_FILE_ROWS]->setChecked(FALSE);
    m_all->setChecked(FALSE);
    m_typeShown = FALSE;
    m_files.clear();
    m_noTypeWidget->show();
    m_typeWidget->hide();
    m_total = 0;
    readNoTypeFile();
    resetStatusButton();
}

void DSFileManager::createWidget()
{
    QVBoxLayout *lay = new QVBoxLayout(this, 0);
    QHBoxLayout *head = new QHBoxLayout(this, 0);

    m_tabs = new QFrame(this);
    m_tabs->setFocusPolicy(QWidget::NoFocus);
    m_tabs->setFixedHeight(20);
    m_typeTab = new NK2SkinButton(m_tabs, QPixmap(DS_PICS + "tab_unsel.png"), QPixmap(DS_PICS + "tab_sel.png"),
                                  QPixmap(), tr("已加入类别文件"));
    m_typeTab->setFocusPolicy(QWidget::NoFocus);
    connect(m_typeTab, SIGNAL(clicked()), this, SLOT(showListFile()));
    m_noTypeTab = new NK2SkinButton(m_tabs, QPixmap(DS_PICS + "tab_unsel.png"), QPixmap(DS_PICS + "tab_sel.png"),
                                  QPixmap(), tr("未加入类别文件"));
    m_noTypeTab->setFocusPolicy(QWidget::NoFocus);
    connect(m_noTypeTab, SIGNAL(clicked()), this, SLOT(showListNoFile()));
    QHBoxLayout *tabs = new QHBoxLayout(m_tabs, 0, 2);
    tabs->addSpacing(5);
    tabs->addWidget(m_typeTab);
    tabs->addWidget(m_noTypeTab);
    tabs->addStretch(1);

    QWidget *all = new QWidget(this);
    all->setFocusPolicy(QWidget::NoFocus);
    all->setFixedWidth(30);
    m_all = new QCheckBox(all);
    m_all->setFocusPolicy(QWidget::NoFocus);
    connect(m_all, SIGNAL(clicked()), this, SLOT(checkStatus()));
    m_all->setGeometry(10, 4, 20, 20);
    m_header = new QHeader(2, this);
    m_header->setFocusPolicy(QWidget::NoFocus);
    connect(m_header, SIGNAL(clicked(int)), this, SLOT(sortFileName(int)));
    m_header->setLabel(0, tr("文件名"), 192);
    m_header->setLabel(1, tr("文件路径"), 100);
    m_header->setMovingEnabled(FALSE);
    m_header->setResizeEnabled(FALSE);
    head->addWidget(all);
    head->addWidget(m_header);

    m_typeWidget = new QWidget(this);
    m_typeWidget->setFocusPolicy(QWidget::NoFocus);
    m_noTypeWidget = new QWidget(this);
    m_noTypeWidget->setFocusPolicy(QWidget::NoFocus);
#ifdef NOAH_HOST_RESIZE
    m_typeWidget->setMinimumSize(320, 150);
    m_noTypeWidget->setMinimumSize(320, 150);
#else
    m_typeWidget->setFixedSize(320, 150);
    m_noTypeWidget->setFixedSize(320, 150);
#endif
    QHBoxLayout *typeLay = new QHBoxLayout(m_typeWidget, 0);
    QHBoxLayout *noTypeLay = new QHBoxLayout(m_noTypeWidget, 0);
    QWidget *typeChecks = new QWidget(m_typeWidget);
    typeChecks->setFocusPolicy(QWidget::NoFocus);
    typeChecks->setFixedWidth(30);
    QWidget *noTypeChecks = new QWidget(m_noTypeWidget);
    noTypeChecks->setFocusPolicy(QWidget::NoFocus);
    noTypeChecks->setFixedWidth(30);
    for (int i = 0; i < DS_FILE_ROWS; i++) {
        m_check[i] = new QCheckBox("", typeChecks);
        m_check[i]->setFocusPolicy(QWidget::NoFocus);
        connect(m_check[i], SIGNAL(clicked()), this, SLOT(saveCheckBoxStatus()));
        m_check[i]->move(10, 1 + 24 * i);
        m_check[i]->hide();
    }
    for (int i = 0; i < DS_FILE_ROWS; i++) {
        m_check[i + DS_FILE_ROWS] = new QCheckBox("", noTypeChecks);
        m_check[i + DS_FILE_ROWS]->setFocusPolicy(QWidget::NoFocus);
        connect(m_check[i + DS_FILE_ROWS], SIGNAL(clicked()), this, SLOT(saveCheckBoxStatus()));
        m_check[i + DS_FILE_ROWS]->move(10, 1 + 24 * i);
        m_check[i + DS_FILE_ROWS]->hide();
    }
    m_typeList = new QListView(m_typeWidget);
    m_typeList->installEventFilter(this);
    connect(m_typeList, SIGNAL(clicked(QListViewItem *)), this, SLOT(openSomeType(QListViewItem *)));
    m_typeList->setItemMargin(2);
    m_typeList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_typeList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_typeList->setFrameShape(QFrame::NoFrame);
    m_typeList->addColumn("fileName", 194);
    m_typeList->addColumn("filePath", 95);
    m_typeList->setAllColumnsShowFocus(TRUE);
    m_typeList->header()->hide();
    m_typeList->setSorting(-1);
    m_noTypeList = new QListView(m_noTypeWidget);
    m_noTypeList->installEventFilter(this);
    connect(m_noTypeList, SIGNAL(clicked(QListViewItem *)), this, SLOT(openSomeType(QListViewItem *)));
    m_noTypeList->setItemMargin(2);
    m_noTypeList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_noTypeList->setVScrollBarMode(QScrollView::AlwaysOff);
    m_noTypeList->setFrameShape(QFrame::NoFrame);
    m_noTypeList->addColumn("fileName", 194);
    m_noTypeList->addColumn("filePath", 95);
    m_noTypeList->setAllColumnsShowFocus(TRUE);
    m_noTypeList->header()->hide();
    m_noTypeList->setSorting(-1);
    typeLay->addWidget(typeChecks);
    typeLay->addWidget(m_typeList);
    noTypeLay->addWidget(noTypeChecks);
    noTypeLay->addWidget(m_noTypeList);
    m_noTypeWidget->hide();
#ifdef NOAH_HOST_RESIZE         // the lists set their widths in resizeEvent()
    m_typeList->setColumnWidthMode(1, QListView::Manual);
    m_noTypeList->setColumnWidthMode(1, QListView::Manual);
#endif

    m_status = new QFrame(this);
    m_status->setFocusPolicy(QWidget::NoFocus);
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
    printf("The pics path is : %s\n", (DS_PICS + "dsstatus.png").latin1());
    lay->addWidget(m_tabs);
    lay->addLayout(head);
    lay->addWidget(m_typeWidget);
    lay->addWidget(m_noTypeWidget);
    lay->addWidget(m_status);
}

// The check box over the list marks all files or none.
void DSFileManager::checkStatus()
{
    if (m_all->isChecked()) {
        if (m_typeShown) {
            for (int i = 0; i < DS_FILE_ROWS; i++)
                m_check[i]->setChecked(TRUE);
            for (int i = 0; i < DS_FILE_ROWS; i++)
                m_check[i + DS_FILE_ROWS]->setChecked(FALSE);
        } else {
            for (int i = 0; i < DS_FILE_ROWS; i++)
                m_check[i]->setChecked(FALSE);
            for (int i = 0; i < DS_FILE_ROWS; i++)
                m_check[i + DS_FILE_ROWS]->setChecked(TRUE);
        }
        for (int i = 0; i < m_total; i++)
            m_marked[i] = TRUE;
        QStringList list;       // vendor: not used
        list.clear();
        for (int i = 0; i < (int)g_strPageFile.size(); i++) {
            for (int j = 0; j < (int)g_strPageFile[i].size(); j++) {
                QString file = g_strPageFile[i][j].stripWhiteSpace();
                if (file.left(12) == "/mnt/UsrDisk")
                    file = file.replace(0, 12, "本地磁盘");
                else if (file.left(8) == "/mnt/mmc")
                    file = file.replace(0, 8, "存储卡");
                m_files.append(QTextCodec::codecForName("GBK")->toUnicode(file.latin1()));
            }
        }
    } else {
        if (m_typeShown) {
            for (int i = 0; i < 2 * DS_FILE_ROWS; i++)
                m_check[i]->setChecked(FALSE);
        } else {
            for (int i = 0; i < 2 * DS_FILE_ROWS; i++)
                m_check[i]->setChecked(FALSE);
        }
        for (int i = 0; i < m_total; i++)
            m_marked[i] = FALSE;
        m_files.clear();
    }
}

// By path. Entries without a path are types.
void DSFileManager::sortColumnSecond()
{
    QStringList withPath, all, noPath;
    withPath.clear();
    all.clear();
    noPath.clear();
    for (int i = 0; i < (int)g_strPageFile.size(); i++)
        for (int j = 0; j < (int)g_strPageFile[i].size(); j++)
            all.append(g_strPageFile[i][j]);
    g_strFile.erase(g_strFile.begin(), g_strFile.end());
    for (int i = 0; i < (int)g_strPageFile.size(); i++)
        g_strPageFile[i].erase(g_strPageFile[i].begin(), g_strPageFile[i].end());
    g_strPageFile.erase(g_strPageFile.begin(), g_strPageFile.end());
    for (QStringList::Iterator it = all.begin(); it != all.end(); ++it) {
        if ((*it).find("/") != -1)
            withPath.append(*it);
        else
            noPath.append(*it);
    }
    withPath.sort();
    if (m_ascending) {
        for (QStringList::Iterator it = withPath.begin(); it != withPath.end(); ++it) {
            if (g_strFile.size() != DS_FILE_ROWS)
                g_strFile.push_back((*it).stripWhiteSpace());
            else {
                g_strPageFile.push_back(g_strFile);
                g_strFile.erase(g_strFile.begin(), g_strFile.end());
                g_strFile.push_back((*it).stripWhiteSpace());
            }
        }
        for (QStringList::Iterator it = noPath.begin(); it != noPath.end(); ++it) {
            if (g_strFile.size() != DS_FILE_ROWS)
                g_strFile.push_back((*it).stripWhiteSpace());
            else {
                g_strPageFile.push_back(g_strFile);
                g_strFile.erase(g_strFile.begin(), g_strFile.end());
                g_strFile.push_back((*it).stripWhiteSpace());
            }
        }
        if (g_strFile.size()) {
            g_strPageFile.push_back(g_strFile);
            g_strFile.erase(g_strFile.begin(), g_strFile.end());
        }
        m_ascending = FALSE;
    } else {
        for (int i = withPath.count() - 1; i >= 0; i--) {
            QString file = withPath[i].stripWhiteSpace();
            if (g_strFile.size() != DS_FILE_ROWS) {
                g_strFile.push_back(file);
                continue;
            }
            g_strPageFile.push_back(g_strFile);
            g_strFile.erase(g_strFile.begin(), g_strFile.end());
            g_strFile.push_back(file);
        }
        for (QStringList::Iterator it = noPath.begin(); it != noPath.end(); ++it) {
            if (g_strFile.size() != DS_FILE_ROWS) {
                g_strFile.push_back((*it).stripWhiteSpace());
                continue;
            }
            g_strPageFile.push_back(g_strFile);
            g_strFile.erase(g_strFile.begin(), g_strFile.end());
            g_strFile.push_back((*it).stripWhiteSpace());
        }
        if (g_strFile.size()) {
            g_strPageFile.push_back(g_strFile);
            g_strFile.erase(g_strFile.begin(), g_strFile.end());
        }
        m_ascending = TRUE;
    }
}

void DSFileManager::readTypeListFile()
{
    int n = 0;
    int rows = 0;
    g_strFile.erase(g_strFile.begin(), g_strFile.end());
    for (int i = 0; i < (int)g_strPageFile.size(); i++)
        g_strPageFile[i].erase(g_strPageFile[i].begin(), g_strPageFile[i].end());
    g_strPageFile.erase(g_strPageFile.begin(), g_strPageFile.end());
    QStringList dirs;
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        dirs.append(tr(DS_DIR_USRDISK));
        dirs.append(tr(DS_DIR_SD));
    } else
        dirs.append(tr(DS_DIR_USRDISK));
    for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
        QFile file(*it + m_type + ".dat");
        if (!file.exists())
            puts("some type don't exists~");
        else {
            if (!file.open(IO_ReadOnly)) {
                puts("read file manager cpp failed~");
                return;
            }
            QTextStream ts(&file);
            while (!ts.atEnd()) {
                QString line = ts.readLine().stripWhiteSpace();
                QFile f(line);
                if (f.exists()) {
                    n++;
                    g_strFile.push_back(QTextCodec::codecForName("GBK")->fromUnicode(line));
                    rows++;
                    if (rows == DS_FILE_ROWS) {
                        g_strPageFile.push_back(g_strFile);
                        g_strFile.erase(g_strFile.begin(), g_strFile.end());
                        rows = 0;
                    }
                }
            }
            file.close();
        }
    }
    if (g_strFile.size()) {
        g_strPageFile.push_back(g_strFile);
        g_strFile.erase(g_strFile.begin(), g_strFile.end());
    }
    m_page = 0;
    m_typeList->clear();
    m_total = n;
    m_pages = g_strPageFile.size();
    if (m_pages) {
        for (int i = (int)g_strPageFile[m_page].size() - 1; i >= 0; i--) {
            QString file = g_strPageFile[m_page][i].stripWhiteSpace();
            QFileInfo fi(file);
            QString name = fi.fileName();
            QString path = file.left(file.length() - name.length());
            if (path.left(12) == "/mnt/UsrDisk")
                path = path.replace(0, 12, "本地磁盘");
            else if (path.left(8) == "/mnt/mmc")
                path = path.replace(0, 8, "存储卡");
            QString ext = fi.extension(FALSE).lower();
            QPixmap pix;
            DS_LOAD_ICON(pix, ext, path)
            QListViewItem *item = new QListViewItem(m_typeList);
            item->setPixmap(0, pix);
            item->setText(0, QString(" ") + QTextCodec::codecForName("GBK")->toUnicode(name.latin1()));
            item->setText(1, QTextCodec::codecForName("GBK")->toUnicode(path.latin1()));
        }
        m_typeList->setCurrentItem(m_typeList->firstChild());
        m_typeList->setSelected(m_typeList->firstChild(), TRUE);
    } else {
        m_pages = 1;
        m_total = 0;
    }
    m_label->setText(tr("共有文件%1 第%2页 共%3页").arg(m_total).arg(m_page + 1).arg(m_pages));
    showCheckBoxVisible();
    resetStatusButton();
    if (m_marked) {
        delete[] m_marked;
        m_marked = 0;
    }
#ifdef __mips__
    m_marked = new char[m_total + 1];
#else                           // vendor: whole pages are read
    m_marked = new char[m_total + DS_FILE_ROWS];
    memset(m_marked, 0, m_total + DS_FILE_ROWS);
#endif
    for (int i = 0; i < m_total; i++)
        m_marked[i] = FALSE;
}

void DSFileManager::pageDown()
{
    if (m_page < m_pages - 1) {
        m_page++;
        showListType();
        showCheckBoxVisible();
        for (int i = 0; i < DS_FILE_ROWS; i++) {
            if (m_marked[m_page * DS_FILE_ROWS + i] == TRUE) {
                if (m_typeShown)
                    m_check[i]->setChecked(TRUE);
                else
                    m_check[i + DS_FILE_ROWS]->setChecked(TRUE);
            } else {
                if (m_typeShown)
                    m_check[i]->setChecked(FALSE);
                else
                    m_check[i + DS_FILE_ROWS]->setChecked(FALSE);
            }
        }
        resetStatusButton();
    }
}

void DSFileManager::setExitChangeFlag()
{
    m_changed = FALSE;
}

void DSFileManager::init()
{
    g_strFile.erase(g_strFile.begin(), g_strFile.end());
    for (int i = 0; i < (int)g_strPageFile.size(); i++)
        g_strPageFile[i].erase(g_strPageFile[i].begin(), g_strPageFile[i].end());
    g_strPageFile.erase(g_strPageFile.begin(), g_strPageFile.end());
    g_AllTypeFile.erase(g_AllTypeFile.begin(), g_AllTypeFile.end());
    m_tabs = 0;
    m_status = 0;
    m_all = 0;
    m_header = 0;
    m_typeList = 0;
    m_noTypeList = 0;
    m_typeWidget = 0;
    m_noTypeWidget = 0;
    m_label = 0;
    m_typeTab = 0;
    m_noTypeTab = 0;
    m_up = 0;
    m_down = 0;
    for (int i = 0; i < 2 * DS_FILE_ROWS; i++)
        m_check[i] = 0;
    m_pages = 0;
    m_total = 0;
    m_page = 0;
    m_ascending = FALSE;
    m_marked = 0;
    m_changeType = 0;
    m_files.clear();
    m_typeShown = TRUE;
    m_name = "";
    m_firstName = "";
    m_changed = FALSE;
    m_fromNoType = FALSE;
}

void DSFileManager::readNoTypeFile()
{
    QStringList dirs;
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        dirs.append(tr(DS_DIR_USRDISK));
        dirs.append(tr(DS_DIR_SD));
    } else
        dirs.append(tr(DS_DIR_USRDISK));
    g_strFile.erase(g_strFile.begin(), g_strFile.end());
    for (int i = 0; i < (int)g_strPageFile.size(); i++)
        g_strPageFile[i].erase(g_strPageFile[i].begin(), g_strPageFile[i].end());
    g_strPageFile.erase(g_strPageFile.begin(), g_strPageFile.end());
    g_AllFile.clear();
    QStringList types;
    types.clear();
    for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
        if (*it == tr(DS_DIR_USRDISK)) {
            g_AllTypeFile.erase(g_AllTypeFile.begin(), g_AllTypeFile.end());
            if (NSLD_Search_GetIndexFiles(NSLD_INDEX_USRDISK, g_AllTypeFile)) {
                puts("get file failed~");
                return;
            }
        } else {
            g_AllTypeFile.erase(g_AllTypeFile.begin(), g_AllTypeFile.end());
            if (NSLD_Search_GetIndexFiles(NSLD_INDEX_SD, g_AllTypeFile)) {
                puts("get file failed~");
                return;
            }
        }
        for (int i = 0; i < (int)g_AllTypeFile.size(); i++)
            g_AllFile.append(g_AllTypeFile[i].c_str());
        QFile file(*it + "type.dat");
        if (!file.exists()) {
            puts("no type filename not exists~");
            continue;
        }
        if (!file.open(IO_ReadOnly)) {
            puts("read fileType failed~");
            return;
        }
        QTextStream ts(&file);
        while (!ts.atEnd()) {
            QString line = QTextCodec::codecForName("gbk")->fromUnicode(ts.readLine().stripWhiteSpace());
            int pos = line.find("<br>");
            QString name = line.left(pos);
            QString date = line.right(line.length() - pos - 4);
            if (NSLD_Search_compare(types, name) == -1)
                types.append(name);
        }
        file.close();
    }
    if (types.count() != 0) {
        for (QStringList::Iterator type = types.begin(); type != types.end(); ++type) {
            for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
                QFile file(*it + QTextCodec::codecForName("gbk")->toUnicode((*type).latin1()) + ".dat");
                if (!file.exists()) {
                    puts("file manager some type not exists~");
                    continue;
                }
                if (!file.open(IO_ReadOnly)) {
                    puts("read someFileType failed~");
                    return;
                }
                QStringList files;
                files.clear();
                QTextStream ts(&file);
                while (!ts.atEnd())
                    files.append(ts.readLine().stripWhiteSpace());
                file.close();
                for (QStringList::Iterator f = files.begin(); f != files.end(); ++f) {
                    QString s = QTextCodec::codecForName("gbk")->fromUnicode(*f).data();
                    if (NSLD_Search_compare(g_AllFile, s) == -1)
                        puts("not find the sentence(is not possable~)");
                    else
                        g_AllFile.remove(s);
                }
            }
        }
        if (g_AllFile.count()) {
            for (int i = 0; i < (int)g_AllFile.count(); i++) {
                QString file = g_AllFile[i].stripWhiteSpace();
                if (g_strFile.size() != DS_FILE_ROWS) {
                    g_strFile.push_back(file);
                    m_total++;
                } else {
                    g_strPageFile.push_back(g_strFile);
                    g_strFile.erase(g_strFile.begin(), g_strFile.end());
                    g_strFile.push_back(file);
                    m_total++;
                }
            }
        }
        if (g_strFile.size()) {
            g_strPageFile.push_back(g_strFile);
            g_strFile.erase(g_strFile.begin(), g_strFile.end());
        }
        m_noTypeList->clear();
        m_page = 0;
        m_pages = g_strPageFile.size();
        if (m_pages) {
            for (int i = (int)g_strPageFile[m_page].size() - 1; i >= 0; i--) {
                QString file = g_strPageFile[m_page][i].stripWhiteSpace();
                QFileInfo fi(file);
                QString name = fi.fileName();
                QString path = "";
                if (file.find("/") != -1) {
                    path = file.left(file.length() - name.length());
                    if (path.left(12) == "/mnt/UsrDisk")
                        path = path.replace(0, 12, "本地磁盘");
                    else if (path.left(8) == "/mnt/mmc")
                        path = path.replace(0, 8, "存储卡");
                } else
                    path = "";
                QString ext = fi.extension(FALSE).lower();
                QPixmap pix;
                DS_LOAD_ICON(pix, ext, path)
                QListViewItem *item = new QListViewItem(m_noTypeList);
                item->setPixmap(0, pix);
                item->setText(0, QString(" ") + QTextCodec::codecForName("GBK")->toUnicode(name.latin1()));
                item->setText(1, QTextCodec::codecForName("GBK")->toUnicode(path.latin1()));
            }
            m_noTypeList->setCurrentItem(m_noTypeList->firstChild());
            m_noTypeList->setSelected(m_noTypeList->firstChild(), TRUE);
        } else {
            m_pages = 1;
            m_total = 0;
        }
#ifndef __mips__                // vendor: only those of the first page
        m_total = g_AllFile.count();
#endif
        m_label->setText(tr("共有文件%1 第%2页 共%3页").arg(m_total).arg(m_page + 1).arg(m_pages));
        showCheckBoxVisible();
        if (m_marked) {
            delete[] m_marked;
            m_marked = 0;
        }
#ifdef __mips__
        m_marked = new char[m_total + 1];
#else                           // vendor: whole pages are read
        m_marked = new char[m_total + DS_FILE_ROWS];
        memset(m_marked, 0, m_total + DS_FILE_ROWS);
#endif
        for (int i = 0; i < m_total; i++)
            m_marked[i] = FALSE;
    } else {
        for (int i = 0; i < (int)g_AllFile.count(); i++) {
            QString file = g_AllFile[i].stripWhiteSpace();
            if (g_strFile.size() != DS_FILE_ROWS)
                g_strFile.push_back(file);
            else {
                g_strPageFile.push_back(g_strFile);
                g_strFile.erase(g_strFile.begin(), g_strFile.end());
                g_strFile.push_back(file);
            }
        }
        if (g_strFile.size()) {
            g_strPageFile.push_back(g_strFile);
            g_strFile.erase(g_strFile.begin(), g_strFile.end());
        }
        m_noTypeList->clear();
        m_total = 0;
        m_page = 0;
        m_pages = g_strPageFile.size();
        if (m_pages) {
            for (int i = (int)g_strPageFile[m_page].size() - 1; i >= 0; i--) {
                m_total++;
                QString file = g_strPageFile[m_page][i].stripWhiteSpace();
                QFileInfo fi(file);
                QString name = fi.fileName();
                QString path = "";
                if (file.find("/") != -1) {
                    path = file.left(file.length() - name.length());
                    if (path.left(12) == "/mnt/UsrDisk")
                        path = path.replace(0, 12, "本地磁盘");
                    else if (path.left(8) == "/mnt/mmc")
                        path = path.replace(0, 8, "存储卡");
                } else
                    path = "";
                QString ext = fi.extension(FALSE).lower();
                QPixmap pix;
                DS_LOAD_ICON(pix, ext, path)
                QListViewItem *item = new QListViewItem(m_noTypeList);
                item->setPixmap(0, pix);
                item->setText(0, QString(" ") + QTextCodec::codecForName("GBK")->toUnicode(name.latin1()));
                item->setText(1, QTextCodec::codecForName("GBK")->toUnicode(path.latin1()));
            }
            m_noTypeList->setCurrentItem(m_noTypeList->firstChild());
            m_noTypeList->setSelected(m_noTypeList->firstChild(), TRUE);
        } else {
            m_pages = 1;
            m_total = 0;
        }
        m_label->setText(tr("共有文件%1 第%2页 共%3页").arg(m_total).arg(m_page + 1).arg(m_pages));
        showCheckBoxVisible();
        if (m_marked) {
            delete[] m_marked;
            m_marked = 0;
        }
#ifdef __mips__
        m_marked = new char[m_total + 1];
#else                           // vendor: whole pages are read
        m_marked = new char[m_total + DS_FILE_ROWS];
        memset(m_marked, 0, m_total + DS_FILE_ROWS);
#endif
        for (int i = 0; i < m_total; i++)
            m_marked[i] = FALSE;
    }
}

void DSFileManager::showListNoFile()
{
    QTimer::singleShot(100, this, SLOT(ListNoTypeWidget()));
}

void DSFileManager::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_typeShown) {
            if (m_typeList->childCount())
                changeType();
        } else {
            if (m_noTypeList->childCount())
                changeType();
        }
        break;
    case WindowDecorationInterface::ExtraB:
        if (m_typeList->childCount())
            remove();
        break;
    default:
        break;
    }
}

// Takes the marked files out of the type.
void DSFileManager::remove()
{
    if (m_files.count()) {
        if (!QMessageBox::warning(this, tr("提示"), tr("是否移除当前选择的文件"), tr("是"), tr("否"))) {
            QStringList dirs;
            dirs.clear();
            if (NSLD_Search_judgeSD()) {
                dirs.append(tr(DS_DIR_USRDISK));
                dirs.append(tr(DS_DIR_SD));
            } else
                dirs.append(tr(DS_DIR_USRDISK));
            for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
                QFile file(*it + m_type + ".dat");
                if (!file.exists()) {
                    puts("file manager remove~");
                    continue;
                }
                if (!file.open(IO_ReadOnly)) {
                    puts("read file failed~");
                    return;
                }
                QStringList files;
                files.clear();
                QTextStream ts(&file);
                while (!ts.atEnd())
                    files.append(ts.readLine());
                file.close();
                for (QStringList::Iterator f = m_files.begin(); f != m_files.end(); ++f) {
                    QString s = (*f).stripWhiteSpace();
                    if (s.left(4) == tr("本地磁盘"))
                        s = s.replace(0, 4, tr("/mnt/UsrDisk"));
                    else if (s.left(3) == tr("存储卡"))
                        s = s.replace(0, 3, tr("/mnt/mmc"));
                    if (NSLD_Search_compare(files, s) == -1)
                        puts("compare failed~");
                    else
                        files.remove(s);
                }
                QFile out(*it + m_type + ".dat");
                if (!out.open(IO_WriteOnly)) {
                    puts("write oldType failed~");
                    return;
                }
                QTextStream os(&out);
                for (QStringList::Iterator f = files.begin(); f != files.end(); ++f) {
                    QString s = (*f).stripWhiteSpace();
                    os << s;
                    os << "\n";
                }
                out.close();
            }
            g_strFile.erase(g_strFile.begin(), g_strFile.end());
            for (int i = 0; i < (int)g_strPageFile.size(); i++)
                g_strPageFile[i].erase(g_strPageFile[i].begin(), g_strPageFile[i].end());
            g_strPageFile.erase(g_strPageFile.begin(), g_strPageFile.end());
            m_page = 0;
            for (int i = 0; i < 2 * DS_FILE_ROWS; i++)
                m_check[i]->setChecked(FALSE);
            m_all->setChecked(FALSE);
            m_typeShown = TRUE;
            m_files.clear();
            m_typeList->clear();
            readTypeListFile();
            resetStatusButton();
        }
    } else
        QMessageBox::warning(this, tr("提示"), tr("请选择文件"), tr("确定"));
}

void DSFileManager::ChangeFlagOK()
{
    m_changed = TRUE;
}

void DSFileManager::sortFileName(int column)
{
    if (column == 0)
        sortColumnFirst();
    else
        sortColumnSecond();
    m_page = 0;
    showListType();
    showCheckBoxVisible();
    resetStatusButton();
}

void DSFileManager::ListNoTypeWidget()
{
    DSTip *tip = new DSTip(DSTip::NoTypeWidget, this, "tip");
    if (!tip)
        printf("分配内存有误");
    else
        tip->exec();
}

void DSFileManager::ListFile()
{
    DSTip *tip = new DSTip(DSTip::TypeListFile, this, "tip");
    if (!tip)
        printf("分配内存有误");
    else
        tip->exec();
}

DSFileManager::DSFileManager(const QString &type, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel)
{
    QFont font;
    QFontMetrics fm(font);
    int w = fm.width(tr("类别管理") + "/" + type);
    QString title = tr("类别管理") + "/" + type;
    if (w >= 166) {
        title.truncate(11);
        title = title + "...";
    }
    setCaption(title);
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#else
    setFixedSize(320, 214);
#endif
    SetCustomButtons(2);
    m_type = type;
    init();
    m_firstName = type;
    createWidget();
    QTimer::singleShot(0, this, SLOT(ListFile()));
}

void DSFileManager::ListSomeFile()
{
    DSTip *tip = new DSTip(DSTip::SomeType, this, "tip");
    if (!tip)
        printf("分配内存有误");
    else
        tip->exec();
}

void DSFileManager::changeType()
{
    if ( m_typeWidget->isVisible() && m_typeList->childCount() == 0 ) {
        QMessageBox::warning(this, tr("提示"), tr("请选择文件"), tr("确定"));
        return;
    }
    if ( m_noTypeWidget->isVisible() && m_noTypeList->childCount() == 0 ) {
        QMessageBox::warning(this, tr("提示"), tr("请选择文件"), tr("确定"));
        return;
    }
    int i;
    for (i = 0; i < m_total; i++) {
        if (m_marked[i] == TRUE)
            break;
    }
    if (i >= m_total) {
        QMessageBox::warning(this, tr("提示"), tr("请选择文件"), tr("确定"));
        return;
    }
    for (QStringList::Iterator it = m_files.begin(); it != m_files.end(); ++it) {
        if ((*it).find("/") == -1) {
            QMessageBox::warning(this, tr("提示"), tr("文件夹不可以更换类别!"), tr("确定"));
            return;
        }
    }
    m_changeType = new DSChangeType(this);
    connect(m_changeType, SIGNAL(exitWindow()), this, SLOT(setExitChangeFlag()));
    connect(m_changeType, SIGNAL(changeTypeOK()), this, SLOT(ChangeFlagOK()));
    m_changeType->setFileChange(m_files, m_type);
    m_changeType->exec(FALSE);
    if (m_changed) {
        m_files.clear();
        if (m_typeShown)
            m_typeList->clear();
        else
            m_noTypeList->clear();
        m_all->setChecked(FALSE);
        g_strFile.erase(g_strFile.begin(), g_strFile.end());
        for (int i = 0; i < (int)g_strPageFile.size(); i++)
            g_strPageFile[i].erase(g_strPageFile[i].begin(), g_strPageFile[i].end());
        g_strPageFile.erase(g_strPageFile.begin(), g_strPageFile.end());
        m_page = 0;
        m_total = 0;
        if (m_typeShown)
            readTypeListFile();
        else
            readNoTypeFile();
        resetStatusButton();
        for (int i = 0; i < 2 * DS_FILE_ROWS; i++)
            m_check[i]->setChecked(FALSE);
    }
}
