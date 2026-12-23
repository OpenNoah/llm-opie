/* vlinstructor.cpp: the experiment's instructions dialog. */
#include "vlinstructor.h"
#include "vlcpub.h"
#include <qfile.h>        /* QFile — procEnterLab */
#include <qtextcodec.h>   /* QTextCodec — procEnterLab's GBK leg */
#include <qbrush.h>       /* QBrush — setPaper */
#include <qmime.h>         /* QMimeSourceFactory — the image dir */

extern QString FILE_EXTENDED_NAME;
void showMainWindow(const char* path);

#define GBK_LAB_NOT_EXIST \
    "\xca\xb5\xc0\xfd\xca\xd4\xd1\xe9\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda\xa3\xac\xca\xc7\xb7\xf1\xb4\xb4\xbd\xa8\xd0\xc2\xb5\xc4\xca\xd4\xd1\xe9\x3f"
#define GBK_YES \
    "\xca\xc7"
#define GBK_NO \
    "\xb7\xf1"

#define GBK_GUIDE_SUFFIX \
    "\xa3\xad\xa3\xad\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc"
#define GBK_ENTER_LAB "\xbd\xf8\xc8\xeb\xca\xb5\xd1\xe9"
#define GBK_GUIDE_PLAIN "\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc"   /* 实验指导 */
#include <qaccel.h>        /* QAccel — initUI's key accelerators */
#include <qpushbutton.h>   /* the 进入实验 button */

#include <qregexp.h>
#include <qapplication.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qfontmetrics.h>
#include <qcolor.h>
#include <qfileinfo.h>
#include <qdatetime.h>
#include <stdlib.h>
#include <qpe/noahrootfs.h>
#include <stdio.h>

extern QString VLC_TEMP_DIR;   /* vlfile.cpp, "/tmp/vlc/" */

int parseRubric(QString& xmlPath, tagRubric& rubric)
{
    QDomDocument doc("rubric");
    QTextCodec* codec = QTextCodec::codecForName("GBK", FALSE);
    FILE* f = fopen(NOAH_PATH_C( codec->fromUnicode(xmlPath).data() ), "rb");
    if (!f)
        return 0;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* buf = new char[size + 1];
    fread(buf, 1, size, f);
    buf[size] = 0;
    fclose(f);
    if (!doc.setContent(QString::fromUtf8(buf, size))) {
        delete[] buf;
        return 0;
    }
    delete[] buf;
    QDomElement root = doc.documentElement();
    if (!(root.tagName() == "root"))
        return 0;
    rubric.str1 = root.attribute("ver", QString::null);
    QDomNode node = root.firstChild();
    while (!node.isNull()) {
        QDomElement elem = node.toElement();
        QString tag = elem.tagName();
        if (tag == "row_id") {
            rubric.str2 = elem.text();
        } else if (tag == "dms_id") {
            rubric.str3 = elem.text();
        } else if (tag == "title") {
            rubric.str4 = elem.text();
        } else if (tag == "kp") {
            rubric.str5 = elem.text();
        } else {
            if (g_nodeTagList.count() == 0)
                loadDefaultTag();
            for (int i = 0; i < g_nodeTagList.count(); i++) {
                if (tag == g_nodeTagList.at(i)->code && elem.text() != "") {
                    tagDetail* ri = new tagDetail;
                    ri->idx = i;
                    ri->str = elem.text();
                    rubric.items.append(ri);
                    break;
                }
            }
        }
        node = node.nextSibling();
    }
    return 1;
}

QString converRichText(QString& rich)
{
    QString s = rich;

    int open = s.find(QRegExp(QString("<sub>"), TRUE, FALSE), 0);
    while (open != -1) {
        int close = s.find("</sub>", open + 1);
        if (close == -1)
            break;
        QString content = s.mid(open + QString("<sub>").length(),
                                close - open - QString("<sub>").length());
        QString img = string2img(content, VLC_TEMP_DIR, 0);
        s.replace(open, (close - open) + QString("</sub>").length(), img);
        open = s.find(QRegExp(QString("<sub>"), TRUE, FALSE), open + img.length());
    }

    int open2 = s.find(QRegExp(QString("<sup>"), TRUE, FALSE), 0);
    while (open2 != -1) {
        int close = s.find("</sup>", open2 + 1);
        if (close == -1)
            break;
        QString content = s.mid(open2 + QString("<sup>").length(),
                                close - open2 - QString("<sup>").length());
        QString img = string2img(content, VLC_TEMP_DIR, 1);
        s.replace(open2, (close - open2) + QString("</sup>").length(), img);
        open2 = s.find(QRegExp(QString("<sup>"), TRUE, FALSE), open2 + img.length());
    }

    return s;
}

