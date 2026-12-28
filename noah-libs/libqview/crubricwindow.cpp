// CRubricWindow: shows a question; reads it from the pack (libqview.so).
#ifdef __mips__
#define RANDOM_PART rand() * 1000000000     // vendor: overflows
#else
#define RANDOM_PART rand()
#endif
#include "crubricwindow.h"

#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <global.h>
#include <qaccel.h>
#include <qapplication.h>
#include <qdir.h>
#include <qdom.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qhbox.h>
#include <qlayout.h>
#include <qlist.h>
#include <qpainter.h>
#include <qpeapplication.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qvbox.h>

#include "../../noah-apps/nk2public/src/tqcrypt.h"
#include "../libAskEdit/extaskedit.h"
#include "../libprecise/readzip.h"
#include "canswerwindow.h"
#include "ccuewindow.h"
#include "cdetailwindow.h"
#include "ckinrubricwindow.h"
#include "cmsgwindow.h"
#include "coptionwindow.h"
#include "cparsewindow.h"
#include "cplayerwindow.h"
#include "cshowfilewindow.h"
#include "csolutionwindow.h"
#include "ctextedit.h"
#include "qview.h"
#include "vmqdate.h"
#include "vmqskinbutton.h"

#ifdef NOAH_HOST_PORT
#define QV_TMP qvTmp()           // this process's own
#else
#define QV_TMP "/tmp/qview/"
#endif

#define TITLE_ZOOM  ((WindowDecorationInterface::Button)4)

static const char DATA_FILE[] = "topic.math/data";
static const char KPID_FILE[] = "topic.math/sort_kpid.index";

QString CRubricWindow::getPhotoPath(QString &zip, QString &name)
{
    QString path = QString(QV_TMP) + name.right(name.length() - name.findRev('/') - 1);
    if (!gs_loadZip(zip.latin1()) || !gs_zipFileList) {
        CMsgWindow w(tr("读取试题包中文件失败"), 2000);
        w.exec();
        return path;
    }
    int offset = 0, size = 0;
    if (gs_zipFileList->search_file(name.latin1(), &offset, &size) != 0) {
        CMsgWindow w(tr("资源包中未发现文件:\n  %1").arg(name), 2000);
        w.exec();
        return path;
    }
    FILE *f = fopen(zip.latin1(), "rb");
    if (f) {
        if (fseek(f, offset, SEEK_SET) == 0) {
            char *buf = new char[size + 1];
            int n = fread(buf, 1, size, f);
            buf[size] = 0;
            if (n > 0) {
                FILE *out = fopen(path.latin1(), "wb");
                if (out) {
                    fwrite(buf, 1, n, out);
                    fclose(out);
                }
            }
            delete[] buf;
        }
        fclose(f);
    }
    return path;
}

void CRubricWindow::clearTempDir(QString path)
{
#ifdef NOAH_HOST_PORT
    noahRemoveAll(path);
    return;
#endif
    QDir dir(path, QString::null, QDir::IgnoreCase, QDir::All);
    if (dir.exists()) {
        QStringList list = dir.entryList(QDir::Files);
        for (QStringList::Iterator it = list.begin(); it != list.end(); ++it)
            QFile::remove(path + *it);
    }
}

CRubricWindow::CRubricWindow(int n, QWidget *parent, const char *name)
    : VMQDialog(parent, name)
{
    number = n;
    clearWFlags(WStyle_Minimize);
    rubric = NULL;
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    resize(320, 240);
    initUI();
    Global::hideInputMethod();
    connect(this, SIGNAL(signal_reloadData()), this, SLOT(slot_reloadData()));
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
}

CRubricWindow::~CRubricWindow()
{
}

