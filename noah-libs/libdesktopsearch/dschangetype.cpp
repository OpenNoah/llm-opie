// libdesktopsearch.so (np1501): puts the marked files into another type. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <unistd.h>
#include <qlayout.h>
#include <qheader.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qtextstream.h>
#include <qmessagebox.h>
#include "dschangetype.h"
#include "nsldsearch.h"

void DSChangeType::init()
{
    m_list = 0;
    m_ok = 0;
    m_cancel = 0;
    m_files.clear();
    m_type = "";
}

DSChangeType::DSChangeType(QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel, TRUE)
{
    setName("changetype");
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("请选择类别"));
    setFixedSize(160, 120);
    init();
    createWidget();
    readFileType();
}

DSChangeType::~DSChangeType()
{
}

void DSChangeType::setFileChange(const QStringList &files, const QString &type)
{
    m_files = files;
    m_type = type;
}

void DSChangeType::showTypeList(const QStringList &list)
{
    QStringList l = list;
    for (QStringList::Iterator it = l.begin(); it != l.end(); ++it) {
        QString line = (*it).stripWhiteSpace();
        int pos = line.find("<br>");
        QString name = line.left(pos);
        QString date = line.right(line.length() - pos - 4);
        int n = m_list->childCount();
        if (n) {
            QListViewItemIterator last(m_list);
            last += n - 1;
            new QListViewItem(m_list, last.current(), name, date);
        } else
            new QListViewItem(m_list, name, date);
    }
    m_list->setCurrentItem(m_list->firstChild());
    m_list->setSelected(m_list->firstChild(), TRUE);
}

void DSChangeType::closeWidget()
{
    emit exitWindow();
    close();
}