QString string2img(QString src, QString dir, int flag)
{
    QString s = src;             /* the vendor works on a local copy */
    s.replace(QRegExp("<br/>", TRUE, FALSE), QString::null);
    s.replace(QRegExp("&nbsp", TRUE, FALSE), QString::null);
    s.replace(QRegExp(";", TRUE, FALSE), QString::null);
    if (s.stripWhiteSpace() == QString::null || s.stripWhiteSpace() == "")
        return QString::null;

    int h = QApplication::fontMetrics().height() + 4;
    int w = QApplication::fontMetrics().width(s, -1);

    QPixmap pm(w, h, -1);

    if (qApp->activeWindow())
        pm.fill(qApp->activeWindow()->colorGroup().background());
    else {
        pm.fill(QColor(240, 243, 248));
    }
    QPainter p(&pm);
    QFont f = p.font();
    f.setPointSize(12);
    p.setFont(f);
    if (qApp->activeWindow())
        p.setPen(qApp->activeWindow()->colorGroup().foreground());
    else {
        p.setPen(QColor(0, 0, 0));
    }
    if (flag == 0)
        p.drawText(0, 0, pm.width(), pm.height(), Qt::AlignBottom | Qt::AlignHCenter, s);
    else
        p.drawText(0, 0, pm.width(), pm.height(), Qt::AlignTop | Qt::AlignHCenter, s);

    QString path;
    QString name = QString("%1%1%1%1%1%1")
        .arg((long)QDateTime::currentDateTime().date().year(), 0, 10)
        .arg((long)QDateTime::currentDateTime().date().month(), 0, 10)
        .arg((long)QDateTime::currentDateTime().date().day(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().hour(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().minute(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().second(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().msec(), 0, 10);
    do {
        path = dir + name + "-"
             + QString::number((unsigned long)(rand() * 1000000000), 10)
             + ".png";
    } while (QFile::exists(path) && QFileInfo(path).isFile());

    pm.save(path, "PNG");
    QString r("<img src = \"");
    r = r + path + "\" />";
    return r;
}

VLInstructor::VLInstructor(QString& path, bool b, VLPackage* pkg,
                           QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    m_path = path;
    m_pkg = pkg;
    m_b = b;
    QString xml = m_path + ".xml";
    if (!parseRubric(xml, m_rubric)) {
        tagRubric& r = m_rubric;
        r.str1 = "";
        r.str2 = "";
        r.str3 = "";
        r.str4 = "";
        r.str5 = "";
        r.items.setAutoDelete(TRUE);
        r.items.clear();
    }
    initUI();
}

VLInstructor::~VLInstructor()
{
    m_rubric.items.clear();
}

void VLInstructor::initUI()
{
    setFixedSize(320, 214);
    move(0, 0);
    if (m_rubric.str4 != "")
        setCaption(m_rubric.str4 + tr(GBK_GUIDE_SUFFIX));
    else
        setCaption(tr(GBK_GUIDE_PLAIN));
    QAccel* accel = new QAccel(this, (const char*)0);
    m_tabBar = new NK2TabBar(TRUE, TRUE, this, 0);
    m_tabBar->setFixedSize(320, 30);
    m_tabBar->move(0, 0);
    connect(m_tabBar, SIGNAL(selected(int)),
            this, SLOT(procSelectTab(int)));
    int id = accel->insertItem(4114, -1);          /* 0x1012 */
    accel->connectItem(id, m_tabBar, SLOT(leftbtnClicked()));
    id = accel->insertItem(4116, -1);              /* 0x1014 */
    accel->connectItem(id, m_tabBar, SLOT(rightbtnClicked()));
    m_textEdit = new CTextEdit(this, 0);
    m_textEdit->move(10, 35);
    m_textEdit->setTextFormat(Qt::RichText);
    if (m_b) {
        m_textEdit->setFixedSize(300, height() - 80);
        QPushButton* enter = new QPushButton(tr(GBK_ENTER_LAB), this, 0);
        enter->setFixedSize(70, 24);
        enter->move((width() - enter->width()) / 2,
                    m_textEdit->y() + m_textEdit->height() - 1 + 11);
        connect(enter, SIGNAL(clicked()), this, SLOT(procEnterLab()));
        id = accel->insertItem(4101, -1);          /* 0x1005 */
        accel->connectItem(id, this, SLOT(procEnterLab()));
    } else {
        /* no Enter button: the text area takes its space */
        m_textEdit->setFixedSize(300, height() - 40);
    }
    m_textEdit->setPaper(QBrush(Qt::white, Qt::SolidPattern));
    QMimeSourceFactory* fac = m_textEdit->mimeSourceFactory();
    QString dir = m_path.left(m_path.findRev('/', -1, TRUE) + 1);
    fac->addFilePath(dir);
    m_textEdit->setMimeSourceFactory(fac);
    m_textEdit->setFocus();
    initTabBar();
    if (m_tabBar->count() != 0)
        m_tabBar->setCurrentItem(0);
}

void VLInstructor::initTabBar()
{
    /* neither lookup is checked for 0 (vendor) */
    for (int i = 0; i < m_rubric.items.count(); i++) {
        nodeTag* it = g_nodeTagList.at(m_rubric.items.at(i)->idx);
        QString name = it->name;
        m_tabBar->appendItem(name);
    }
}

void VLInstructor::procEnterLab()
{
    QFile f(m_path + FILE_EXTENDED_NAME);
    if (!f.exists()) {
        int r = NK2MessageBox::information(this, QString(""),
            tr(GBK_LAB_NOT_EXIST), tr(GBK_YES), tr(GBK_NO),
            QString::null, 0, -1);
        if (r == 0)
            showMainWindow(0);
    } else {
        QString file = m_path + FILE_EXTENDED_NAME;
        QString pkgPath("");
        QString title = m_rubric.str4;
        if (m_pkg) {
            pkgPath = QString(m_pkg->m_strPath);
            file.replace(0, QString(m_pkg->m_strMountDir).length() + 1,
                         QString(""));
        }
        addRecentItemToList(file, pkgPath, title);
        showMainWindow(QTextCodec::codecForName("GBK")
                           ->fromUnicode(m_path + FILE_EXTENDED_NAME));
    }
}

void VLInstructor::procSelectTab(int index)
{
    QString text = converRichText(m_rubric.items.at(index)->str);
    text = text;
    m_textEdit->setText(text);
}

