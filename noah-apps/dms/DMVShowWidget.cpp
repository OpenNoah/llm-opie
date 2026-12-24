// DMVShowWidget: a page of a package.
//
// Reconstructed from bin/dms.

#include "DMVShowWidget.h"
#include <qapplication.h>
#include <qtabwidget.h>
#include <qtextview.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qmessagebox.h>
#include <qdom.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qdir.h>
#include <qtextstream.h>
#include <qregexp.h>
#include <qdatetime.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qevent.h>
#include <qmime.h>
#include <stdio.h>
#include <stdlib.h>
#include "DMVParseISO9660.h"
#include "mainwindow.h"
#include "dmsstattable.h"
#ifdef NOAH_HOST_ROOTFS
#include <qpe/noahfileops.h>
#endif

DMVShowWidget::DMVShowWidget(QMap<QString, QString> &tags, QString xmlFile, QWidget *parent,
                             const char *name, WFlags f)
    : NMQWidget(parent, name, f), m_xmlFile(xmlFile)
{
    m_showEnterBtn = true;
    loadWidgetUI();
}

void DMVShowWidget::loadWidgetUI()
{
    initUI();
    loadXMLFile(m_xmlFile);
    m_questionView->setText(m_question);
    m_analysisView->setText(m_analysis);
    m_solutionView->setText(m_solution);
    m_operationView->setText(m_operation);
}

DMVShowWidget::DMVShowWidget(QString packageName, QString dir, QString xmlFile, QWidget *parent,
                             const char *name, WFlags f)
    : NMQWidget(parent, name, f), m_xmlFile(xmlFile)
{
    m_showEnterBtn = true;
    SetCustomButtons(1);
    loadWidgetListUI(packageName, dir);
}

void DMVShowWidget::loadWidgetListUI(QString packageName, QString dir)
{
    initUI();
    m_parse = new DMVParseISO9660(packageName, false);
    if (m_parse && m_parse->isOk() && m_parse->setDir(dir)) {
        loadXMLFile(m_xmlFile);
        m_questionView->setText(m_question);
        m_analysisView->setText(m_analysis);
        m_solutionView->setText(m_solution);
        m_operationView->setText(m_operation);
    }
}

void DMVShowWidget::setXMLFile(QString xmlFile)
{
    qDebug("-------DMV set xml file ");
    m_xmlFile = xmlFile;
    loadXMLFile(xmlFile);
    m_questionView->setText(m_question);
    m_analysisView->setText(m_analysis);
    m_solutionView->setText(m_solution);
    m_operationView->setText(m_operation);
    qDebug("-------DMV set xml file 00 ");
}

void DMVShowWidget::loadXMLFile(QString xmlFile)
{
    QFile file(xmlFile);
    if (file.open(IO_ReadOnly)) {
        QString text;
        QTextStream stream(&file);
        stream.setEncoding(QTextStream::UnicodeUTF8);
        text = stream.readLine();
        while (!stream.atEnd())
            text += stream.readLine();
        QDomDocument doc;
        doc.setContent(text);
        m_rowId = getNodeText(doc, "row_id");
        m_dmsId = getNodeText(doc, "dms_id");
        m_title = getNodeText(doc, "title");
        m_kp = getNodeText(doc, "kp");
        m_question = dealHtmlSubSup(getNodeText(doc, "tblt"));
        m_analysis = dealHtmlSubSup(getNodeText(doc, "jxzd"));
        m_solution = dealHtmlSubSup(getNodeText(doc, "jtgc"));
        m_operation = dealHtmlSubSup(getNodeText(doc, "czsm"));
        m_questionView->mimeSourceFactory()->setFilePath(QStringList(QDir::currentDirPath()));
        if (!m_title.isEmpty())
            setCaption(m_title);
        file.close();
        if (QFile::exists(m_dmsId + ".dst"))
            m_enterBtn->setText(tr("进入统计"));
    } else {
        printf("----cannot open file!!!!\n");
    }
}

// QTextView of Qt 2 has no <sub> and <sup>: they become pictures.
QString DMVShowWidget::dealHtmlSubSup(QString html)
{
    QString out("");
    QString dir("/tmp/tmpDMS/");
    int begin = html.find("<sub>");
    int end = html.find("</sub>");
    QString text("");
    while (begin != -1 && end != -1 && begin + 5 < end) {
        out += html.left(begin);
        text = html.mid(begin + 5, end - begin - 5);
        out += string2img(text, dir, 0);
        html = html.mid(end + 6);
        begin = html.find("<sub>");
        end = html.find("</sub>");
    }
    begin = html.find("<sup>");
    end = html.find("</sup>");
    while (begin != -1 && end != -1 && begin + 5 < end) {
        out += html.left(begin);
        out += string2img(html.mid(begin + 5, end - begin - 5), dir, 1);
        html = html.mid(end + 6);
        begin = html.find("<sup>");
        end = html.find("</sup>");
    }
    out += html;
    return out;
}

