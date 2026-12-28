#include <stdio.h>
#include <stdlib.h>
#include <qaccel.h>
#include <qapplication.h>
#include <qdatetime.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qmime.h>
#include <qpainter.h>
#include <qpushbutton.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtextstream.h>

#include "pssourceinfo.h"
#include "ctextedit.h"
#include "nk2messagebox.h"
#include "nk2tabbar.h"
#include "programsalon.h"

int parseRubric(QString &name, tagRubric &rubric);
QString converRichText(QString &rich);
QString string2img(QString src, QString dir, int flag);

PSSourceInfo::PSSourceInfo(QString &path, bool ide, QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    m_path = path;
    m_ide = ide;
    if (!parseRubric(m_path, m_rubric))
        printf("[%s:%d]Error: paseRubric failed\n", "pssourceinfo.cpp", 201);
    initUI();
}

PSSourceInfo::~PSSourceInfo()
{
}

void PSSourceInfo::procSelectTab(int index)
{
    QString text("");
    switch (index) {
    case 0:
        text = m_rubric.question;
        break;
    case 1:
        text = m_rubric.answer;
        break;
    case 2:
        text = m_rubric.analysis;
        break;
    }
    text = converRichText(text);
    m_text->setText(text);
}

// The text view has no <sub> and <sup>: such a text becomes a picture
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
        QString img = string2img(content, TEMP_DIR, 0);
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
        QString img = string2img(content, TEMP_DIR, 1);
        s.replace(open2, (close - open2) + QString("</sup>").length(), img);
        open2 = s.find(QRegExp(QString("<sup>"), TRUE, FALSE), open2 + img.length());
    }

    return s;
}

// Draws a text into a PNG file in dir (flag 0: low, 1: high) and returns the <img> tag for it
QString string2img(QString src, QString dir, int flag)
{
    QString s = src;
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
#ifdef NOAH_HOST_PORT
        static int number;              // vendor: a product too large for its type
        path = dir + QString::number(++number) + ".png";
#else
        path = dir + name + "-"
             + QString::number((unsigned long)(rand() * 1000000000), 10)
             + ".png";
#endif
    } while (QFile::exists(path) && QFileInfo(path).isFile());

    pm.save(path, "PNG");
    QString r("<img src = \"");
    r = r + path + "\" />";
    return r;
}

int parseRubric(QString &name, tagRubric &rubric)
{
    QString path = name;
    if (path.right(1) != "/")
        path = path + "/";
    int i = path.findRev('/', -2);
    if (i == -1)
        return 0;
    rubric.path = path;
    rubric.title = path.mid(i + 1, path.length() - i - 2);

    QString file;
    file = path + QTextCodec::codecForName("GBK")->toUnicode("题干.txt");
    if (QFile::exists(file)) {
        QFile f(file);
        if (f.open(IO_ReadOnly)) {
            QTextStream ts(&f);
            rubric.question = ts.read();
            f.close();
        }
    }
    file = path + QTextCodec::codecForName("GBK")->toUnicode("答案.txt");
    if (QFile::exists(file)) {
        QFile f(file);
        if (f.open(IO_ReadOnly)) {
            QTextStream ts(&f);
            rubric.answer = ts.read();
            f.close();
        }
    }
    file = path + QTextCodec::codecForName("GBK")->toUnicode("解析.txt");
    if (QFile::exists(file)) {
        QFile f(file);
        if (f.open(IO_ReadOnly)) {
            QTextStream ts(&f);
            rubric.analysis = ts.read();
            f.close();
        }
    }
    return 1;
}

void PSSourceInfo::procEnterIDE()
{
    QString file = m_rubric.path;
    if (file.right(1) != "/")
        file = file + "/" + m_rubric.title + gs_projectExt;
    else
        file = file + m_rubric.title + gs_projectExt;
    if (QFile::exists(file))
        execIDE(QTextCodec::codecForName("GBK")->fromUnicode(file), 0);
    else
        NK2MessageBox::warning(this, "", tr("工程文件不存在"));
}

void PSSourceInfo::initUI()
{
    setBackgroundPixmap(QPixmap());
#ifdef NOAH_HOST_RESIZE
    resize(320, 214);
#else
    setFixedSize(320, 214);
    move(0, 0);
#endif
    if (m_rubric.title != "")
        setCaption(m_rubric.title);
    else
        setCaption(tr("源码信息"));

    QAccel *accel = new QAccel(this);
    m_tabBar = new NK2TabBar(true, true, this);
    m_tabBar->setMaxShow(3);
    m_tabBar->setSpaccing(32);
    m_tabBar->setRightShow(false);
    m_tabBar->setDownShow(false);
    m_tabBar->setFixedSize(320, 30);
    m_tabBar->move(0, 5);
    connect(m_tabBar, SIGNAL(selected(int)), this, SLOT(procSelectTab(int)));
    int id = accel->insertItem(Key_Left);
    accel->connectItem(id, m_tabBar, SLOT(leftbtnClicked()));
    id = accel->insertItem(Key_Right);
    accel->connectItem(id, m_tabBar, SLOT(rightbtnClicked()));

    m_text = new CTextEdit(this);
    if (m_ide) {
#ifdef NOAH_HOST_RESIZE
        m_text->resize(300, 145);
#else
        m_text->setFixedSize(300, 145);
#endif
        QPushButton *enter = new QPushButton(tr("进入IDE"), this);
        enter->setFixedSize(70, 24);
        enter->move(125, 183);
        connect(enter, SIGNAL(clicked()), this, SLOT(procEnterIDE()));
        id = accel->insertItem(Key_Enter);
        accel->connectItem(id, this, SLOT(procEnterIDE()));
    } else {
#ifdef NOAH_HOST_RESIZE
        m_text->resize(300, 170);
#else
        m_text->setFixedSize(300, 170);
#endif
    }
    m_text->move(10, 35);
    m_text->setTextFormat(RichText);
    QMimeSourceFactory *factory = m_text->mimeSourceFactory();
    factory->addFilePath(m_path);
    m_text->setMimeSourceFactory(factory);
    m_text->setFocus();
    initTabBar();
}

void PSSourceInfo::initTabBar()
{
    QString text;
    text = tr("查看原题");
    m_tabBar->appendItem(text);
    text = tr("参考结果");
    m_tabBar->appendItem(text);
    text = tr("查看解析");
    m_tabBar->appendItem(text);
}

void PSSourceInfo::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    if (m_tabBar && m_tabBar->count() != 0)
        m_tabBar->setCurrentItem(0);
}