bool CRubricWindow::verifypwd(QWidget *parent)
{
    static bool ok = false;
    if (!ok) {
        void *lib = dlopen("libpassword.so", RTLD_LAZY);
        if (lib) {
            typedef bool (*JudgePassword)(int, QWidget *);
            JudgePassword judge = (JudgePassword)dlsym(lib, "judgePassword");
            if (judge) {
                ok = judge(2, parent);
            } else {
                qDebug("WARNING: load judgePassword from libpassword.so failed");
                ok = true;
            }
            dlclose(lib);
        } else {
            qDebug("WARNING: load libpassword.so failed");
            ok = true;
        }
    }
    return ok;
}

void CRubricWindow::initUI()
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    SetCustomButtons(1);
    QVBox *box = new QVBox(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(box);
    QVBox *top = new QVBox(box);
    view = new CTextEdit(top);
    QVBox *bottom = new QVBox(box);
    buttonBar = new QHBox(bottom);
    buttonBar->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));
    buttonBar->setFixedHeight(26);

    QPixmap normal(nk2_qembed_findData("STUDY_BTN_NOR.png"));
    QPixmap pressed(nk2_qembed_findData("STUDY_BTN_CLK.png"));
    QPixmap disabled(nk2_qembed_findData("STUDY_BTN_GRY.png"));
    btnOption = new VMQSkinButton(tr("学 习"), buttonBar, normal, pressed, disabled);
    btnOption->setFixedSize(46, 25);
    connect(btnOption, SIGNAL(clicked()), this, SLOT(slot_option()));

    normal = QPixmap(nk2_qembed_findData("SOLUTION_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("SOLUTION_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("SOLUTION_BTN_GRY.png"));
    btnSolution = new VMQSkinButton(tr("答 案"), buttonBar, normal, pressed, disabled);
    btnSolution->setFixedSize(46, 25);
    connect(btnSolution, SIGNAL(clicked()), this, SLOT(slot_solution()));

    normal = QPixmap(nk2_qembed_findData("ANSWER_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("ANSWER_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("ANSWER_BTN_GRY.png"));
    btnAnswer = new VMQSkinButton(tr("答 题"), buttonBar, normal, pressed, disabled);
    btnAnswer->setFixedSize(46, 25);
    connect(btnAnswer, SIGNAL(clicked()), this, SLOT(slot_answer()));

    normal = QPixmap(nk2_qembed_findData("PARSE_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("PARSE_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("PARSE_BTN_GRY.png"));
    btnDetail = new VMQSkinButton(tr("解 析"), buttonBar, normal, pressed, disabled);
    btnDetail->setFixedSize(46, 25);
    connect(btnDetail, SIGNAL(clicked()), this, SLOT(slot_detail()));

    normal = QPixmap(nk2_qembed_findData("KIN_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("KIN_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("KIN_BTN_GRY.png"));
    btnKin = new VMQSkinButton(tr("同类试题"), buttonBar, normal, pressed, disabled);
    btnKin->setFixedSize(73, 25);
    connect(btnKin, SIGNAL(clicked()), this, SLOT(slot_kinrubric()));
}

void CRubricWindow::showButtonBar()
{
    if (rubric->id == QString::null)
        buttonBar->hide();
    else
        buttonBar->show();
}

void CRubricWindow::loadContent(QString &text)
{
    QString s = converRichText(text, rubric->file);
    QFont f(view->font());
    f.setPointSize(gs_nFontSize);
    view->setFont(f);
    view->setTextFormat(RichText);
    view->setText(s);
    view->setFocus();
}

void CRubricWindow::slot_reloadData()
{
    QFont f(view->font());
    f.setPointSize(gs_nFontSize);
    view->setFont(f);
    view->setTextFormat(RichText);
    view->setText(view->text());
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
}

void CRubricWindow::slot_zoomout()
{
    gs_nFontSize = 12;
    emit signal_reloadData();
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
}

void CRubricWindow::slot_piror()
{
}

void CRubricWindow::slot_next()
{
}

void CRubricWindow::slot_option()
{
    if (qv_g_QuoterType == 0) {
        int r = CRegister::package_register(gs_zipFileList, true, false, this);
        if (r != 0 && r != 4)
            return;
    }
    if (rubric) {
        COptionWindow w(rubric, this, "libqview_optionwindow");
        w.showMaximized();
        w.exec();
    }
}

void CRubricWindow::showButtons()
{
    buttonBar->show();
    btnOption->show();
    btnSolution->hide();
    btnAnswer->hide();
    btnDetail->hide();
    btnKin->hide();
    if (rubric) {
        if (!(rubric->answer == QString::null) && !(rubric->answer == "")) {
            if (rubric->answerType == 1)
                btnAnswer->show();
            else
                btnSolution->show();
        }
        if ((rubric->detailType == 1 || rubric->detailType == 2) && rubric->detail != QString::null
            && rubric->detail != "")
            btnDetail->show();
        else if (rubric->answerType != 1 && rubric->answerType != 2 && rubric->answerType != 3) {
            rubric->detail = QString::null;
            btnDetail->show();
        }
        if (!(rubric->points[0].kpid == QString::null) && !(rubric->points[0].kpid == ""))
            btnKin->show();
    }
}

void CRubricWindow::slot_cue()
{
    if (qv_g_QuoterType == 0) {
        int r = CRegister::package_register(gs_zipFileList, true, false, this);
        if (r != 0 && r != 4)
            return;
    }
    if (rubric->cueType == 1)
        openFileInZip(rubric->file, rubric->cue, tr("提示"), this);
    else {
        CCueWindow w(rubric, number, this, "cuewindow");
        w.showMaximized();
        w.exec();
    }
}

void CRubricWindow::slot_solution()
{
    if (qv_g_QuoterType == 0) {
        int r = CRegister::package_register(gs_zipFileList, true, false, this);
        if (r != 0 && r != 4)
            return;
    }
    if (verifypwd(this)) {
        CSolutionWindow w(rubric, number, this, "libqview_solutionwindow");
        w.showMaximized();
        w.exec();
    }
}

void CRubricWindow::slot_answer()
{
    if (qv_g_QuoterType == 0) {
        int r = CRegister::package_register(gs_zipFileList, true, false, this);
        if (r != 0 && r != 4)
            return;
    }
    CAnswerWindow w(rubric, number, this, "libqview_answerwindow");
    w.show();
    w.exec();
    slot_reloadData();
}

void CRubricWindow::slot_parse()
{
    if (qv_g_QuoterType == 0) {
        int r = CRegister::package_register(gs_zipFileList, true, false, this);
        if (r != 0 && r != 4)
            return;
    }
    if (rubric->parseType == 1)
        openFileInZip(rubric->file, rubric->parse, tr("错误解析"), this);
    else {
        CParseWindow w(rubric, number, this, "parsewindow");
        w.showMaximized();
        w.exec();
        slot_reloadData();
    }
}

void CRubricWindow::slot_detail()
{
    if (qv_g_QuoterType == 0) {
        int r = CRegister::package_register(gs_zipFileList, true, false, this);
        if (r != 0 && r != 4)
            return;
    }
    if (rubric->detailType == 1)
        openFileInZip(rubric->file, rubric->detail, tr("解析"), this);
    else {
        CDetailWindow w(rubric, number, this, "libqview_detailwindow");
        w.showMaximized();
        w.exec();
        slot_reloadData();
    }
}

void CRubricWindow::slot_kinrubric()
{
    if (qv_g_QuoterType == 0) {
        int r = CRegister::package_register(gs_zipFileList, true, false, this);
        if (r != 0 && r != 4)
            return;
    }
    QList<CRubricIndex> list;
    list.setAutoDelete(true);
    list.clear();
    if (!gs_loadZip(rubric->file.latin1()) || !gs_zipFileList) {
        CMsgWindow w(tr("读取试题包中文件失败"), 2000);
        w.exec();
        return;
    }
    int indexOffset = 0, indexSize = 0;
    int dataOffset = 0, dataSize = 0;
    if (gs_zipFileList->search_file(KPID_FILE, &indexOffset, &indexSize) != 0) {
        CMsgWindow w(tr("未找到同类试题索引文件"), 2000);
        w.exec();
        return;
    }
    if (gs_zipFileList->search_file(DATA_FILE, &dataOffset, &dataSize) != 0) {
        CMsgWindow w(tr("未找到数据文件"), 2000);
        w.exec();
        return;
    }
    if (!rubric || rubric->points[0].kpid == QString::null) {
        CMsgWindow w(tr("本题无相关同类试题"), 2000);
        w.exec();
        return;
    }
    bool ok;
    int kpid = rubric->points[0].kpid.toInt(&ok);
    if (!ok) {
        CMsgWindow w(tr("本题无相关同类试题"), 2000);
        w.exec();
        return;
    }
    FILE *f = fopen(rubric->file.latin1(), "rb");
    if (f) {
        char *index = new char[indexSize];
        memset(index, 0, indexSize);
        fseek(f, indexOffset, SEEK_SET);
        fread(index, 1, indexSize, f);
        fclose(f);
        // number of points, then for each its number (4 bytes), the number of its questions (1) and the place of their list (4)
        int count = 0;
        memcpy(&count, index, 4);
        int place = 0;
        int low = 0, high = count - 1;
        char *p;
        int n;
        while (low <= high) {
            int mid = (low + high) / 2;
            p = index + mid * 9;
            int value = 0;
            memcpy(&value, p + 4, 4);
            if (kpid == value)
                goto found;
            if (kpid < value)
                high = mid - 1;
            else
                low = mid + 1;
        }
        delete[] index;
        {
            CMsgWindow w(tr("本题无相关同类试题"), 2000);
            w.exec();
        }
        return;
    found:
        n = (unsigned char)p[8];
        memcpy(&place, p + 9, 4);
        for (int i = 0; i < n; i++) {
            int offset = 0, size = 0;
            memcpy(&offset, index + (i * 8 + place), 4);
            memcpy(&size, index + (i * 8 + place) + 4, 4);
            if (rubric->offset != dataOffset + offset || rubric->size != size)
                list.append(new CRubricIndex(rubric->file, dataOffset + offset, size));
        }
        delete[] index;
    } else {
        CMsgWindow w(tr("打开试题包失败"), 2000);
        w.exec();
        return;
    }
    if (list.count() > 0) {
        CKinRubricWindow w(&list, 0, true, this, "libqview_kinrubricwindow");
        w.showMaximized();
        w.exec();
        slot_reloadData();
    } else {
        CMsgWindow w(tr("试题包中未找到同类试题"), 2000);
        w.exec();
    }
}

void CRubricWindow::slot_return()
{
    close();
}

void CRubricWindow::slot_zoomin()
{
    gs_nFontSize = 16;
    emit signal_reloadData();
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
}

void CRubricWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (b == TITLE_ZOOM) {
        if (gs_nFontSize == 16)
            slot_zoomout();
        else
            slot_zoomin();
    } else
        NMTitleButtonsInterface::ButtonClicked(b);
}

int CRubricWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (b >= TITLE_ZOOM)
        return NMTitleButtonsInterface::GetButtonWidth(b);
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

int CRubricWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    if (b < TITLE_ZOOM)
        return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
    return 2;
}

QString CRubricWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    if (b == TITLE_ZOOM) {
        if (gs_nFontSize == 16)
            return tr("缩小");
        return tr("放大");
    }
    return NMTitleButtonsInterface::GetButtonTip(b);
}

