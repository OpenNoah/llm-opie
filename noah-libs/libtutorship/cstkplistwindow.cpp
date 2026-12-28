// CSTKpListWindow: the knowledge points of a pack as a tree (libtutorship.so).
#include <iostream>

#include "cstkplistwindow.h"

#include <stdio.h>

#include <qaccel.h>
#include <qdom.h>
#include <qheader.h>
#include <qlayout.h>
#include <qtextcodec.h>

#include <qpeapplication.h>

#include "../libprecise/readzip.h"
#include "cstkpsearchwindow.h"
#include "cstkpviewwindow.h"
#include "cstlistview.h"
#include "cstmsgwindow.h"
#include "tutorship.h"

static const char KP_FILE_EXT[] = "tutorship_ext.xml";
static const char KP_FILE[] = "tutorship.xml";
static const char KP_TITLE[] = "知识点学习";

#define TITLE_BUTTON ((WindowDecorationInterface::Button)4)

CSTGradeItem::CSTGradeItem(QListView *parent, QListViewItem *after, CSTGrade &g)
    : CSTListViewItem(parent, after, "CSTGradeItem")
{
    grade.id = g.id;
    grade.code = g.code;
    grade.name = g.name;
    setText(0, grade.name);
}

int CSTKpListWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    }
}

int CSTKpListWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
    }
}

CSTKpListWindow::CSTKpListWindow(const char *file, QWidget *parent, const char *name)
    : STQDialog(parent, name), zip(file)
{
    qDebug("class CSTKpListWindow: CSTKpListWindow(QString &) In");
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    initUI();
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
    qDebug("class CSTKpListWindow: CSTKpListWindow(QString &) Out");
}

void CSTKpListWindow::initUI()
{
    qDebug("class CSTKpListWindow: initUI() In");
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    setCaption(tr(KP_TITLE));
    SetCustomButtons(1);
    list = new CSTListView(this);
    list->setHScrollBarMode(QScrollView::AlwaysOff);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(list);
    list->setSorting(-1);
    connect(list, SIGNAL(signal_return()), this, SLOT(close()));
    connect(list, SIGNAL(clicked( QListViewItem *)), this, SLOT(slot_selected(QListViewItem *)));
    connect(list, SIGNAL(signal_enter( QListViewItem *)), this, SLOT(slot_selected(QListViewItem *)));
    list->header()->hide();
    list->addColumn(tr("知识点列表"));
    list->setRootIsDecorated(true);
    loadKpCfg();
    list->setFocus();
    qDebug("class CSTKpListWindow: initUI() Out");
}

void CSTKpListWindow::loadKpCfg()
{
    qDebug("class CSTKpListWindow: loadKpCfg() In");
    if (!st_gs_loadZip(zip.latin1())) {
        qDebug("read zip file failed!");
        return;
    }
    int offset = 0, size = 0;
    QString file(KP_FILE_EXT);
    if (st_gs_zipFileList->search_file(file.latin1(), &offset, &size) != 0) {
        QString old(KP_FILE);
        if (st_gs_zipFileList->search_file(old.latin1(), &offset, &size) != 0)
            return;
    }
    FILE *f = fopen(zip.latin1(), "rb");
    if (f) {
        if (fseek(f, offset, SEEK_SET) == 0) {
            char *buf = new char[size + 1];
            int n = fread(buf, 1, size, f);
            if (n > 0) {
                buf[n] = 0;
                buildTree(buf, n);
            }
            delete[] buf;
        }
        fclose(f);
    } else
        qDebug("open file %s failed", zip.latin1());
    qDebug("class CSTKpListWindow: loadKpCfg() Out");
}