void DSChangeType::readFileType()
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
    for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
        QFile file(*it + "type.dat");
        if (!file.exists()) {
            puts("typemanager not exists~");
        } else {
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

void DSChangeType::changeType()
{
    if (NSLD_Search_judgeSD()) {
        unsigned int disk = GetDiskFreeSize("/mnt/UsrDisk");
        unsigned int sd = GetDiskFreeSize("/mnt/mmc");
        if (disk < 5 * 1024 * 1024 && sd >= 5 * 1024 * 1024) {
            QStringList::Iterator first = m_files.begin();
            QStringList::Iterator last = m_files.fromLast();
            if ((*first).left(4) == tr("本地磁盘") || (*last).left(4) == tr("本地磁盘")) {
                if ((*first).left(3) == tr("存储卡") || (*last).left(3) == tr("存储卡")) {
                    QMessageBox::warning(this, tr("提示"), tr("本地磁盘空间不足!\n仅能操作存储卡文件!"), tr("确定"));
                    m_files = m_files.grep(tr("存储卡"));
                } else {
                    QMessageBox::warning(this, tr("提示"), tr("本地磁盘空间不足!"), tr("确定"));
                    return;
                }
            }
        } else if (sd < 5 * 1024 * 1024 && disk >= 5 * 1024 * 1024) {
            QStringList::Iterator first = m_files.begin();
            QStringList::Iterator last = m_files.fromLast();
            if ((*first).left(3) == tr("存储卡") || (*last).left(3) == tr("存储卡")) {
                if ((*first).left(4) == tr("本地磁盘") || (*last).left(4) == tr("本地磁盘")) {
                    QMessageBox::warning(this, tr("提示"), tr("存储卡空间不足! \n仅能操作本地磁盘文件!"), tr("确定"));
                    m_files = m_files.grep(tr("本地磁盘"));
                } else {
                    QMessageBox::warning(this, tr("提示"), tr("存储卡空间不足!"), tr("确定"));
                    return;
                }
            }
        } else if (disk < 5 * 1024 * 1024 && sd < 5 * 1024 * 1024) {
            QMessageBox::warning(this, tr("提示"), tr("磁盘空间不足!"), tr("确定"));
            return;
        }
    } else {
        unsigned int disk = GetDiskFreeSize("/mnt/UsrDisk");
        if (disk < 5 * 1024 * 1024) {
            QMessageBox::warning(this, tr("提示"), tr("磁盘空间不足!"), tr("确定"));
            return;
        }
    }

    QString type = m_list->currentItem()->text(0).stripWhiteSpace();
    QString date = m_list->currentItem()->text(1).stripWhiteSpace();
    if (type == m_type) {
        QMessageBox::warning(this, tr("提示"), tr("不能重复保存"), tr("确定"));
        return;
    }
    // Into the new type
    for (QStringList::Iterator it = m_files.begin(); it != m_files.end(); ++it) {
        QString file = (*it).stripWhiteSpace();
        if (file.left(4) == tr("本地磁盘"))
            file = file.replace(0, 4, tr("/mnt/UsrDisk"));
        else if (file.left(3) == tr("存储卡"))
            file = file.replace(0, 3, tr("/mnt/mmc"));
        QFileInfo fi(file);
        QString name = fi.fileName();
        QString path = file.left(file.length() - name.length());
        if (path.find("/mnt/UsrDisk/") != -1) {
            QFile files(tr(DS_DIR_USRDISK) + type + ".dat");
            if (!files.exists()) {
                QFile create(tr(DS_DIR_USRDISK) + type + ".dat");
                if (!create.open(IO_WriteOnly | IO_Append)) {
                    puts("write file failed~");
                    return;
                }
                create.close();
                QFile types(tr(DS_DIR_USRDISK) + "type.dat");
                if (!types.open(IO_WriteOnly | IO_Append)) {
                    puts("write file failed~");
                    return;
                }
                QString line = type + "<br>" + date;
                QTextStream ts(&types);
                ts << line << "\n";
                types.close();
            }
            if (!files.open(IO_WriteOnly | IO_Append)) {
                puts("write type failed~");
                return;
            }
            QTextStream ts(&files);
            ts << file;
            ts << "\n";
            files.close();
        } else if (path.find("/mnt/mmc/") != -1) {
            if (NSLD_Search_judgeSD()) {
                QFile files(tr(DS_DIR_SD) + type + ".dat");
                if (!files.exists()) {
                    QFile create(tr(DS_DIR_SD) + type + ".dat");
                    if (!create.open(IO_WriteOnly | IO_Append)) {
                        puts("write file failed~");
                        return;
                    }
                    create.close();
                    QFile types(tr(DS_DIR_SD) + "type.dat");
                    if (!types.open(IO_WriteOnly | IO_Append)) {
                        puts("write file failed~");
                        return;
                    }
                    QString line = type + "<br>" + date;
                    QTextStream ts(&types);
                    ts << line << "\n";
                    types.close();
                }
                if (!files.open(IO_WriteOnly | IO_Append)) {
                    puts("write sdtype failed~");
                    return;
                }
                QTextStream ts(&files);
                ts << file;
                ts << "\n";
                files.close();
#ifndef NOAH_NO_SYNC     // host builds: no flush
                sync();
#endif
            } else
                puts("SD card not exists~");
        }
    }
    // Out of the old one
    if (!m_type.isEmpty()) {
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
                puts("change filetypeiter is not exists~");
                continue;
            }
            if (!file.open(IO_ReadOnly)) {
                puts("read file failed~");
                return;
            }
            QStringList lines;
            lines.clear();
            QTextStream ts(&file);
            while (!ts.atEnd())
                lines.append(ts.readLine());
            file.close();
            for (QStringList::Iterator i = m_files.begin(); i != m_files.end(); ++i) {
                QString name = (*i).stripWhiteSpace();
                if (name.left(4) == tr("本地磁盘"))
                    name = name.replace(0, 4, tr("/mnt/UsrDisk"));
                else if (name.left(3) == tr("存储卡"))
                    name = name.replace(0, 3, tr("/mnt/mmc"));
                if (NSLD_Search_compare(lines, name) != -1)
                    lines.remove(name);
                else
                    puts("not find the change sentence(is not possable~)");
            }
            QFile out(*it + m_type + ".dat");
            if (!out.exists()) {
                puts("change oldtype is not exists~");
                continue;
            }
            if (!out.open(IO_WriteOnly)) {
                puts("write oldType failed~");
                return;
            }
            QTextStream os(&out);
            for (QStringList::Iterator i = lines.begin(); i != lines.end(); ++i) {
                os << (*i).stripWhiteSpace();
                os << "\n";
            }
            out.close();
        }
    }
    emit changeTypeOK();
    close();
}

void DSChangeType::createWidget()
{
    QVBoxLayout *lay = new QVBoxLayout(this, 0);
    QHBoxLayout *row = new QHBoxLayout(this, 0);
    m_list = new QListView(this);
    m_list->addColumn("fileName", 140);
    m_list->addColumn("filetime", 0);
    m_list->header()->hide();
    m_list->setSorting(-1);
    m_ok = new QPushButton(tr("确认"), this);
    m_cancel = new QPushButton(tr("取消"), this);
    connect(m_ok, SIGNAL(clicked()), this, SLOT(changeType()));
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(closeWidget()));
    row->addWidget(m_ok);
    row->addWidget(m_cancel);
    lay->addWidget(m_list);
    lay->addLayout(row);
}

void DSChangeType::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Return || e->key() == Key_Enter)
        changeType();
    else if (e->key() == Key_Escape)
        closeWidget();
    else
        QDialog::keyPressEvent(e);
}
