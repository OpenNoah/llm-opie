// DMVHelper: the help window.
//
// Reconstructed from bin/dms.

#include "DMVHelper.h"
#include <qtextview.h>
#include <qlayout.h>
#include <qfile.h>
#include <qtextstream.h>
#include <qtextcodec.h>
#include <stdlib.h>

DMVHelper::DMVHelper(QString fileName, QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f, 0, true)   // vendor: the flags land in "modal"
{
    clearWFlags(WStyle_ContextHelp);
    m_textView = new QTextView(this);
    m_textView->setVScrollBarMode(QScrollView::AlwaysOn);
    m_textView->setTextFormat(Qt::RichText);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_textView);

    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path += "help/zh_CN/html/";
    path += fileName;
    QFile file(path);
    if (file.exists() && file.open(IO_ReadOnly)) {
        QTextStream stream(&file);
        QString text;
        while (!stream.atEnd()) {
            QTextCodec *codec = QTextCodec::codecForName("UTF8");
            text += codec->toUnicode(stream.readLine().latin1()) + "<br>";
        }
        file.close();
        m_textView->setText(text);
    } else {
        m_textView->setText(tr("没有发现帮助文件!!"));
    }
}

DMVHelper::~DMVHelper()
{
}
