// libdesktopsearch.so (np1501): the list of the file types. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <qlayout.h>
#include <qheader.h>
#include <qfile.h>
#include <qtextstream.h>
#include <qtextcodec.h>
#include <qmessagebox.h>
#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <SearchEngine.h>
#include "dstypemanager.h"
#include "dsfilemanager.h"
#include "dsnewtype.h"
#include "dsdisplayprogress.h"
#include "nsldsearch.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

QString DATAPATH = QPEApplication::qpeDir();

#ifdef NOAH_HOST_RESIZE
void DSTypeManager::resizeEvent(QResizeEvent *e)
{
    NMQDialog::resizeEvent(e);
    if (m_list) {
        const int more = width() - 320;
        m_list->setColumnWidth(0, 130 + more / 2);
        m_list->setColumnWidth(1, 90 + more / 4);
        m_list->setColumnWidth(2, 80 + more / 4);
    }
}
#endif

DSTypeManager::DSTypeManager(QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel, TRUE)
{
    Global::hideInputMethod();
    setCaption(tr("类别管理"));
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#else
    setFixedSize(320, 214);
#endif
    SetCustomButtons(4);
    init();
    createWidget();
    readFileType();
}

void DSTypeManager::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_list->childCount())
            renameType();
        break;
    case WindowDecorationInterface::ExtraB:
        if (m_list->childCount())
            deleteType();
        break;
    case WindowDecorationInterface::ExtraC:
        newType();
        break;
    case WindowDecorationInterface::ExtraD:
        if (m_list->childCount())
            open();
        break;
    default:
        break;
    }
}

void DSTypeManager::OpenSomeType()
{
    if (m_list->currentItem())
        open();
}

void DSTypeManager::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Return:
        open();
        break;
    case Key_Enter:
        open();
        break;
    default:
        QDialog::keyPressEvent(e);
        break;
    }
}

void DSTypeManager::open()
{
    if (getIndexThreadState() == NSLD_THREAD_RUN) {
        if (!QMessageBox::warning(this, QObject::tr("提示"), QObject::tr("系统正在更新文件库,\n建议完成更新后再打开?"),
                                  QObject::tr("仍要打开"), QObject::tr("停止打开"))) {
            if (NSLD_Search_PauseIndex() == 0) {
                if (m_list->childCount() == 0) {
                    QMessageBox::warning(this, tr("提示"), tr("请添加新的类别"), tr("确定"));
                    return;
                }
                m_fileManager = new DSFileManager(m_list->currentItem()->text(0).stripWhiteSpace(), this, "filemanager");
                if (!m_fileManager) {
                    QMessageBox::warning(this, QTextCodec::codecForName("GBK")->toUnicode(QObject::tr("提示")),
                                         QTextCodec::codecForName("GBK")->toUnicode(QObject::tr("分配内存有误")),
                                         QTextCodec::codecForName("GBK")->toUnicode(QObject::tr("确定")));
                    return;
                }
                m_fileManager->showMaximized();
                m_fileManager->exec(FALSE);
                readFileType();
            } else
                puts("pause index failed~");
        } else {
            DSDisplayProgress progress(this);
            progress.show();
            progress.exec(FALSE);
        }
    } else {
        if (m_list->childCount() == 0) {
            QMessageBox::warning(this, tr("提示"), tr("请添加新的类别"), tr("确定"));
            return;
        }
        m_fileManager = new DSFileManager(m_list->currentItem()->text(0).stripWhiteSpace(), this, "filemanager");
        if (!m_fileManager) {
            QMessageBox::warning(this, QTextCodec::codecForName("GBK")->toUnicode(QObject::tr("提示")),
                                 QTextCodec::codecForName("GBK")->toUnicode(QObject::tr("分配内存有误")),
                                 QTextCodec::codecForName("GBK")->toUnicode(QObject::tr("确定")));
            return;
        }
        m_fileManager->showMaximized();
        m_fileManager->exec(FALSE);
        readFileType();
    }
}

void DSTypeManager::newType()
{
    m_newType = new DSNewType(0, this);
    if (m_newType) {
        m_newType->exec(FALSE);
        readFileType();
    } else
        puts("m_pNewType malloc memory errors!");
}

