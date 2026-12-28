// MLearn (see mlearn.h).

#include <qlabel.h>             // not needed; with it the compiler makes the same code as the vendor's
#include "mylistview.h"
#include "ezitembtn.h"
#include "mlearn.h"
#include <qapplication.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qtextcodec.h>
#include <unistd.h>
#include <qvaluelist.h>         // not needed; with it the compiler makes the same code as the vendor's
#include "mlpublic.h"
#include <qpainter.h>           // not needed; with it the compiler makes the same code as the vendor's
#include <qpe/applnk.h>
#include <qmessagebox.h>
#include <qlistview.h>
#include <qdialog.h>            // not needed; with it the compiler makes the same code as the vendor's
#include <qlineedit.h>          // not needed; with it the compiler makes the same code as the vendor's
#include <qfont.h>              // not needed; with it the compiler makes the same code as the vendor's
#include <ftw.h>
#include "ezlistitem.h"
#include <stdlib.h>
#include <qfileinfo.h>
#include <qpe/config.h>
#include <qpe/global.h>
#include <qpe/qcopenvelope_qws.h>
#include <qdir.h>
#include <qpe/qpeapplication.h>
#include <qimage.h>
#include <qregexp.h>            // not needed; with it the compiler makes the same code as the vendor's
#include <nmfilebrowser.h>
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahmedialist.h>
#endif
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

inline void MLearn::repaintTitle()
{
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

extern QString MlInfo;

static int s_pathCount;             // the number of directories in s_paths

MLearn::MLearn(int subject, const QString &, QWidget *parent, const char *name, WFlags f, bool)
    : NMQDialog(parent, name, f), m_browser(0), m_item(0), m_button(0), m_dir("")
{
    m_unused6 = 0;
#ifndef __mips__                // vendor: the first two read before they are set
    m_view = 0;
    m_count = 0;
    m_start = 0;
#endif
    m_index = subject;
    QString title = QString::fromLatin1(subjectNames[subject]);
    m_subject = title.stripWhiteSpace();
    m_subject = m_subject.left(4);
    setCaption(tr(m_subject));
    clearWFlags(WStyle_Minimize);
    setWFlags(WStyle_ContextHelp);
    SetCustomButtons(4);
    setFont(QFont(QString("noah"), 16));
    m_config = new Config(MlInfo.ascii(), Config::File);
    initUI();
}

bool MLearn::isEmptyList() const
{
#ifndef __mips__
    if (!m_view)
        return true;
#endif
    return m_view->firstChild() == 0;
}

void MLearn::initDirList()
{
    m_allButton = new EZItembtn(tr(QString("全部")), 0, m_path, QString("button_2.png"),
                                QString("button_3.png"));
    m_bar->insertItem(m_allButton);
    s_dirs.clear();
    m_dirCount = 0;
    m_config->setGroup(m_subject);
    m_count = 0;
    m_files.clear();
    m_sizes.clear();
    m_view->clear();
    FirstEntryInit();
    if (isHistoryExist()) {
        m_dir = getHistory();
        if (tr(QString("全部")).compare(m_dir) == 0) {
            for (int i = 0; i < m_dirCount; i++)
                readConfig(s_dirs[i]);
            m_view->setSelected(m_view->firstChild(), TRUE);
            m_bar->setCurrentItem(0);
        } else {
            for (int i = 0; i < m_dirCount; i++) {
                if (s_dirs[i].compare(m_dir) == 0) {
                    readConfig(s_dirs[i]);
                    readConfig(s_dirs[i] + "add");
                    m_bar->setCurrentItem(i + 1);
                    m_bar->setCurrentItemVisible();
                    m_view->setSelected(m_view->firstChild(), TRUE);
                    break;
                }
            }
        }
    } else {
        m_bar->setCurrentItem(0);
        m_dir = tr(QString("全部"));
        GetAllFilelist();
    }
}

void MLearn::deleteItem(int index)
{
#ifdef NOAH_HOST_PORT           // vendor: a size taken out is another file's too
    if (index < 0 || index >= m_count)
        return;
    if (readAddConfig(m_dir)) {
        QValueList<QString> rest;
        for (int i = 0; i + 1 < (int)m_addList.count(); i += 2) {
            if (m_addList[i] != m_files[index]) {
                rest.append(m_addList[i]);
                rest.append(m_addList[i + 1]);
            }
        }
        m_addList = rest;
        saveAddConfig(m_dir);
    }
    // vendor: the entries behind it keep their numbers and open the file after theirs
    for (QListViewItem *it = m_view->firstChild(); it; it = it->nextSibling()) {
        int n = it->text(3).toInt();
        if (n > index)
            it->setText(3, QString::number(n - 1));
    }
#else
    if (readAddConfig(m_dir)) {
        m_addList.remove(m_files[index]);
        m_addList.remove(m_sizes[index]);
        saveAddConfig(m_dir);
    }
#endif
    for (int i = index; i < m_count - 1; i++) {
        m_files[i] = m_files[i + 1];
        m_sizes[i] = m_sizes[i + 1];
    }
    QListViewItem *item = m_view->currentItem();
    m_view->takeItem(item);
    m_files.remove(m_count - 1);
    m_sizes.remove(m_count - 1);
    m_count--;
    m_start = 0;
    m_view->setSelected(m_view->firstChild(), TRUE);
    if (tr(QString("全部")).compare(m_dir) != 0)
        saveConfig(m_dir);
}

void MLearn::ButtonClicked(WindowDecorationInterface::Button button)
{
    bool empty = isEmptyList();
    bool all = isAll();
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        if (!empty)
            clearFile();
        break;
    case WindowDecorationInterface::ExtraB:
        if (!empty)
            deleteFile();
        break;
    case WindowDecorationInterface::ExtraC:
        updateFile();
        break;
    case WindowDecorationInterface::ExtraD:
        if (!all)
            addFile();
        break;
    default:
        break;
    }
}

