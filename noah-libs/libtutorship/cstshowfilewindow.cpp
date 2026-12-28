// CSTShowFileWindow: a text file of a pack (libtutorship.so).
#include "cstshowfilewindow.h"

#include <iostream>
#include <stdio.h>

#include <qaccel.h>
#include <qlayout.h>
#include <qpeapplication.h>
#include <qtextcodec.h>

#include "../libprecise/readzip.h"
#include "cstmsgwindow.h"
#include "ctextedit.h"
#include "tutorship.h"

CSTShowFileWindow::CSTShowFileWindow(QString &zip, QString &name, QString &title, QWidget *parent, const char *n)
    : STQDialog(parent, n)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QWidget::setCaption(title);
    QFont f(font());
    f.setPointSize(16);
    setFont(f);
    clearWFlags(WStyle_Minimize);
    CTextEdit *view = new CTextEdit(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    view->setTextFormat(RichText);
    if (!st_gs_loadZip(zip.latin1())) {
        CSTMsgWindow w(tr("读取试题包中文件失败"), 2000);
        w.exec();
        return;
    } else {
        QString file = name;
        if (file.at(0) == '/')
            file = file.right(file.length() - 1);
        int offset = 0, size = 0;
        if (st_gs_zipFileList->search_file(file.latin1(), &offset, &size) != 0) {
            CSTMsgWindow w(tr("资源包中未发现文件:\n  %1").arg(name), 2000);
            w.exec();
            return;
        }
        FILE *fp = fopen(zip.latin1(), "rb");
        if (fp) {
            char *buf = new char[size + 1];
            fseek(fp, offset, SEEK_SET);
            fread(buf, 1, size, fp);
            buf[size] = 0;
            view->setText(QTextCodec::codecForName("GBK")->toUnicode(buf, size));
            delete[] buf;
            fclose(fp);
        }
    }
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
}

CSTShowFileWindow::CSTShowFileWindow(QString &text, QString title, QWidget *parent, const char *n)
    : STQDialog(parent, n)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QWidget::setCaption(title);
    QFont f(font());
    f.setPointSize(16);
    setFont(f);
    clearWFlags(WStyle_Minimize);
    CTextEdit *view = new CTextEdit(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    view->setTextFormat(RichText);
    view->setText(text);
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
}