void DSTypeManager::deleteType()
{
    QStringList dirs;
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        dirs.append(tr(DS_DIR_USRDISK));
        dirs.append(tr(DS_DIR_SD));
    } else
        dirs.append(tr(DS_DIR_USRDISK));
    if (m_list->childCount()) {
        QListViewItem *item = m_list->currentItem();
        if (item) {
            if (!QMessageBox::warning(this, tr("提示"), tr("确认删除当前\n选择类别?"), tr("是"), tr("否"))) {
                for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); it++) {
                    QFile file(*it + "type.dat");
                    if (!file.exists())
                        puts("delete type not exists~");
                    else {
                        if (!file.open(IO_ReadOnly)) {
                            puts("read file failed~");
                            return;
                        }
                        QString text = "";
                        QTextStream in(&file);
                        text = in.read();
                        file.close();
                        QString out = "";
                        int n = text.contains("\n");
                        for (int i = 0; i < n; i++) {
                            int pos = text.find("\n");
                            QString line = text.left(pos).stripWhiteSpace();
                            int br = line.find("<br>");
                            QString name = line.left(br);
                            QString date = line.right(line.length() - br - 4);
                            text = text.right(text.length() - pos - 1).stripWhiteSpace();
                            if (name != item->text(0).stripWhiteSpace()) {
                                out += name + "<br>" + date;
                                out += "\n";
                            }
                        }
                        if (!file.open(IO_WriteOnly))
                            puts("write file failed~");
                        QTextStream os(&file);
                        os << out;
                        file.close();
                        QFile f(*it + item->text(0).stripWhiteSpace() + ".dat");
                        if (f.exists()) {
                            if (!QFile::remove(*it + item->text(0).stripWhiteSpace() + ".dat"))
                                puts("delete file failed~");
                        }
                    }
                }
            }
        }
    } else {
        QMessageBox::warning(this, tr("提示"), tr("请添加新的类别"), tr("确定"));
        return;
    }
    readFileType();
}

void DSTypeManager::renameType()
{
    if (m_list->childCount() == 0) {
        QMessageBox::warning(this, tr("提示"), tr("请添加新的类别"), tr("确定"));
        return;
    }
    QString name = m_list->currentItem()->text(0).stripWhiteSpace();
    m_renameType = new DSNewType(1, this);
    m_renameType->setLineEditText(name);
    m_renameType->exec(FALSE);
    readFileType();
}

void DSTypeManager::readFileType()
{
    QStringList dirs;
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        dirs.append(tr(DS_DIR_USRDISK));
        dirs.append(tr(DS_DIR_SD));
    } else
        dirs.append(tr(DS_DIR_USRDISK));
    QStringList types;
    types.clear();
    for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); it++) {
        QFile file(*it + "type.dat");
        if (!file.exists())
            puts("typemanager not exists~");
        else {
            if (!file.open(IO_ReadOnly)) {
                puts("read file first failed~");
                return;
            }
            QTextStream ts(&file);
            while (!ts.atEnd()) {
                QString line = ts.readLine().stripWhiteSpace();
                if (NSLD_Search_compare(types, line) == -1)
                    types.append(line);
            }
            file.close();
        }
    }
    m_list->clear();
    showTypeList(types);
}

void DSTypeManager::showTypeList(const QStringList &list)
{
    QStringList l = list;
    for (QStringList::Iterator it = l.begin(); it != l.end(); it++) {
        QString line = (*it).stripWhiteSpace();
        int pos = line.find("<br>");
        QString name = line.left(pos);
        QString date = line.right(line.length() - pos - 4);
        QString num = QString::number(fileNum(name));
        int n = m_list->childCount();
        if (n) {
            QListViewItemIterator last(m_list);
            last += n - 1;
            new QListViewItem(m_list, last.current(), name, num, date);
        } else
            new QListViewItem(m_list, name, num, date);
    }
    m_list->setCurrentItem(m_list->firstChild());
    m_list->setSelected(m_list->firstChild(), TRUE);
}

