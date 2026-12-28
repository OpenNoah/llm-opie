// CShowFileWindow: a text file of a pack (libqview.so).
#include "cshowfilewindow.h"

#include <iostream>
#include <stdio.h>

#include <qlayout.h>
#include <qmultilineedit.h>
#include <qpeapplication.h>
#include <qtextcodec.h>

#include "../libprecise/readzip.h"
#include "cmsgwindow.h"
#include "qview.h"

CShowFileWindow::CShowFileWindow(QString &zip, QString &name, QString &title, QWidget *parent, const char *n)
    : VMQDialog(parent, n)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    clearWFlags(WStyle_Minimize);
    QWidget::setCaption(title);
    QMultiLineEdit *edit = new QMultiLineEdit(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(edit);
    edit->setWordWrap(QMultiLineEdit::WidgetWidth);
    edit->setReadOnly(true);
    if (!gs_loadZip(zip.latin1()) || !gs_zipFileList) {
        CMsgWindow w(tr("读取试题包中文件失败"), 2000);
        w.exec();
        return;
    }
    QString file = name;
    if (file.at(0) == '/')
        file = file.right(file.length() - 1);
    int offset = 0, size = 0;
    if (gs_zipFileList->search_file(file.latin1(), &offset, &size) != 0) {
        CMsgWindow w(tr("资源包中未发现文件:\n  %1").arg(name), 2000);
        w.exec();
        return;
    }
    FILE *fp = fopen(zip.latin1(), "rb");
    if (fp) {
        char *buf = new char[size + 1];
        fseek(fp, offset, SEEK_SET);
        fread(buf, 1, size, fp);
        buf[size] = 0;
        edit->setText(QTextCodec::codecForName("GBK")->toUnicode(buf, size));
        delete[] buf;
        fclose(fp);
    }
}