// Draws the text as sub- or superscript, saves the picture in dir and returns its <img> tag.
QString DMVShowWidget::string2img(QString text, QString dir, int sup)
{
    QString s = text;
    s.replace(QRegExp("<br/>"), QString::null);
    s.replace(QRegExp("&nbsp"), QString::null);
    s.replace(QRegExp(";"), QString::null);
    if (s.stripWhiteSpace() == QString::null || s.stripWhiteSpace() == "")
        return QString::null;
    int h = QApplication::fontMetrics().height();
    int w = QApplication::fontMetrics().width(s);
    QPixmap pixmap(w, h + 4);
    if (!qApp->activeWindow())
        pixmap.fill(QColor(240, 243, 248));
    else
        pixmap.fill(qApp->activeWindow()->colorGroup().background());
    QPainter p(&pixmap);
    QFont ft(p.font());
    ft.setPointSize(12);
    p.setFont(ft);
    if (!qApp->activeWindow())
        p.setPen(QColor(0, 0, 0));
    else
        p.setPen(qApp->activeWindow()->colorGroup().foreground());
    if (sup == 0)
        p.drawText(0, 0, pixmap.width(), pixmap.height(), AlignBottom | AlignHCenter, s);
    else
        p.drawText(0, 0, pixmap.width(), pixmap.height(), AlignTop | AlignHCenter, s);
    QString fileName;
    // vendor: made but not used, the name is a random number
    QString date = QString("%1%1%1%1%1%1").arg(QDateTime::currentDateTime().date().year())
                       .arg(QDateTime::currentDateTime().date().month())
                       .arg(QDateTime::currentDateTime().date().day())
                       .arg(QDateTime::currentDateTime().time().hour())
                       .arg(QDateTime::currentDateTime().time().minute())
                       .arg(QDateTime::currentDateTime().time().second())
                       .arg(QDateTime::currentDateTime().time().msec());
    while (true) {
        fileName = dir + QString::number((uint)rand() * 1000000000) + ".png";
        if (!QFile::exists(fileName) || !QFileInfo(fileName).isFile())
            break;
    }
    pixmap.save(fileName, "PNG");
    QString img("<img src = \"");
    img = img + fileName + "\" />";
    return img;
}

QString DMVShowWidget::getNodeText(QDomDocument &doc, QString tag)
{
    QString text;
    QDomNodeList list = doc.elementsByTagName(tag);
    if (list.length() == 1) {
        QDomNode n = list.item(0).firstChild();
        while (!n.isNull()) {
            if (n.nodeType() == QDomNode::TextNode) {
                qDebug("---text--");
                text = n.nodeValue();
                break;
            }
            if (n.nodeType() == QDomNode::CDATASectionNode) {
                qDebug("---cdata--");
                text = n.toCDATASection().data();
                break;
            }
            qDebug("------type=%d", n.nodeType());
            n = n.nextSibling();
        }
    }
    return text;
}

DMVShowWidget::~DMVShowWidget()
{
    if (m_parse) {
        delete m_parse;
        m_parse = 0;
    }
    if (QFile::exists("/tmp/tmpDMS/"))
#ifdef NOAH_HOST_ROOTFS
        noahRemove("/tmp/tmpDMS/");
#else
        system("rm -rf /tmp/tmpDMS/");
#endif
    qApp->removeEventFilter(this);
}