void CSTKpListWindow::buildTree(const char *text, int size)
{
    qDebug("class CSTKpListWindow: buildTree( const char * , int ) In");
    QDomDocument doc;
    if (!doc.setContent(QTextCodec::codecForName("GBK")->toUnicode(text, size))) {
        CSTMsgWindow w(tr("解析知识点结构出错"), 2000);
        w.exec();
        return;
    }
    QDomElement root = doc.documentElement();
    if (root.tagName() == "root") {
        QListViewItem *lastSubject = NULL;
        QDomNode subject;
        for (subject = root.firstChild(); !subject.isNull(); subject = subject.nextSibling()) {
            if (subject.toElement().tagName() == "subject") {
                QDomElement e = subject.toElement();
                CSTSubject data;
                data.id = e.attribute("subjectid", QString::null);
                data.code = e.attribute("code", QString::null);
                data.name = e.attribute("name", QString::null);
                CSTSubjectItem *subjectItem = new CSTSubjectItem(list, lastSubject, data);
                QDomNode grade;
                QListViewItem *lastGrade = NULL;
                for (grade = subject.firstChild(), lastSubject = subjectItem; !grade.isNull(); grade = grade.nextSibling()) {
                    if (grade.toElement().tagName() == "grade") {
                        QDomElement e = grade.toElement();
                        CSTGrade data;
                        data.id = e.attribute("gradeid", QString::null);
                        data.code = e.attribute("code", QString::null);
                        data.name = e.attribute("name", QString::null);
                        CSTGradeItem *gradeItem = new CSTGradeItem(subjectItem, lastGrade, data);
                        QDomNode point;
                        QListViewItem *lastKp = NULL;
                        for (point = grade.firstChild(), lastGrade = gradeItem; !point.isNull(); point = point.nextSibling()) {
                            if (point.toElement().tagName() == "kp") {
                                QDomElement e = point.toElement();
                                tagKp data;
                                data.kpid = e.attribute("kpid", QString::null);
                                data.name = e.attribute("name", QString::null);
                                data.film = e.attribute("fs", QString::null);
                                data.desc = QString::null;
                                data.background = QString::null;
                                data.sample = QString::null;
                                data.parent = NULL;
                                CSTKpItem *kpItem = new CSTKpItem(gradeItem, lastKp, data);
                                QDomNode k;
                                for (k = point.firstChild(), lastKp = kpItem; !k.isNull(); k = k.nextSibling()) {
                                    if (k.toElement().tagName() == "kp_desc") {
                                        QDomElement t = k.toElement();
                                        kpItem->kp.desc = t.text();
                                    } else if (k.toElement().tagName() == "background") {
                                        QDomElement t = k.toElement();
                                        kpItem->kp.background = t.text();
                                    } else if (k.toElement().tagName() == "sample_question") {
                                        QDomElement t = k.toElement();
                                        kpItem->kp.sample = t.text();
                                    } else if (k.toElement().tagName() == "kp") {
                                        // the points below; they stand at the end
                                        QListViewItem *lastSub = NULL;
                                        while (!k.isNull()) {
                                            QDomElement e = k.toElement();
                                            tagKp data;
                                            data.kpid = e.attribute("kpid", QString::null);
                                            data.name = e.attribute("name", QString::null);
                                            data.film = e.attribute("fs", QString::null);
                                            data.desc = QString::null;
                                            data.background = QString::null;
                                            data.sample = QString::null;
                                            data.parent = &kpItem->kp;
                                            CSTKpItem *subItem = new CSTKpItem(kpItem, lastSub, data);
                                            QDomNode n;
                                            for (n = k.firstChild(), lastSub = subItem; !n.isNull(); n = n.nextSibling()) {
                                                if (n.toElement().tagName() == "kp_desc") {
                                                    QDomElement t = n.toElement();
                                                    subItem->kp.desc = t.text();
                                                } else if (n.toElement().tagName() == "background") {
                                                    QDomElement t = n.toElement();
                                                    subItem->kp.background = t.text();
                                                } else if (n.toElement().tagName() == "sample_question") {
                                                    QDomElement t = n.toElement();
                                                    subItem->kp.sample = t.text();
                                                } else
                                                    qDebug(n.toElement().tagName().latin1());
                                            }
                                            k = k.nextSibling();
                                        }
                                    } else
                                        qDebug(k.toElement().tagName().latin1());
                                }
                            }
                        }
                    }
                }
            }
        }
        if (list->firstChild())
            list->firstChild()->setOpen(true);
    } else {
        CSTMsgWindow w(tr("解析知识点结构出错"), 2000);
        w.exec();
        return;
    }
    qDebug("class CSTKpListWindow: buildTree( const char * , int ) Out");
}

void CSTKpListWindow::slot_selected(QListViewItem *item)
{
    qDebug("class CSTKpListWindow: slot_selected(QListViewItem *) In");
    if (item && item->childCount() == 0) {
        if (((CSTListViewItem *)item)->type() == "CSTKpItem") {
            CSTKpViewWindow w(zip, &((CSTKpItem *)item)->kp, this, "libtutorship_kpviewwindow");
            w.showMaximized();
            w.exec();
        }
    }
    qDebug("class CSTKpListWindow: slot_selected(QListViewItem *) Out");
}