void MLearn::saveHistory()
{
    m_config->setGroup(m_subject);
    m_config->writeEntry(m_subject + "last", m_dir);
    m_config->write();
}

QString MLearn::getHistory()
{
    m_config->setGroup(m_subject);
    return m_config->readEntry(m_subject + "last", QString::null);
}

static inline void syncDisk()
{
#ifndef NOAH_HOST_PORT          // the device's flash
    sync();
    system("cat /proc/jz/ssfdc");
#endif
}

void MLearn::updateFile()
{
    m_count = 0;
    m_start = 0;
    m_view->clear();
    if (tr(QString("全部")).compare(m_dir) == 0) {
        getAllFiles();
        int n = s_dirs.count();
        for (int i = 0; i < n; i++)
            readConfig(s_dirs[i] + "add");
    } else {
        readAll(m_dir);
        readConfig(m_dir + "add");
    }
    if (m_count == 0) {
        QMessageBox box(tr("提示"), tr("没找到相关文件"), QMessageBox::Information, QMessageBox::Yes, 0, 0,
                        this);
        box.setButtonText(QMessageBox::Yes, tr("确定"));
        QTimer::singleShot(2000, &box, SLOT(close()));
        box.exec();
    }
    m_view->setSelected(m_view->firstChild(), TRUE);
    repaintTitle();
}

void MLearn::addFile()
{
    QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    if (!m_browser) {
        m_browser = new NMFileBrowser();
        m_browser->setMultiSelection(FALSE);
        connect(m_browser, SIGNAL(lostFocus()), this, SLOT(endOpenFile()));
    }
    m_browser->setDir(QString::fromLocal8Bit(ML_USR_PATH));
    m_browser->changeCaption(tr("添加"));
    m_browser->setNameFilter(QString(ML_FILTER));
    m_browser->showMaximized();
}

