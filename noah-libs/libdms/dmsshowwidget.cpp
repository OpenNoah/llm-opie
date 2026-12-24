// Shows the formula of an object over the drawing.

#include <qfileinfo.h>
#include <qstringlist.h>
#include <stdlib.h>

#include <qabstractlayout.h>
#include <qapplication.h>
#include <qdatetime.h>
#include <qdir.h>
#include <qfile.h>
#include <qlayout.h>
#include <qmime.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qscrollview.h>
#include <qtabwidget.h>
#include <qtextview.h>

#include "dmsgeometry.h"
#include "dmsshowwidget.h"
#include "nmqwidget.h"
#ifdef NOAH_HOST_ROOTFS
#include <qpe/noahfileops.h>
#endif

void DMSShowWidget::clickedSyncBtn()
{
}

void DMSShowWidget::clickedParseBtn()
{
}

void DMSShowWidget::clickedExtraBtn()
{
}

void DMSShowWidget::clickedOperBtn()
{
}

bool DMSShowWidget::eventFilter(QObject *obj, QEvent *e)
{
    if (e->type() == QEvent::KeyPress && ((QKeyEvent *)e)->key() == Qt::Key_Escape)
        close(false);
    return QObject::eventFilter(obj, e);
}

QString DMSShowWidget::getNodeText(QDomDocument &doc, QString tag)
{
    QString text;
    QDomNodeList list = doc.elementsByTagName(tag);
    if (list.length() == 1) {
        QDomNode node = list.item(0).firstChild();
        while (!node.isNull()) {
            if (node.nodeType() == QDomNode::TextNode) {
                text = node.nodeValue();
                break;
            } else if (node.nodeType() == QDomNode::CDATASectionNode) {
                text = node.toCDATASection().data();
                break;
            }
            node = node.nextSibling();
        }
    }
    return text;
}

void DMSShowWidget::initUI()
{
    m_216 = false;
    setCaption(tr("题目"));
    QFont font2(font());
    font2.setPointSize(14);
    setFont(font2);
    qApp->installEventFilter(this);
    clearWFlags(WStyle_ContextHelp);
    m_256 = new QTabWidget(this);
    QWidget *widget = new QWidget(this);
    m_260 = new QTextView(widget);
    m_260->setHScrollBarMode(QScrollView::AlwaysOff);
    m_260->setTextFormat(RichText);
    m_260->setMargin(0);
    QBoxLayout *layout = new QVBoxLayout(widget);
    layout->setResizeMode(QLayout::FreeResize);
    layout->addWidget(m_260);
    QWidget *widget2 = new QWidget(this);
    m_264 = new QTextView(widget2);
    m_264->setHScrollBarMode(QScrollView::AlwaysOff);
    m_264->setTextFormat(RichText);
    m_264->setMargin(0);
    layout = new QVBoxLayout(widget2);
    layout->setResizeMode(QLayout::FreeResize);
    layout->addWidget(m_264);
    QWidget *widget3 = new QWidget(this);
    m_268 = new QTextView(widget3);
    m_268->setHScrollBarMode(QScrollView::AlwaysOff);
    m_268->setTextFormat(RichText);
    m_268->setMargin(0);
    layout = new QVBoxLayout(widget3);
    layout->setResizeMode(QLayout::FreeResize);
    layout->addWidget(m_268);
    QWidget *widget4 = new QWidget(this);
    m_272 = new QTextView(widget4);
    m_272->setHScrollBarMode(QScrollView::AlwaysOff);
    m_272->setTextFormat(RichText);
    m_272->setMargin(0);
    layout = new QVBoxLayout(widget4);
    layout->setResizeMode(QLayout::FreeResize);
    layout->addWidget(m_272);
    m_256->addTab(widget, tr("同步例题"));
    m_256->addTab(widget2, tr("解析指导"));
    m_256->addTab(widget3, tr("解题过程"));
    m_256->addTab(widget4, tr("操作说明"));
    (new QVBoxLayout(this))->addWidget(m_256);
    if (!QFile::exists("/tmp/tmpDMS/"))
#ifdef NOAH_HOST_ROOTFS
        noahMakeDir("/tmp/tmpDMS/");
#else
        system("mkdir /tmp/tmpDMS/");
#endif
}

DMSShowWidget::DMSShowWidget(QWidget *parent, const char *name, WFlags wFlags)
    : NMQWidget(parent, name, wFlags)
{
    initUI();
}

