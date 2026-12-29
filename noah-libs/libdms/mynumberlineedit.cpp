// Input line for numbers.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <qapplication.h>
#include <qdir.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <stdio.h>
#include <vector>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "mynumberlineedit.h"
#include <qtextstream.h>  // not needed; with it the compiler makes the same code as the vendor's

int gScreenFlag;
QString DMSPATH("");
QString STATPATH("");

MyNumberLineEdit::MyNumberLineEdit(QString str, QWidget *parent, const char *name)
    : QLineEdit(str, parent, name)
{
}

void MyNumberLineEdit::keyPressEvent(QKeyEvent *e)
{
    QString str = text();
    if (e->key() == Qt::Key_0 || e->key() == Qt::Key_1 || e->key() == Qt::Key_2
        || e->key() == Qt::Key_3 || e->key() == Qt::Key_4 || e->key() == Qt::Key_5
        || e->key() == Qt::Key_6 || e->key() == Qt::Key_7 || e->key() == Qt::Key_8
        || e->key() == Qt::Key_9) {
        if (str.compare("0") == 0)
            backspace();
        QLineEdit::keyPressEvent(e);
        setText(QString::number(text().toDouble(), 'g', 14));
    } else if (e->key() == Qt::Key_Up || e->key() == Qt::Key_Down
               || e->key() == Qt::Key_Left || e->key() == Qt::Key_Right) {
        QLineEdit::keyPressEvent(e);
    } else if (e->key() == Qt::Key_BackSpace) {
        if ((int)str.length() > 1)
            QLineEdit::keyPressEvent(e);
        else
            setText("");
    } else if (e->key() == Qt::Key_Period) {
        if (str.find(".") == -1)
            QLineEdit::keyPressEvent(e);
    } else if (e->key() == Qt::Key_Minus) {
        double d = str.toDouble();
        setText(QString::number(d, 'g', 14));
    } else {
        QWidget::keyPressEvent(e);
    }
}

MyNumberLineEdit::MyNumberLineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
}

MyNumberLineEdit::~MyNumberLineEdit()
{
}

// Makes the directory and its parents, all under /mnt/UsrDisk.
int createUsrDiskDir(QString path)
{
    QDir dir(QObject::tr(path.latin1()));
    int ok = 1;
    if (!dir.exists()) {
        QString root("/mnt/UsrDisk");
        std::vector<QString> parts;
        parts.push_back(root);
        QString rest = path.mid(13);
        printf("--------%s---\n", rest.latin1());
        int pos = rest.find("/");
        while (pos >= 0 && rest.length() > 1) {
            parts.push_back(rest.left(pos));
            rest = rest.mid(pos + 1);
            pos = rest.find("/");
        }
        parts.push_back(rest);

        dir = QDir(QObject::tr(parts.at(0).latin1()));
        for (uint i = 1; i < parts.size(); i++) {
            if (ok) {
                printf("--------i = %d, %s---\n", i, parts[i].latin1());
                ok = dir.cd(QObject::tr(parts.at(i).latin1()));
                if (!ok) {
                    dir.mkdir(QObject::tr(parts.at(i).latin1()));
                    ok = dir.cd(QObject::tr(parts.at(i).latin1()));
                }
            }
        }
        if (!ok)
            QMessageBox::information(0, QObject::tr("警告"), QObject::tr("不能建立文件夹:/") + QObject::tr(path.mid(13).latin1()) + QObject::tr("!!!"));
    }
    return ok;
}

// Screen size, origin of the drawing plane and directories of the two models.
void onInitMain()
{
    QWidget *desktop = QApplication::desktop();
    if (desktop) {
        gScreenWidth = desktop->width();
        gScreenHeight = desktop->height();
        if (gScreenWidth == 480) {
            gScreenFlag = 1;
            DmsSysX = 224;
            DmsSysY = 121;
        } else {
            DmsSysX = 144;
            DmsSysY = 105;
            gScreenFlag = 0;
        }
    }
    if (gScreenFlag == 1) {
        DMSPATH = "/mnt/UsrDisk/学习/图形计算/数学画板";
        STATPATH = "/mnt/UsrDisk/学习/统计/";
    } else {
        DMSPATH = "/mnt/UsrDisk/数学/图形计算/数学画板";
        STATPATH = "/mnt/UsrDisk/数学/统计";
    }
}
