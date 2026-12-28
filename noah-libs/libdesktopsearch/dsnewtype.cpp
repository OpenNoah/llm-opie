// libdesktopsearch.so (np1501): asks for the name of a new type or a new name of a type. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <stdlib.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qdir.h>
#include <qfile.h>
#include <qdatetime.h>
#include <qtextstream.h>
#include <qmessagebox.h>
#include <qstringlist.h>
#include <qpe/qpeapplication.h>
#include "dsnewtype.h"
#include "nsldsearch.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
#endif
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
#endif

void DSNewType::init()
{
    m_label = 0;
    m_edit = 0;
    m_ok = 0;
    m_cancel = 0;
    m_name = "";
}

void DSNewType::creatWidget()
{
    QHBoxLayout *lay = new QHBoxLayout(this, 0);
    m_label = new QLabel(tr("请输入类别名称"), this);
    if (m_rename == 1)
        m_label->setText(tr("请输入新类别名"));
    m_label->setFixedHeight(30);
    m_edit = new QLineEdit(this);
    m_edit->setMaxLength(8);
    m_edit->setFixedWidth(120);
    m_edit->setDefInputMethods(0x1f, 0x10);
    m_ok = new QPushButton(tr("确定"), this);
    m_cancel = new QPushButton(tr("取消"), this);
    connect(m_ok, SIGNAL(clicked()), this, SLOT(NewORRenameType()));
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(closeNewType()));
    m_ok->setDefault(TRUE);
    m_ok->setFixedSize(40, m_edit->height() - 5);
    m_cancel->setFixedSize(40, m_edit->height() - 5);
    lay->addSpacing(1);
    lay->addWidget(m_label);
    lay->addSpacing(1);
    lay->addWidget(m_edit);
    lay->addSpacing(2);
    lay->addWidget(m_ok);
    lay->addSpacing(2);
    lay->addWidget(m_cancel);
    lay->addSpacing(1);
}