DMSShowWidget::~DMSShowWidget()
{
    qApp->removeEventFilter(this);
    if (QFile::exists("/tmp/tmpDMS/"))
#ifdef NOAH_HOST_ROOTFS
        noahRemove("/tmp/tmpDMS/");
#else
        system("rm -rf /tmp/tmpDMS/");
#endif
}

QString DMSShowWidget::string2img(QString text, QString dir, int sup)
{
    QString str(text);
    str.replace(QRegExp("<br/>"), QString::null);
    str.replace(QRegExp("&nbsp"), QString::null);
    str.replace(QRegExp(";"), QString::null);
    if (str.stripWhiteSpace() == QString::null || str.stripWhiteSpace() == "")
        return QString::null;
    int h = QApplication::fontMetrics().height();
    int w = QApplication::fontMetrics().width(str);
    QPixmap pixmap(w, h + 4);
    if (!qApp->activeWindow())
        pixmap.fill(QColor(240, 243, 248));
    else
        pixmap.fill(qApp->activeWindow()->colorGroup().background());
    QPainter painter(&pixmap);
    QFont font(painter.font());
    font.setPointSize(12);
    painter.setFont(font);
    if (!qApp->activeWindow())
        painter.setPen(QColor(0, 0, 0));
    else
        painter.setPen(qApp->activeWindow()->colorGroup().foreground());
    if (!sup)
        painter.drawText(0, 0, pixmap.width(), pixmap.height(), AlignHCenter | AlignBottom, str);
    else
        painter.drawText(0, 0, pixmap.width(), pixmap.height(), AlignHCenter | AlignTop, str);
    QString path;
    QString name = QString("%1%1%1%1%1%1").arg(QDateTime::currentDateTime().date().year()).arg(QDateTime::currentDateTime().date().month()).arg(QDateTime::currentDateTime().date().day()).arg(QDateTime::currentDateTime().time().hour()).arg(QDateTime::currentDateTime().time().minute()).arg(QDateTime::currentDateTime().time().second()).arg(QDateTime::currentDateTime().time().msec());
    while (true) {
        path = dir + QString::number(rand() * 1000000000u) + ".png";
        if (!QFile::exists(path) || !QFileInfo(path).isFile())
            break;
    }
    pixmap.save(path, "PNG");
    QString img("<img src = \"");
    img = img + path + "\" />";
    return img;
}

QString DMSShowWidget::dealHtmlSubSup(QString text)
{
    QString html("");
    QString dir("/tmp/tmpDMS/");
    dir = "/tmp/";
    int pos = text.find("<sub>");
    int end = text.find("</sub>");
    QString str("");
    while (pos != -1 && end != -1 && pos + 5 < end) {
        html += text.left(pos);
        str = text.mid(pos + 5, end - pos - 5);
        html += string2img(str, dir, 0);
        text = text.mid(end + 6);
        pos = text.find("<sub>");
        end = text.find("</sub>");
    }
    pos = text.find("<sup>");
    end = text.find("</sup>");
    while (pos != -1 && end != -1 && pos + 5 < end) {
        html += text.left(pos);
        html += string2img(text.mid(pos + 5, end - pos - 5), dir, 1);
        text = text.mid(end + 6);
        pos = text.find("<sup>");
        end = text.find("</sup>");
    }
    html += text;
    return html;
}

void DMSShowWidget::loadXMLFile(QString name)
{
    QFile file(name);
    if (file.open(IO_ReadOnly)) {
        QDomDocument doc;
        doc.setContent(&file);
        m_224 = getNodeText(doc, "row_id");
        m_228 = getNodeText(doc, "dms_id") + ".dms";
        m_232 = getNodeText(doc, "page");
        m_236 = getNodeText(doc, "kp");
        m_240 = dealHtmlSubSup(getNodeText(doc, "tblt"));
        m_244 = dealHtmlSubSup(getNodeText(doc, "jxzd"));
        m_248 = dealHtmlSubSup(getNodeText(doc, "jtgc"));
        m_252 = dealHtmlSubSup(getNodeText(doc, "czsm"));
        m_260->mimeSourceFactory()->setFilePath(QStringList(QDir::currentDirPath()));
    }
}

void DMSShowWidget::setXMLFile(QString str)
{
    m_220 = str;
    loadXMLFile(QString(str));
    m_260->setText(m_240);
    m_264->setText(m_244);
    m_268->setText(m_248);
    m_272->setText(m_252);
}
