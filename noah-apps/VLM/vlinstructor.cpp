/* vlinstructor.cpp: the experiment's instructions dialog. */
#include "vlinstructor.h"
#include <qfile.h>        /* QFile — procEnterLab */
#include <qtextcodec.h>   /* QTextCodec — procEnterLab's GBK leg */
#include <qbrush.h>       /* QBrush — setPaper */
#include <qmime.h>         /* QMimeSourceFactory — the image dir */

extern QString FILE_EXTENDED_NAME; /* vlfile.cpp @0x6484a8 = ".vlm" */
void showMainWindow(const char* path); /* vlfree.cpp @0x55c3d0 */

/* GBK literals (vendor .rodata): －－实验指导 @0x5cfdcc, 进入实验 @0x5cfe00,
 * 实例试验文件不存在，是否创建新的试验? @0x5cfe1c, 是 @0x5cecb8, 否 @0x5cecbc */
#define GBK_LAB_NOT_EXIST \
    "\xca\xb5\xc0\xfd\xca\xd4\xd1\xe9\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda\xa3\xac\xca\xc7\xb7\xf1\xb4\xb4\xbd\xa8\xd0\xc2\xb5\xc4\xca\xd4\xd1\xe9\x3f"
#define GBK_YES \
    "\xca\xc7"
#define GBK_NO \
    "\xb7\xf1"

#define GBK_GUIDE_SUFFIX \
    "\xa3\xad\xa3\xad\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc"
#define GBK_ENTER_LAB "\xbd\xf8\xc8\xeb\xca\xb5\xd1\xe9"
#define GBK_GUIDE_PLAIN "\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc"   /* 实验指导 @0x5cfdd0 */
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

extern QString VLM_TEMP_DIR;   /* vlfile.cpp, "/tmp/vlm/" */

int parseRubric(QString& xmlPath, tagRubric& rubric)
{
    QDomDocument doc("rubric");           /* 0x4dcd80 */
    QTextCodec* codec = QTextCodec::codecForName("GBK", FALSE);
                                         /* 0x4dcde0 */
    FILE* f = fopen(NOAH_PATH_C( codec->fromUnicode(xmlPath).data() ), "rb");
                                         /* 0x4dce00/0x4dce20 — the GBK
                                          * path is a temporary, freed
                                          * after fopen (0x4dce44) */
    if (!f)
        return 0;                         /* 0x4dd6e8 */
    fseek(f, 0, SEEK_END);                /* 0x4dce60 */
    long size = ftell(f);                 /* 0x4dce78 */
    fseek(f, 0, SEEK_SET);                /* 0x4dce90 */
    char* buf = new char[size + 1];       /* 0x4dceac */
    fread(buf, 1, size, f);               /* 0x4dcec8 */
    buf[size] = 0;                        /* 0x4dcee4 */
    fclose(f);                            /* 0x4dcee8 */
    /* the UTF-8 content (0x4dcefc) is a temporary: the vendor frees it
     * right after setContent, before delete[] buf (0x4dcf68) */
    if (!doc.setContent(QString::fromUtf8(buf, size))) {   /* 0x4dcf1c */
        delete[] buf;                     /* 0x4dd2c8 */
        return 0;                         /* 0x4dd2dc */
    }
    delete[] buf;                         /* 0x4dcf80 */
    QDomElement root = doc.documentElement();
                                         /* 0x4dcfa0 */
    if (!(root.tagName() == "root"))      /* 0x4dcfb8/0x4dcfd4 (operator==) */
        return 0;                         /* 0x4dd02c */
    rubric.str1 = root.attribute("ver", QString::null);
                                         /* 0x4dd05c/0x4dd074 */
    QDomNode node = root.firstChild();    /* 0x4dd120 */
    while (!node.isNull()) {              /* 0x4dd138 */
        QDomElement elem = node.toElement();
                                         /* 0x4dd154 */
        QString tag = elem.tagName();     /* 0x4dd16c */
        if (tag == "row_id") {            /* 0x4dd188 */
            rubric.str2 = elem.text();    /* 0x4dd1c8 */
        } else if (tag == "dms_id") {     /* 0x4dd328 */
            rubric.str3 = elem.text();    /* 0x4dd370 */
        } else if (tag == "title") {      /* 0x4dd3b0 */
            rubric.str4 = elem.text();    /* 0x4dd3f8 */
        } else if (tag == "kp") {         /* 0x4dd638 */
            rubric.str5 = elem.text();    /* 0x4dd65c */
        } else {
            if (g_nodeTagList.count() == 0)
                loadDefaultTag();
            for (uint i = 0; i < g_nodeTagList.count(); i++) {
                if (tag == g_nodeTagList.at(i)->code && elem.text() != "") {
                    tagDetail* ri = new tagDetail;
                    ri->idx = i;
                    ri->str = elem.text();
                    rubric.items.append(ri);
                    break;
                }
            }
        }
        node = node.nextSibling();        /* 0x4dd21c/0x4dd230 */
    }
    return 1;                             /* 0x4dd69c */
}

QString converRichText(QString& rich)
{
    QString s = rich;                 /* 0x4e0f24 — the return value (NRVO) */

    int open = s.find(QRegExp(QString("<sub>"), TRUE, FALSE), 0);
    while (open != -1) {
        int close = s.find("</sub>", open + 1);
        if (close == -1)
            break;
        QString content = s.mid(open + QString("<sub>").length(),
                                close - open - QString("<sub>").length());
        QString img = string2img(content, VLM_TEMP_DIR, 0);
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
        QString img = string2img(content, VLM_TEMP_DIR, 1);
        s.replace(open2, (close - open2) + QString("</sup>").length(), img);
        open2 = s.find(QRegExp(QString("<sup>"), TRUE, FALSE), open2 + img.length());
    }

    return s;
}