bool MLearn::isHistoryExist() const
{
    m_config->setGroup(m_subject);
    return m_config->hasKey(m_subject + "last");
}

int MLearn::readAddConfig(QString dir)
{
    int n = 0;
    m_addList.clear();
    QString key = dir + "add";
    m_config->setGroup(m_subject);
    if (m_config->hasKey(key)) {
        QString value = m_config->readEntry(key, QString::null);
        if (!value.isNull()) {
            n = section(value);
            for (int i = 0; i < n; i++) {
                QString part = s_sections[i];
                m_addList.append(part);
            }
        }
    } else {
        m_config->writeEntry(key, QString::null);
        m_config->write();
    }
    return n;
}

void MLearn::saveAddConfig(QString dir)
{
    m_config->setGroup(m_subject);
    QString value = QString::null;
    QValueList<QString>::Iterator it;
    for (it = m_addList.begin(); it != m_addList.end(); ++it) {
        value = value += *it;
        value = value += QString(",,");
    }
    m_config->writeEntry(dir + "add", value);
    m_config->write();
}

void MLearn::FirstEntryInit()
{
    if (m_index == 0) {
        m_dirCount = 7;
        for (int i = 0; i < 7; i++) {
            s_dirs[i] = QTextCodec::codecForName("GBK")->toUnicode(dirsEnglish[i]);
            m_button = new EZItembtn(s_dirs[i], i + 1, m_path, QString("button_1.png"),
                                     QString("button_3.png"));
            m_bar->insertItem(m_button);
        }
    }
    if (m_index >= 1 && m_index <= 4) {
        m_dirCount = 5;
        for (int i = 0; i < 5; i++) {
            s_dirs[i] = QTextCodec::codecForName("GBK")->toUnicode(dirsScience[i]);
            m_button = new EZItembtn(s_dirs[i], i + 1, m_path, QString("button_1.png"),
                                     QString("button_3.png"));
            m_bar->insertItem(m_button);
        }
    } else if (m_index >= 5 && m_index <= 9) {
        m_dirCount = 4;
        for (int i = 0; i < 4; i++) {
            s_dirs[i] = QTextCodec::codecForName("GBK")->toUnicode(dirsArts[i]);
            m_button = new EZItembtn(s_dirs[i], i + 1, m_path, QString("button_1.png"),
                                     QString("button_3.png"));
            m_bar->insertItem(m_button);
        }
    }
    m_bar->reNew();
}

// ftw() callback: collects the directories.
int fn(const char *file, const struct stat *, int flag)
{
    if (flag == FTW_D) {
        s_paths[s_pathCount] = file;
        s_pathCount++;
        return 0;
    }
    return 0;
}

void MLearn::saveConfig(QString dir)
{
    m_config->setGroup(m_subject);
    QString value = QString::null;
    for (int i = m_start; i < m_count; i++) {
        value += m_files[i];
        value += QString(",,");
        value += m_sizes[i];
        value += QString(",,");
    }
    m_config->writeEntry(dir, value);
    m_config->write();
}

MLearn::~MLearn()
{
    saveHistory();
    closeConfig();
}