void DSNewType::NewORRenameType()
{
    QString name = m_edit->text().stripWhiteSpace();
    if (name.isEmpty()) {
        QMessageBox::warning(this, tr("提示"), tr("类别名称不能为空!"), tr("确定"));
        return;
    }
    QStringList dirs;
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        dirs.append(tr(DS_DIR_USRDISK));
        dirs.append(tr(DS_DIR_SD));
        unsigned int disk = GetDiskFreeSize("/mnt/UsrDisk");
        unsigned int sd = GetDiskFreeSize("/mnt/mmc");
        if (disk < 5 * 1024 * 1024 && sd < 5 * 1024 * 1024) {
            QMessageBox::warning(this, tr("提示"), tr("磁盘空间不足!"), tr("确定"));
            return;
        }
    } else {
        dirs.append(tr(DS_DIR_USRDISK));
        unsigned int disk = GetDiskFreeSize("/mnt/UsrDisk");
        if (disk < 5 * 1024 * 1024) {
            QMessageBox::warning(this, tr("提示"), tr("磁盘空间不足!"), tr("确定"));
            return;
        }
    }

    if (m_rename == 0) {
        for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
            QDir dir(*it);
            if (!dir.exists()) {
#ifdef NOAH_HOST_PORT
                noahMakeDirs(*it);
#else
                char cmd[128];
                sprintf(cmd, "mkdir -p %s", (const char *)(*it).local8Bit());
                system(cmd);
#endif
            }
            QFile file(*it + "type.dat");
            if (!file.open(IO_WriteOnly | IO_Append)) {
                puts("write file failed~");
                return;
            }
            file.close();
            QFile in(*it + "type.dat");
            if (!in.open(IO_ReadOnly)) {
                puts("write create file failed~");
                return;
            }
            QTextStream ts(&in);
            QStringList types;
            types.clear();
            while (!ts.atEnd()) {
                QString line = ts.readLine();
                int pos = line.find("<br>");
                QString type = line.left(pos);
                QString date = line.right(line.length() - pos - 4);
                types.append(type);
            }
            in.close();
            if (NSLD_Search_compare(types, name) != -1) {
                QMessageBox::warning(this, tr("提示"), tr("类别名称重复!"), tr("确定"));
                return;
            }
            QString disk = "";
            if ((*it).stripWhiteSpace().find("/mnt/UsrDisk") != -1)
                disk = "/mnt/UsrDisk";
            else if ((*it).stripWhiteSpace().find("/mnt/mmc") != -1)
                disk = "/mnt/mmc";
            if (GetDiskFreeSize(disk) >= 5 * 1024 * 1024) {
                QDate today = QDate::currentDate();
                QString date = "";
                date = QString::number(today.year()) + "-" + QString::number(today.month()) + "-"
                       + QString::number(today.day());
                QFile list(*it + "type.dat");
                if (!list.open(IO_WriteOnly | IO_Append)) {
                    puts("write file failed~");
                    return;
                }
                QTextStream os(&list);
                os << name + "<br>" + date << "\n";
                list.close();
                QFile files(*it + name + ".dat");
                if (!files.open(IO_WriteOnly)) {
                    puts("write filetype failed~");
                    return;
                }
                files.close();
            }
        }
    } else {
        if (m_name == name) {
            QMessageBox::warning(this, tr("提示"), tr("类别名称重复!"), tr("确定"));
            return;
        }
        QStringList lines;
        lines.clear();
        QStringList types;
        types.clear();
        for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
            QFile file(*it + "type.dat");
            if (!file.exists())
                puts("filetype rename not exists~");
            else {
                if (!file.open(IO_ReadOnly)) {
                    puts("read file failed~");
                    return;
                }
                QTextStream ts(&file);
                while (!ts.atEnd()) {
                    QString line = ts.readLine();
                    int pos = line.find("<br>");
                    QString type = line.left(pos);
                    QString date = line.right(line.length() - pos - 4);
                    if (NSLD_Search_compare(types, type) == -1) {
                        types.append(type);
                        lines.append(line);
                    }
                }
                file.close();
            }
        }
        QStringList out;
        out.clear();
        if (NSLD_Search_compare(types, name) != -1) {
            QMessageBox::warning(this, tr("提示"), tr("类别名称重复!"), tr("确定"));
            return;
        }
        for (QStringList::Iterator it = lines.begin(); it != lines.end(); ++it) {
            QString line = (*it).stripWhiteSpace();
            int pos = line.find("<br>");
            QString type = line.left(pos);
            QString date = line.right(line.length() - pos - 4);
            if (type != m_name)
                out.append(*it);
            else {
                QString s = name + "<br>" + date;
                out.append(s);
            }
        }
        for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
            QFile file(*it + "type.dat");
            if (!file.exists()) {
                puts("filetype rename not exists~");
                continue;
            }
            if (!file.open(IO_WriteOnly))
#ifdef __mips__                 // vendor: goes on writing
                puts("write file failed~");
#else
                continue;
#endif
            QTextStream os(&file);
            for (QStringList::Iterator i = out.begin(); i != out.end(); ++i)
                os << *i << "\n";
            file.close();
            QDir dir(*it + m_name + ".dat");
            if (dir.exists(*it + m_name + ".dat")) {
                if (!dir.rename(*it + m_name + ".dat", *it + name + ".dat"))
                    puts("rename failed~");
            } else
                puts("this file name is not exists~");
        }
    }
    close();
}

void DSNewType::paintEvent(QPaintEvent *)
{
#ifdef NOAH_HOST_PORT
    QPainter p(this);
    p.drawRect(0, 0, width(), height());
#else
    QPainter *p = new QPainter(this);       // vendor: never deleted
    p->begin(this);
    p->drawRect(0, 0, width(), height());
    p->end();
#endif
}

DSNewType::~DSNewType()
{
}

void DSNewType::closeNewType()
{
    close();
}

DSNewType::DSNewType(int rename, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WStyle_Customize, TRUE)
{
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parent, QRect(0, 85, 320, 35)));
#else
    setGeometry(0, 85, 320, 35);
#endif
    if (rename == 0)
        setName("newtype");
    else
        setName("renametype");
    m_rename = rename;
    init();
    creatWidget();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
}

void DSNewType::setLineEditText(const QString &text)
{
    m_name = text;
    m_name = m_name.stripWhiteSpace();
    m_edit->setText(m_name);
}

void DSNewType::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Return:
        NewORRenameType();
        close();
        break;
    case Key_Enter:
        NewORRenameType();
        close();
        break;
    default:
        QWidget::keyReleaseEvent(e);
        break;
    }
}