/* The vendor binary reads QApplication's PRIVATE static active_window
 * directly: the slot [0x6475c4] resolves at load to libqte's
 * qApp->activeWindow() (0x543f8c — probe + symbol
 * verified), dereferenced at 0x4df670/0x4df710 (the inlined
 * activeWindow() pattern). Reference the same exported symbol by its
 * mangled name — variable symbols are not re-mangled. */
QString string2img(QString src, QString dir, int flag)
{
    QString s = src;             /* the vendor works on a local copy */
    s.replace(QRegExp("<br/>", TRUE, FALSE), QString::null);
                                 /* 0x4df274 */
    s.replace(QRegExp("&nbsp", TRUE, FALSE), QString::null);
                                 /* 0x4df320 */
    s.replace(QRegExp(";", TRUE, FALSE), QString::null);
                                 /* 0x4df3dc — strips EVERY ';' */
    /* Ghidra (2026-12-18): null OR "" (Qt 2 compares "" != null), so a
     * whitespace-only text gives no image. Ours tested null only. */
    if (s.stripWhiteSpace() == QString::null || s.stripWhiteSpace() == "")
        return QString::null;    /* 0x4df48c/0x4df4b0/0x4df51c */

    int h = QApplication::fontMetrics().height() + 4;
                                 /* 0x4df5ac/0x4df5c8 — a temporary, like
                                    the width's (Ghidra) */
    int w = QApplication::fontMetrics().width(s, -1);
                                 /* 0x4df614 — the second temp */

    QPixmap pm(w, h, -1);        /* 0x4df650 */

                                 /* 0x4df668 — the private static, direct */
    if (qApp->activeWindow())
        pm.fill(qApp->activeWindow()->colorGroup().background());
                                 /* 0x4df680 — br[10].data->color */
    else {
         /* 0x4e0350: setRgb on the unconstructed temp */
        pm.fill(QColor(240, 243, 248));
    }
    QPainter p(&pm);             /* 0x4df6b4 */
    QFont f = p.font();          /* 0x4df6d0 — the painter's cfont */
    f.setPointSize(12);          /* 0x4df6e8 */
    p.setFont(f);                /* 0x4df700 */
    if (qApp->activeWindow())
        p.setPen(qApp->activeWindow()->colorGroup().foreground());
                                 /* 0x4df720 — br[0].data->color */
    else {
               /* 0x4e03cc — black */
        p.setPen(QColor(0, 0, 0));
    }
    if (flag == 0)
        p.drawText(0, 0, pm.width(), pm.height(), Qt::AlignBottom | Qt::AlignHCenter, s);
    else
        p.drawText(0, 0, pm.width(), pm.height(), Qt::AlignTop | Qt::AlignHCenter, s);

    QString path;                /* 0x4df7a4 — the hoisted default ctor */
    /* The name is built once, before the loop, as one chained .arg()
     * expression (Ghidra, 2026-12-18; ours rebuilt it per iteration). The
     * seventh arg finds no %1 left; each call reads a fresh
     * currentDateTime (vendor quirks). */
    QString name = QString("%1%1%1%1%1%1")       /* 0x4df7d8 — 0x5cfe58 */
        .arg((long)QDateTime::currentDateTime().date().year(), 0, 10)
        .arg((long)QDateTime::currentDateTime().date().month(), 0, 10)
        .arg((long)QDateTime::currentDateTime().date().day(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().hour(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().minute(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().second(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().msec(), 0, 10);
    do {
        /* one expression; rand() * 1e9 is a signed multiply, its low 32
         * bits reinterpreted unsigned (0x4dfc48) */
        path = dir + name + "-"
             + QString::number((unsigned long)(rand() * 1000000000), 10)
             + ".png";
    } while (QFile::exists(path) && QFileInfo(path).isFile());
                                 /* 0x4dfea0/0x4dfebc — regen on collision */

    pm.save(path, "PNG");        /* 0x4dffd4 — the result ignored */
    QString r("<img src = \"");
    r = r + path + "\" />";     /* 0x4dffec/0x4e005c */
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
    /* D1 @0x4e3bcc (2026-12-18; was empty): the rubric list is cleared
     * first (0x4e3c18), then the members destruct (QList<tagDetail>,
     * autoDelete → the items are freed) */
    m_rubric.items.clear();
}

/* initUI @0x4ddb54 (2280 B), identical to the vendor (2026-12-19).
 * Caption: str4 + tr(" -- guide") or tr(guide) when str4 is empty.
 * Tab bar (320 x 30) with Left/Right accelerators (0x1012/0x1014); a
 * rich-text CTextEdit at (10, 35), white paper, with the lab file's
 * directory added to its mime source path. Only when m_b (ctor arg 2)
 * is set is there an Enter button (70 x 24, centred below the text,
 * accelerator 0x1005 -> procEnterLab); the text is then height() - 80
 * high, else height() - 40. VLMMainWindow opens the guide with
 * m_b = false, VLFileBrowser with true. */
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
            QString::null, 0, -1);           /* tr() on all three (Ghidra) */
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