void MLearn::readAll(const QString &dir)
{
    s_pathCount = 0;
    s_paths.clear();
    QString name = QTextCodec::codecForName("GBK")->fromUnicode(dir);
    QString usrPath = QString::fromLocal8Bit(ML_USR_PATH + m_subject + "/" + name + "/");
    QString cardPath = QString::fromLocal8Bit(ML_CARD_PATH + m_subject + "/" + name + "/");
    QString usrName = ML_USR_PATH + m_subject + "/" + name + "/";
    QString cardName = ML_CARD_PATH + m_subject + "/" + name + "/";
    QDir usrDir(usrPath);
    QDir cardDir(cardPath);
#ifdef NOAH_HOST_PORT
    QStringList names;
    if (usrDir.isReadable())
        names = noahFindMedia(usrName.latin1(), "nwc nwe nwf nwm nwo nwx");
    if (cardDir.isReadable())
        names += noahFindMedia(cardName.latin1(), "nwc nwe nwf nwm nwo nwx");
    QList<QFileInfo> files;
    files.setAutoDelete(TRUE);
    for (QStringList::Iterator n = names.begin(); n != names.end(); ++n)
        files.append(new QFileInfo(QString::fromLocal8Bit(*n)));
    {
        {
            QListIterator<QFileInfo> it(files);
#else
    if (usrDir.isReadable())
        ftw(usrName.latin1(), fn, 300);
    if (cardDir.isReadable())
        ftw(cardName.latin1(), fn, 300);
    for (int i = 0; i < s_pathCount; i++) {
        QString path = QString::fromLocal8Bit(s_paths[i]);
        QDir d(path);
        if (!d.isReadable()) {
            qWarning("------MLearnlist::initFileList()------Path:: %s .", d.absPath().latin1());
            continue;
        }
        const QFileInfoList *list = d.entryInfoList(QString(ML_FILTER), QDir::Files, QDir::Time);
        if (list) {
            QFileInfoListIterator it(*list);
#endif
            QFileInfo *info;
            while ((info = it.current())) {
                m_item = new QListViewItem(m_view);
                m_files[m_count] = info->filePath();
                if (info->size() > 1024 * 1024) {
                    double size = info->size() / 1024;
                    size = size / 1024;
                    m_sizeText = QString("%1M").arg(size, 0, 'f', 1);
                } else {
                    double size = info->size() / 1024;
                    m_sizeText = QString("%1K").arg(size, 0, 'f', 0);
                }
                m_sizes[m_count] = m_sizeText;
                QPixmap pix(m_path + info->extension(FALSE) + QString(".png"));
                m_item->setPixmap(0, pix);
                m_item->setText(1, info->baseName());
                m_item->setText(2, m_sizeText);
                m_item->setText(3, QString::number(m_count));
                m_view->insertItem(m_item);
                m_count++;
                ++it;
            }
        }
    }
    saveConfig(dir);
}

bool MLearn::isAll() const
{
    return tr(QString("全部")).compare(m_dir) == 0;
}

// Reads the files of all categories; without the subject's directory makes the directories
// instead, on the user disk and the card.
void MLearn::getAllFiles()
{
    QDir usrRoot(QString::fromLocal8Bit("/mnt/UsrDisk/学习/"));
    QDir cardRoot(QString::fromLocal8Bit("/mnt/mmc/学习/"));
    QString usrPath = QString::fromLocal8Bit(ML_USR_PATH + m_subject);
    QString cardPath = QString::fromLocal8Bit(ML_CARD_PATH + m_subject);
    QString usrBase = QString::fromLocal8Bit(ML_USR_PATH);
    QString cardBase = QString::fromLocal8Bit(ML_CARD_PATH);
    QDir usrBaseDir(usrBase);
    QDir cardBaseDir(cardBase);
    QDir usrDir(usrPath);
    QDir cardDir(cardPath);
    if (usrDir.isReadable()) {
        m_count = 0;
        m_files.clear();
        m_sizes.clear();
        for (int i = 0; i < m_dirCount; i++) {
            m_start = m_count;
            readAll(s_dirs[i]);
        }
    } else {
        if (!usrRoot.isReadable()) {
            usrRoot.mkdir(QString::fromLocal8Bit("/mnt/UsrDisk/学习/"));
            syncDisk();
        }
        if (!usrBaseDir.isReadable()) {
            usrBaseDir.mkdir(usrBase);
            syncDisk();
        }
#ifdef NOAH_HOST_PORT
        if (!usrDir.isReadable()) {      // vendor: asks for the directory above
            usrDir.mkdir(usrPath);
#else
        if (!usrBaseDir.isReadable()) {
            usrDir.mkdir(usrPath);
#endif
            syncDisk();
        }
        for (int i = 0; i < m_dirCount; i++) {
            QString name = QTextCodec::codecForName("GBK")->fromUnicode(s_dirs[i]);
            QString path = QString::fromLocal8Bit(ML_USR_PATH + m_subject + "/" + name);
            QFileInfo info(path);
            if (!info.exists()) {
                usrDir.mkdir(path);
                syncDisk();
            }
        }
        QDir card(QString("/mnt/mmc/"));
        if (card.isReadable()) {
            if (!cardRoot.isReadable()) {
                cardRoot.mkdir(QString::fromLocal8Bit("/mnt/mmc/学习/"));
                syncDisk();
            }
            if (!cardBaseDir.isReadable()) {
                cardBaseDir.mkdir(cardBase);
                syncDisk();
            }
            if (!cardDir.isReadable()) {
                cardDir.mkdir(cardPath);
                syncDisk();
            }
            for (int i = 0; i < m_dirCount; i++) {
                QString name = QTextCodec::codecForName("GBK")->fromUnicode(s_dirs[i]);
                QString path = QString::fromLocal8Bit(ML_CARD_PATH + m_subject + "/" + name);
                QFileInfo info(path);
                if (!info.exists()) {
                    cardDir.mkdir(path);
                    syncDisk();
                }
            }
        }
    }
}

void MLearn::endOpenFile()
{
    int n = m_view->childCount();
    QDir dir(QString::fromLocal8Bit(ML_USR_PATH));
    if (m_browser->result() == QDialog::Accepted) {
        if (m_browser->selectedItem()) {
            QFileInfo info(m_browser->selectedItem()->getFilePath());
            for (int i = 0; i < n; i++) {
                if (m_files[i] == info.filePath())
                    return;
            }
            m_item = new QListViewItem(m_view);
            m_files[n] = info.filePath();
            // RE: vendor: the size goes into m_name, m_sizeText still holds an older one
            if (info.size() > 1024 * 1024) {
                double size = info.size() / 1024;
                size = size / 1024;
                m_name = QString("%1M").arg(size, 0, 'f', 1);
            } else {
                double size = info.size() / 1024;
                m_name = QString("%1K").arg(size, 0, 'f', 0);
            }
#ifdef NOAH_HOST_PORT
            m_sizes[n] = m_name;
#else
            m_sizes[n] = m_sizeText;
#endif
            QPixmap pix(m_path + info.extension(FALSE) + QString(".png"));
            m_item->setPixmap(0, pix);
            m_item->setText(1, info.baseName());
            m_item->setText(2, m_name);
            m_item->setText(3, QString::number(n));
            m_start = 0;
            saveConfig(m_dir);
#ifdef NOAH_HOST_PORT           // it can be deleted again
            m_count = n + 1;
#endif
            readAddConfig(m_dir);
            m_addList.append(info.filePath());
            m_addList.append(m_name);
            saveAddConfig(m_dir);
        }
    }
    repaintTitle();
}

QImage MLearn::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    QString path = QString::fromLocal8Bit(ML_PIC_PATH);
    bool empty = isEmptyList();
    bool all = isAll();
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        if (!empty)
            path += QString((state & 1) && (state & 2) ? "clear_clk.png" : "clear.png");
        else
            path += QString("clear_gry.png");
        break;
    case WindowDecorationInterface::ExtraB:
        if (!empty)
            path += QString((state & 1) && (state & 2) ? "delete_clk.png" : "delete.png");
        else
            path += QString("delete_gry.png");
        break;
    case WindowDecorationInterface::ExtraC:
        path += QString((state & 1) && (state & 2) ? "autoadd_clk.png" : "autoadd.png");
        break;
    case WindowDecorationInterface::ExtraD:
        if (!all)
            path += QString((state & 1) && (state & 2) ? "add_clk.png" : "add.png");
        else
            path += QString("add_gry.png");
        break;
    default:
        break;
    }
    return QImage(path);
}

void MLearn::clearFile()
{
    if (m_view->firstChild()) {
        QString text = tr("是否要清空该列表");
        QMessageBox box(tr("清空"), text, QMessageBox::Information, QMessageBox::Yes, QMessageBox::No, 0,
                        this);
        box.setButtonText(QMessageBox::Yes, tr("是"));
        box.setButtonText(QMessageBox::No, tr("否"));
        if (box.exec() == QMessageBox::Yes) {
            m_view->clear();
            m_files.clear();
            m_sizes.clear();
            if (tr(QString("全部")).compare(m_dir) != 0) {
                clearDirConfig(m_dir);
                clearDirConfig(m_dir + "add");
            }
            m_view->setSelected(m_view->firstChild(), TRUE);
            repaintTitle();
        }
    }
}

void MLearn::browseFile(QListViewItem *item)
{
    if (item) {
        int index = item->text(3).toInt();
        m_file = m_files[index];
        QFileInfo info(m_file);
        if (!info.exists()) {
#ifdef NOAH_HOST_PORT
            m_view->setCurrentItem(item);
            deleteItem(index);
#else
            deleteItem(m_view->itemPos(item));  // RE: vendor: see deleteFile()
#endif
            return;
        }
        if (m_file.isEmpty())
            return;
        AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
        if (lnk.isValid()) {
            Global::terminate(&lnk);
#ifdef NOAH_HOST_PORT           // also without the desktop
            if (noahCanExecute(lnk.exec()))
                noahLaunch(lnk.exec(), m_file);
            return;
#endif
            QString cmd = QString("%1######%2######%3######%4######%5").arg(lnk.exec()).arg(m_file)
                          .arg(0).arg(0).arg(2);
            Global::xxExecute(cmd);
        }
    }
}

void MLearn::initUI()
{
#ifdef NOAH_HOST_RESIZE
    resize(320, 214);
#else
    setFixedSize(320, 240);
#endif
    m_path = QString::fromLocal8Bit(ML_PIC_PATH);
    m_bar = new EZListItem(TRUE, TRUE, this);
    connect(m_bar, SIGNAL(isSelected(EZItembtn *)), this, SLOT(GetFilelist(EZItembtn *)));
    m_bar->setGeometry(0, 0, 320, 30);
    m_view = new MyListView(this);
    m_view->setGeometry(6, 32, 308, 180);
    m_view->setAllColumnsShowFocus(TRUE);
    m_view->addColumn(tr("图标"));
    m_view->addColumn(tr("文件名称"));
    m_view->addColumn(tr("大小"));
    m_view->setSorting(1, TRUE);
    m_view->setColumnWidthMode(0, QListView::Manual);
    m_view->setColumnWidthMode(1, QListView::Manual);
    m_view->setColumnWidthMode(2, QListView::Manual);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setVScrollBarMode(QScrollView::AlwaysOn);
    m_view->setColumnWidth(0, 38);
    m_view->setColumnWidth(1, 202);
    m_view->setColumnWidth(2, 48);
#ifdef NOAH_HOST_RESIZE
    NoahPage *page = new NoahPage(this);
    page->add(m_bar, 0, 0, NoahPage::End, 30);
    page->add(m_view, 6, 32, NoahPage::End - 6, NoahPage::End - 2);
#endif
    initDirList();
    connect(m_view, SIGNAL(clicked(QListViewItem *)), this, SLOT(browseFile(QListViewItem *)));
    connect(m_view, SIGNAL(returnPressed(QListViewItem *)), this, SLOT(browseFile(QListViewItem *)));
}

#ifdef NOAH_HOST_RESIZE
void MLearn::resizeEvent(QResizeEvent *e)
{
    NMQDialog::resizeEvent(e);
    if (m_view)                         // the names get the room
        m_view->setColumnWidth(1, QMAX(width() - 118, 100));
}
#endif

QString MLearn::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString tip("");
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("清空");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("删除");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("刷新");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = tr("添加");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return tip;
}

