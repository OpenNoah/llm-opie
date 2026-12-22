// WSDataPackView (see wsdatapackview.h).

#include "wsdatapackview.h"
#include <qtextbrowser.h>
#include <qtextcodec.h>
#include <string.h>
#include "nk2noh.h"

WSDataPackView::~WSDataPackView()
{
    if (m_view) {
        delete m_view;
        m_view = 0;
    }
}

void WSDataPackView::initUI()
{
    setCaption(tr("Data Packages Information"));
    m_view = new QTextBrowser(this, 0);
    setCentralWidget(m_view);
    QString text("");
    tagDataPackInfo info;
    if (NK2_NOH_GetDataPackInfo(&info, 0)) {
        text.append(tr("Filename: "))
            .append(QTextCodec::codecForName("GBK")->toUnicode(info.path));
        text.append("\n").append(tr("Package name: "))
            .append(QTextCodec::codecForName("GBK")->toUnicode(info.name));
        text.append("\n").append(tr("Package version: "))
            .append(QTextCodec::codecForName("GBK")->toUnicode(info.version));
        text.append("\n").append(tr("Create Time: "))
            .append(QTextCodec::codecForName("GBK")->toUnicode(info.create));
    } else {
        text = QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
    }
    char version[100];
    memset(version, 0, sizeof(version));
    NK2_NOH_GetEngineVersion(version);
    text.append("\n\n").append(tr("Engine Version: "))
        .append(QTextCodec::codecForName("GBK")->toUnicode(version));
    m_view->setText(text, QString::null);
}

WSDataPackView::WSDataPackView(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    initUI();
}

void WSDataPackView::showInfo(QWidget *parent, const char *name)
{
    WSDataPackView *view = new WSDataPackView(parent, name);
    view->exec(true);
    delete view;
}