QString CSTKpListWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        return tr("查找");
    default:
        return NMTitleButtonsInterface::GetButtonTip(b);
    }
}

QImage CSTKpListWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    switch (b) {
    case TITLE_BUTTON:
        if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData("QUERY_CLK.png"));
        else
            return QImage(nk2_qembed_findData("QUERY_NOR.png"));
    default:
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    }
}

void CSTKpListWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        slot_search();
        break;
    default:
        break;
    }
}

void CSTKpListWindow::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
}

void CSTKpListWindow::timerEvent(QTimerEvent *)
{
    killTimers();
}

void CSTKpListWindow::slot_search()
{
    QList<tagKp> kps;
    kps.setAutoDelete(false);
    QListViewItem *subject = list->firstChild();
    while (subject) {
        QListViewItem *grade = subject->firstChild();
        while (grade) {
            QListViewItem *point = grade->firstChild();
            while (point) {
                if (point->childCount() > 0) {
                    QListViewItem *sub = point->firstChild();
                    while (sub) {
                        insertKp(&((CSTKpItem *)sub)->kp, &kps);
                        sub = sub->nextSibling();
                    }
                    point = point->nextSibling();
                    continue;
                }
                insertKp(&((CSTKpItem *)point)->kp, &kps);
                point = point->nextSibling();
            }
            grade = grade->nextSibling();
        }
        subject = subject->nextSibling();
    }
    CSTKpSearchWindow w(&kps, this, "libtutorship_kpsearchwindow");
    w.showMaximized();
    w.exec();
    if (w.kp) {
        CSTKpViewWindow v(zip, w.kp, this, "libtutorship_kpviewwindow");
        v.showMaximized();
        v.exec();
    }
}

CSTSubjectItem::CSTSubjectItem(QListView *parent, QListViewItem *after, CSTSubject &s)
    : CSTListViewItem(parent, after, "CSTSubjectItem")
{
    subject.id = s.id;
    subject.code = s.code;
    subject.name = s.name;
    setText(0, subject.name);
}

CSTSubjectItem::CSTSubjectItem(QListViewItem *parent, QListViewItem *after, CSTSubject &s)
    : CSTListViewItem(parent, after, "CSTSubjectItem")
{
    subject.id = s.id;
    subject.code = s.code;
    subject.name = s.name;
    setText(0, subject.name);
}

CSTGradeItem::CSTGradeItem(QListViewItem *parent, QListViewItem *after, CSTGrade &g)
    : CSTListViewItem(parent, after, "CSTGradeItem")
{
    grade.id = g.id;
    grade.code = g.code;
    grade.name = g.name;
    setText(0, grade.name);
}

CSTKpItem::CSTKpItem(QListView *parent, QListViewItem *after, tagKp &k)
    : CSTListViewItem(parent, after, "CSTKpItem")
{
    kp.kpid = k.kpid;
    kp.name = k.name;
    kp.film = k.film;
    kp.desc = k.desc;
    kp.sample = k.sample;
    kp.background = k.background;
    setText(0, kp.name);
}

CSTKpItem::CSTKpItem(QListViewItem *parent, QListViewItem *after, tagKp &k)
    : CSTListViewItem(parent, after, "CSTKpItem")
{
    kp.kpid = k.kpid;
    kp.name = k.name;
    kp.film = k.film;
    kp.desc = k.desc;
    kp.sample = k.sample;
    kp.background = k.background;
    kp.parent = k.parent;
    setText(0, kp.name);
}

void insertKp(const tagKp *kp, QList<tagKp> *list)
{
    if (list->count() == 0) {
        list->append(kp);
        return;
    }
    int n = list->count();
    if (kp->name.compare(list->at(0)->name) <= 0) {
        list->insert(0, kp);
        return;
    }
    if (kp->name.compare(list->at(n - 1)->name) >= 0) {
        list->append(kp);
        return;
    }
    int high = n - 1;
    int low = 0;
    int mid = -1;
    while (low < high) {
        mid = (low + high) / 2;
        int r = kp->name.compare(list->at(mid)->name);
        if (r == 0)
            break;
        else if (r < 0)
            high = mid;
        else {
            mid++;
            low = mid;
        }
    }
    if (mid != -1)
        list->insert(mid, kp);
    else
        qDebug("error sort");
}