void MLearn::clearDirConfig(QString dir)
{
    m_config->setGroup(m_subject);
    m_config->writeEntry(dir, QString::null);
    m_config->writeEntry(dir + "add", QString::null);
    m_config->write();
}

void MLearn::GetAllFilelist()
{
    m_view->clear();
    m_files.clear();
    m_sizes.clear();
    m_count = 0;
    m_start = 0;
    getAllFiles();
    m_view->setSelected(m_view->firstChild(), TRUE);
    repaintTitle();
}

void MLearn::deleteFile()
{
    QListViewItem *item = m_view->currentItem();
    if (item) {
#ifdef NOAH_HOST_PORT
        int index = item->text(3).toInt();
#else
        int index = m_view->itemPos(item);  // RE: vendor: a position in pixels, not an index
#endif
        QString text = tr("是否要删除该文件?");
        QMessageBox box(tr("删除"), text, QMessageBox::Information, QMessageBox::Yes, QMessageBox::No, 0,
                        this);
        box.setButtonText(QMessageBox::Yes, tr("是"));
        box.setButtonText(QMessageBox::No, tr("否"));
        if (box.exec() == QMessageBox::Yes)
            deleteItem(index);
    }
}

void MLearn::GetFilelist(EZItembtn *button)
{
    if (!button)
        return;
    m_view->clear();
    m_files.clear();
    m_sizes.clear();
    m_count = 0;
    m_start = 0;
    m_dir = button->text();
    if (tr(QString("全部")).compare(m_dir) == 0)
        getAllFiles();
    else
        readAll(m_dir);
#ifdef NOAH_HOST_PORT           // vendor: the files added by hand only after 刷新
    if (!isAll())
        readConfig(m_dir + "add");
#endif
    m_view->setSelected(m_view->firstChild(), TRUE);
    repaintTitle();
}