void CRubricWindow::openFileInZip(QString &zip, QString &name, QString title, QWidget *parent)
{
    if (!gs_loadZip(zip.latin1()) || !gs_zipFileList) {
        CMsgWindow w(tr("读取试题包文件失败"), 2000);
        w.exec();
        return;
    }
    int offset = 0, size = 0;
    QString file = name.stripWhiteSpace();
    if (gs_zipFileList->search_file(file.latin1(), &offset, &size) != 0) {
        CMsgWindow w(tr("资源包中未发现文件:\n  %1").arg(name), 2000);
        w.exec();
        return;
    }
    int dot = file.findRev('.');
    QString ext;
    if (dot == -1) {
        CMsgWindow w(tr("未知文件类型：\n  %1!").arg(name), 2000);
        w.exec();
        return;
    }
    ext = file.right(file.length() - dot - 1);
    if (ext == "nwf" || ext == "nwo" || ext == "nwc" || ext == "nwe" || ext == "nwx") {
        CPlayerWindow::play(zip.latin1(), offset, size, parent, "playerwindow");
    } else if (ext == "swf") {
        CMsgWindow w(tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    } else if (ext == "avi") {
        CMsgWindow w(tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    } else if (ext == "3gp") {
        CMsgWindow w(tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    } else if (ext == "mp3") {
        CMsgWindow w(tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    } else if (ext == "txt") {
        CShowFileWindow w(zip, name, title, parent, "showfilewindow");
        w.showMaximized();
        w.exec();
    } else if (ext == "jpeg") {
        CMsgWindow w(tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    } else {
        CMsgWindow w(tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    }
}

void CRubricWindow::parseXML(const char *text, int size, CRubric *rubric)
{
    QDomDocument doc;
    if (!doc.setContent(QTextCodec::codecForName("GBK")->toUnicode(text, size))) {
        CMsgWindow w(tr("解析试题结构出错"), 2000);
        w.exec();
        return;
    }
    QDomElement root = doc.documentElement();
    if (root.tagName() == "q") {
        rubric->id = root.attribute("qid");
        rubric->subject = root.attribute("sub");
        rubric->grade = root.attribute("gr");
        rubric->term = root.attribute("tm");
        rubric->type = root.attribute("tp");
        rubric->answerType = root.attribute("at").toInt();
        rubric->difficulty = root.attribute("dif");
        rubric->importance = root.attribute("imp");
        rubric->time = root.attribute("ti");
        rubric->score = root.attribute("sc");
        QDomNode node;
        for (node = root.firstChild(); !node.isNull(); node = node.nextSibling()) {
            if (node.toElement().tagName() == "qb") {
                rubric->text = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "an") {
                rubric->answer = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "pr") {
                rubric->cueType = node.toElement().attribute("type").toInt();
                rubric->cue = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "desc") {
                rubric->detailType = node.toElement().attribute("type").toInt();
                rubric->detail = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "analyse") {
                rubric->parseType = node.toElement().attribute("type").toInt();
                rubric->parse = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "bls") {
                rubric->bloom = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "kps") {
                QDomElement e = node.toElement();
                QDomNode n = e.firstChild();
                int i = 0;
                while (!n.isNull()) {
                    if (n.toElement().tagName() == "kp") {
                        QDomElement k = n.toElement();
                        rubric->points[i].kpid = k.attribute("kpid");
                        rubric->points[i].name = k.attribute("name");
                        rubric->points[i].film = k.attribute("fs");
                        i++;
                        if (i == KNOWLEDGE_POINTS)
                            break;
                    }
                    n = n.nextSibling();
                }
            } else if (node.toElement().tagName() == "sst") {
                QDomElement e = node.toElement();
                QDomNode n = e.firstChild();
                while (!n.isNull()) {
                    if (n.toElement().tagName() == "item") {
                        QDomElement k = n.toElement();
                        rubric->similar.append(k.attribute("qid"));
                    }
                    n = n.nextSibling();
                }
            } else if (node.toElement().tagName() == "sts") {
                QDomElement e = node.toElement();
                QDomNode n = e.firstChild();
                while (!n.isNull()) {
                    if (n.toElement().tagName() == "st") {
                        QDomElement k = n.toElement();
                        rubric->strategies.append(k.attribute("name"));
                    }
                    n = n.nextSibling();
                }
            } else if (node.toElement().tagName() == "on") {
                rubric->only = node.toElement().text().stripWhiteSpace();
            }
        }
    } else {
        CMsgWindow w(tr("解析试题结构出错"), 2000);
        w.exec();
        return;
    }
}

QImage CRubricWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    switch (b) {
    case TITLE_ZOOM:
        if ((state & 1) && (state & 2)) {
            if (gs_nFontSize == 16)
                return QImage(nk2_qembed_findData("ZOOMOUT_CLK.png"));
            else
                return QImage(nk2_qembed_findData("ZOOMIN_CLK.png"));
        } else {
            if (gs_nFontSize == 16)
                return QImage(nk2_qembed_findData("ZOOMOUT_NOR.png"));
            else
                return QImage(nk2_qembed_findData("ZOOMIN_NOR.png"));
        }
    default:
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    }
}

void CRubricWindow::loadRubric(QString &zip, int offset, int size, CRubric *rubric, bool messages)
{
    rubric->id = QString::null;
    rubric->text = QString::null;
    rubric->answer = QString::null;
    rubric->subject = QString::null;
    rubric->grade = QString::null;
    rubric->term = QString::null;
    rubric->type = QString::null;
    rubric->answerType = 0;
    rubric->bloom = QString::null;
    rubric->difficulty = QString::null;
    rubric->importance = QString::null;
    rubric->time = QString::null;
    rubric->score = QString::null;
    rubric->cueType = 0;
    rubric->cue = QString::null;
    rubric->parseType = 0;
    rubric->parse = QString::null;
    rubric->detailType = 0;
    rubric->detail = QString::null;
    rubric->similar.clear();
    rubric->strategies.clear();
    rubric->only = QString::null;
    for (int i = 0; i < KNOWLEDGE_POINTS; i++) {
        rubric->points[i].kpid = QString::null;
        rubric->points[i].name = QString::null;
        rubric->points[i].film = QString::null;
    }
    if (!QFile::exists(QString::fromLocal8Bit(zip.latin1()))) {
        rubric->text = tr("由于试题包文件已移除或其它原因，无法获得试题详细信息， 显示失败");
        return;
    }
    if (!gs_loadZip(zip.latin1()) || !gs_zipFileList) {
        if (messages) {
            CMsgWindow w(tr("读取试题包文件失败"), 2000);
            w.exec();
        }
        return;
    }
    rubric->file = zip;
    rubric->offset = offset;
    rubric->size = size;
    FILE *f = fopen(zip.latin1(), "rb");
    if (f) {
        if (fseek(f, offset, SEEK_SET) == 0) {
            char *buf = new char[size + 1];
            int n = fread(buf, 1, size, f);
            if (n > 0) {
                buf[n] = 0;
                int dataOffset = 0, dataSize = 0;
                if (gs_zipFileList->search_file(DATA_FILE, &dataOffset, &dataSize) == 0) {
                    if (decrypt_one_tq((unsigned char *)buf, offset - dataOffset, n) == 1) {
                        parseXML(buf, size, rubric);
                    } else if (messages) {
                        CMsgWindow w(tr("数据解密出错"), 2000);
                        w.exec();
                    }
                } else if (messages) {
                    CMsgWindow w(tr("读取试题包data文件失败"), 2000);
                    w.exec();
                }
            }
            delete[] buf;
        }
        fclose(f);
    }
}

// Draws the text into a picture, for sub- (sup 0) or superscript, and gives the tag for it back.
QString string2img(QString text, QString path, int sup)
{
    printf(">>>>>>>>>>>>>>>>>>>>%s<<<<<<<<<<<<<<<<<<<<\n", __FUNCTION__);
    QString s = text;
    s.replace(QRegExp("<br/>"), QString::null);
    s.replace(QRegExp("&nbsp"), QString::null);
    s.replace(QRegExp(";"), QString::null);
    if (s.stripWhiteSpace() == QString::null || s.stripWhiteSpace() == "")
        return QString::null;
    int h = QApplication::fontMetrics().height();
    int w = QApplication::fontMetrics().width(s);
    QPixmap pix(w, h + 4);
    if (!qApp->activeWindow())
        pix.fill(QColor(240, 243, 248));
    else
        pix.fill(qApp->activeWindow()->colorGroup().background());
    QPainter p(&pix);
    QFont f(p.font());
    f.setPointSize(12);
    p.setFont(f);
    if (!qApp->activeWindow())
        p.setPen(QColor(0, 0, 0));
    else
        p.setPen(qApp->activeWindow()->colorGroup().foreground());
    if (sup == 0)
        p.drawText(0, 0, pix.width(), pix.height(), Qt::AlignHCenter | Qt::AlignBottom, s);
    else
        p.drawText(0, 0, pix.width(), pix.height(), Qt::AlignHCenter | Qt::AlignTop, s);
    QString file;
    QString date = VMQDateTime(QDateTime::currentDateTime()).format("yyyyMMDDHHNNSS");
    while (true) {
        // RE: vendor: the product overflows
        file = path + date + "-" + QString::number((ulong)(RANDOM_PART)) + ".png";
        if (!QFile::exists(file) || !QFileInfo(file).isFile())
            break;
    }
    pix.save(file, "PNG");
    QString tag = "<img src = \"";
    tag = tag + file + "\" />";
    return tag;
}

// Gets the pictures out of the pack, and makes pictures of formulas and of sub- and superscripts.
QString CRubricWindow::converRichText(QString &text, QString &zip)
{
    QString s = text;
    int pos = s.find(QRegExp("<img *src= *\" */"), 0);
    while (pos != -1) {
        int from = s.find('/', pos);
        int to = s.find("\"", from + 1);
        if (to == -1)
            break;
        QString name = s.mid(from + 1, to - from - 1);
        qDebug("%s", name.latin1());
        QString path = getPhotoPath(zip, name);
        qDebug("%s", path.latin1());
        s.replace(from, to - from, path);
        pos = s.find(QRegExp("<img *src= *\" */"), pos + path.length());
    }
    pos = s.find(QRegExp("mathml *= *<math>"), 0);
    while (pos != -1) {
        int from = s.find('<', pos);
        int to = s.find("</math>", from + 1);
        if (to == -1)
            break;
        // RE: vendor: the text to take is as long as from the start of "mathml", so it ends inside or after the end tag
#ifdef __mips__
        QString math = s.mid(from, to - pos);
#else
        QString math = s.mid(from, to - from + 7);
#endif
        QString tag = ExtAskEdit::GetImage(math, QV_TMP);
        s.replace(pos, to - pos + QString("</math>").length(), tag);
        pos = s.find(QRegExp("mathml *= *<math>"), pos + tag.length());
    }
    pos = s.find(QRegExp("<sub>"), 0);
    while (pos != -1) {
        int to = s.find("</sub>", pos + 1);
        if (to == -1)
            break;
        QString sub = s.mid(pos + QString("<sub>").length(), to - pos - QString("<sub>").length());
        QString tag = string2img(sub, QV_TMP, 0);
        s.replace(pos, to - pos + QString("</sub>").length(), tag);
        pos = s.find(QRegExp("<sub>"), pos + tag.length());
    }
    pos = s.find(QRegExp("<sup>"), 0);
    while (pos != -1) {
        int to = s.find("</sup>", pos + 1);
        if (to == -1)
            break;
        QString sub = s.mid(pos + QString("<sup>").length(), to - pos - QString("<sup>").length());
        QString tag = string2img(sub, QV_TMP, 1);
        s.replace(pos, to - pos + QString("</sup>").length(), tag);
        pos = s.find(QRegExp("<sup>"), pos + tag.length());
    }
    return s;
}