// How many files of a type exist
int DSTypeManager::fileNum(QString &type)
{
    QString name = type;
    QStringList dirs;
    int n = 0;
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        dirs.append(tr(DS_DIR_USRDISK));
        dirs.append(tr(DS_DIR_SD));
    } else
        dirs.append(tr(DS_DIR_USRDISK));
    for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); it++) {
        QFile file(*it + name + ".dat");
        if (!file.exists())
            puts("fileType not exists");
        else {
            if (!file.open(IO_ReadOnly)) {
                puts("read file type11111 failed~");
                return n;
            }
            QTextStream ts(&file);
            while (!ts.atEnd()) {
                QString line = ts.readLine().stripWhiteSpace();
                QFile f(line);
                if (f.exists())
                    n++;
            }
        }
    }
    return n;
}

void DSTypeManager::closeEvent(QCloseEvent *e)
{
    QStringList dirs;       // vendor: not used
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        dirs.append(tr(DS_DIR_USRDISK));
        dirs.append(tr(DS_DIR_SD));
    } else
        dirs.append(tr(DS_DIR_USRDISK));
    if (getIndexThreadState() == NSLD_THREAD_PAUSE) {
        if (NSLD_Search_ContinueIndex()) {
            puts("continueIndex failed~");
            return;
        }
    }
    QDialog::closeEvent(e);
}

void DSTypeManager::createWidget()
{
    QVBoxLayout *lay = new QVBoxLayout(this, 0);
    m_list = new DSListView(this, "typelistview");
    if (!m_list) {
        QMessageBox::warning(this, QTextCodec::codecForName("GBK")->toUnicode(tr("提示")),
                             QTextCodec::codecForName("GBK")->toUnicode(tr("分配内存有误")),
                             QTextCodec::codecForName("GBK")->toUnicode(tr("确定")));
        return;
    }
    m_list->addColumn(QString("   ") + tr("类别名称"), 130);
    m_list->addColumn(tr("包含文件数"), 90);
    m_list->addColumn(tr("修建日期"), 80);
    m_list->setAllColumnsShowFocus(TRUE);
    m_list->header()->setMovingEnabled(FALSE);
    m_list->header()->setResizeEnabled(FALSE);
    m_list->setColumnWidthMode(0, QListView::Manual);
    m_list->setColumnWidthMode(1, QListView::Manual);
    m_list->setColumnWidthMode(2, QListView::Manual);
    m_list->setSorting(0);
    m_list->setSorting(1);
    m_list->setSorting(2);
    connect(m_list, SIGNAL(clickTwo()), this, SLOT(OpenSomeType()));
    lay->addWidget(m_list);
}

DSTypeManager::~DSTypeManager()
{
}

QImage DSTypeManager::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    bool pressed = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_list->childCount()) {
            if (pressed)
                return QImage(DS_PICS + "rename_clk.png");
            else
                return QImage(DS_PICS + "rename.png");
        }
        return QImage(DS_PICS + "rename_gry.png");
    case WindowDecorationInterface::ExtraB:
        if (m_list->childCount()) {
            if (pressed)
                return QImage(DS_PICS + "delete_clk.png");
            else
                return QImage(DS_PICS + "delete.png");
        }
        return QImage(DS_PICS + "delete_gry.png");
    case WindowDecorationInterface::ExtraC:
        if (pressed)
            return QImage(DS_PICS + "new_clk.png");
        else
            return QImage(DS_PICS + "new.png");
    case WindowDecorationInterface::ExtraD:
        if (m_list->childCount()) {
            if (pressed)
                return QImage(DS_PICS + "open_clk.png");
            else
                return QImage(DS_PICS + "open.png");
        }
        return QImage(DS_PICS + "open_gry.png");
    default:
        return QImage();
    }
}

QString DSTypeManager::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip = "";
    switch (b) {
    case WindowDecorationInterface::ExtraA: tip = tr("重命名类别"); break;
    case WindowDecorationInterface::ExtraB: tip = tr("删除类别"); break;
    case WindowDecorationInterface::ExtraC: tip = tr("新建类别"); break;
    case WindowDecorationInterface::ExtraD: tip = tr("打开类别"); break;
    default: tip = NMTitleButtonsInterface::GetButtonTip(b); break;
    }
    return tip;
}

void DSTypeManager::init()
{
    m_list = 0;
    m_fileManager = 0;
    m_newType = 0;
    m_renameType = 0;
}
