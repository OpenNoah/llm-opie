/* vlinstructor.cpp: the experiment's instructions dialog. */
#include "vlinstructor.h"
#include <qfile.h>        /* QFile — procEnterLab */
#include <qtextcodec.h>   /* QTextCodec — procEnterLab's GBK leg */
#include <qbrush.h>       /* QBrush — setPaper */
#include <qmime.h>         /* QMimeSourceFactory — the image dir */

extern QString FILE_EXTENDED_NAME; /* vlfile.cpp @0x6484a8 = ".vle" */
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
 * high, else height() - 40. VLEMainWindow opens the guide with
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

#include "vlinstructor.moc"