void MLearn::readConfig(QString dir)
{
    if (m_config) {
        m_config->setGroup(m_subject);
        if (m_config->hasKey(dir)) {
            QString value = m_config->readEntry(dir, QString::null);
            if (value.isNull())
                return;
            int n = section(value);
            for (int i = 0; i < n; i += 2) {
#ifdef NOAH_HOST_PORT
                bool shown = s_sections[i].isEmpty();
                for (int k = 0; k < m_count && !shown; k++)
                    shown = m_files[k] == s_sections[i];
                if (shown)
                    continue;
#endif
                m_item = new QListViewItem(m_view);
                m_name = s_sections[i];
                m_sizeText = s_sections[i + 1];
                QFileInfo info(m_name);
                m_files[m_count] = m_name;
                m_sizes[m_count] = m_sizeText;
                QPixmap pix(m_path + info.extension(FALSE) + QString(".png"));
                m_item->setPixmap(0, pix);
                m_item->setText(1, info.baseName());
                m_item->setText(2, m_sizeText);
                m_item->setText(3, QString::number(m_count));
                m_count++;
                m_view->insertItem(m_item);
            }
        } else {
            m_config->writeEntry(dir, QString::null);
            m_config->write();
        }
    }
}

void MLearn::closeConfig()
{
    if (m_config) {
        delete m_config;
        m_config = 0;
    }
}

// Splits "path,,size,,path,,size,," into s_sections; returns the number of parts.
int MLearn::section(QString text)
{
    s_sections.clear();
    QString rest = text;
    int n = 0;
    while (!rest.isNull()) {
        int pos = rest.find(",,");
        s_sections[n] = rest.left(pos);
        rest = rest.mid(pos + 2);
        n++;
    }
    return n;
}

void MLearn::keyPressEvent(QKeyEvent *e)
{
    int key = e->key();
    if (key == Key_Left)
        m_bar->leftKeyPress();
    else if (key == Key_Right)
        m_bar->rightKeyPress();
    else if (key == Key_Escape)
        close();
    else
        QDialog::keyPressEvent(e);
}