void DMVShowWidget::initUI()
{
    m_back = false;
    m_parse = 0;
    setCaption(tr("题目"));
    QFont ft(font());
    ft.setPointSize(16);
    setFont(ft);
    qApp->installEventFilter(this);

    m_tab = new QTabWidget(this);
    connect(m_tab, SIGNAL(currentChanged( QWidget * )), this, SLOT(setWidgetFocus(QWidget *)));
    ft.setPointSize(16);

    m_questionPage = new QWidget(this);
    m_questionView = new QTextView(m_questionPage);
    m_questionView->setFont(ft);
    m_questionView->setFocus();
    m_questionView->setTextFormat(RichText);
    m_questionView->setMargin(0);
    QVBoxLayout *questionLayout = new QVBoxLayout(m_questionPage);
    questionLayout->setResizeMode(QLayout::FreeResize);
    questionLayout->addWidget(m_questionView);

    m_analysisPage = new QWidget(this);
    m_analysisView = new QTextView(m_analysisPage);
    m_analysisView->setFont(ft);
    m_analysisView->setTextFormat(RichText);
    m_analysisView->setMargin(0);
    QVBoxLayout *analysisLayout = new QVBoxLayout(m_analysisPage);
    analysisLayout->setResizeMode(QLayout::FreeResize);
    analysisLayout->addWidget(m_analysisView);

    m_solutionPage = new QWidget(this);
    m_solutionView = new QTextView(m_solutionPage);
    m_solutionView->setFont(ft);
    m_solutionView->setTextFormat(RichText);
    m_solutionView->setMargin(0);
    QVBoxLayout *solutionLayout = new QVBoxLayout(m_solutionPage);
    solutionLayout->setResizeMode(QLayout::FreeResize);
    solutionLayout->addWidget(m_solutionView);

    m_operationPage = new QWidget(this);
    m_operationView = new QTextView(m_operationPage);
    m_operationView->setFont(ft);
    m_operationView->setTextFormat(RichText);
    m_operationView->setMargin(0);
    QVBoxLayout *operationLayout = new QVBoxLayout(m_operationPage);
    operationLayout->setResizeMode(QLayout::FreeResize);
    operationLayout->addWidget(m_operationView);

    m_tab->addTab(m_questionPage, tr("同步例题"));
    m_tab->addTab(m_analysisPage, tr("解析指导"));
    m_tab->addTab(m_solutionPage, tr("解题过程"));
    m_tab->addTab(m_operationPage, tr("操作说明"));

    if (m_showEnterBtn) {
        m_enterBtn = new QPushButton(tr("进入画板"), this);
        connect(m_enterBtn, SIGNAL(clicked()), this, SLOT(clickedEnterBtn()));
    }
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setResizeMode(QLayout::FreeResize);
    layout->addWidget(m_tab);
    if (m_showEnterBtn) {
        QHBoxLayout *btnLayout = new QHBoxLayout();
        btnLayout->addStretch();
        btnLayout->addWidget(m_enterBtn);
        btnLayout->addStretch();
        layout->addLayout(btnLayout);
    }
    if (!QFile::exists("/tmp/tmpDMS/")) {
#ifdef NOAH_HOST_ROOTFS
        if (noahMakeDir("/tmp/tmpDMS/")) {
#else
        if (system("mkdir /tmp/tmpDMS/")) {
#endif
            m_showEnterBtn = false;
            return;
        }
    }
}

QImage DMVShowWidget::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path += "pics/np1000/dms/";
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += (state & 1) && (state & 2) ? "up_clk.png" : "up.png";
        break;
    default:
        break;
    }
    return QImage(path);
}

QString DMVShowWidget::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path += "pics/np1000/dms/";
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += (state & 1) && (state & 2) ? "up_clk.png" : "up.png";
        break;
    default:
        break;
    }
    return path;
}

QString DMVShowWidget::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("返回上一级");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void DMVShowWidget::clickedEnterBtn()
{
    QString fileName("");
    if (QFile::exists(m_dmsId + ".dms")) {
        fileName = m_dmsId + ".dms";
        m_dmsWindow = new MainWindow(m_xmlFile, fileName);
        connect(m_dmsWindow, SIGNAL(signalClose()), this, SLOT(closeDMSWindow()));
        if (m_dmsWindow) {
            m_dmsWindow->showMaximized();
            m_dmsWindow->createFunBtn();
            m_dmsWindow->startTimer(20);
        }
    } else if (QFile::exists(m_dmsId + ".dst")) {
        fileName = m_dmsId + ".dst";
        DMSStatTable *table = new DMSStatTable();
        table->ReadDataFromFile(fileName);
        table->showMaximized();
        table->showTable(false);
    } else {
        QString msg = tr("找不到对应的DMS文件!!!");
        QMessageBox::information(this, tr("提示"), msg, tr("确定"),
                                 QString::null, QString::null, 1);
    }
}

bool DMVShowWidget::eventFilter(QObject *o, QEvent *e)
{
    if (isActiveWindow() && e->type() == QEvent::KeyPress) {
        QKeyEvent *k = (QKeyEvent *)e;
        switch (k->key()) {
        case Key_Escape:
            m_back = true;
            close();
            return true;
        }
    }
    return NMQWidget::eventFilter(o, e);
}

void DMVShowWidget::closeEvent(QCloseEvent *e)
{
    NMQWidget::closeEvent(e);
    emit signalClose();
}

void DMVShowWidget::closeDMSWindow()
{
    if (m_dmsWindow) {
        delete m_dmsWindow;
        m_dmsWindow = 0;
    }
}

void DMVShowWidget::clickedOperBtn()
{
}

void DMVShowWidget::clickedExtraBtn()
{
}

void DMVShowWidget::clickedParseBtn()
{
}

void DMVShowWidget::clickedSyncBtn()
{
}

void DMVShowWidget::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        m_back = true;
        close();
        break;
    default:
        break;
    }
}

void DMVShowWidget::setWidgetFocus(QWidget *page)
{
    if (page == m_questionPage)
        m_questionView->setFocus();
    else if (page == m_analysisPage)
        m_analysisView->setFocus();
    else if (page == m_solutionPage)
        m_solutionView->setFocus();
    else if (page == m_operationPage)
        m_operationView->setFocus();
}
