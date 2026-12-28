// desktopsearch (np1501): the small dialogs. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <qdatetime.h>
#include <qfileinfo.h>
#include <qfontmetrics.h>
#include <qregexp.h>
#include <qstringlist.h>
#include <SearchEngine.h>
#include <nsldsearch.h>
#include "dscluedlg.h"
#include "dscharactorbtn.h"

extern QString g_PicPath;
extern int FULLPERCENT;

DSClueDlg::DSClueDlg(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    m_label = new QLabel("", this);
    m_label->setFont(QFont("noah", 12));
    m_label->setAlignment(AlignCenter);
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(QPixmap(g_PicPath + "Infoback.png"));
    m_layout = new QHBoxLayout(this, 0, 0);
    m_layout->addWidget(m_label);
    m_layout->setResizeMode(QLayout::FreeResize);
    QPalette pal = m_label->palette();
    pal.setColor(QColorGroup::Foreground, white);
    m_label->setPalette(pal);
}

DSClueDlg::~DSClueDlg()
{
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
    if (m_label) {
        delete m_label;
        m_label = 0;
    }
}

void DSClueDlg::setBackgroundPixmap(const QPixmap &pix)
{
    QWidget::setBackgroundPixmap(pix);
    m_label->setBackgroundPixmap(pix);
}

void DSClueDlg::setText(const QString &text)
{
    m_label->setText(text);
}

DSCreatIndex::DSCreatIndex(int percent, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    setBackgroundMode(PaletteBase);
    if (percent < 0)
        percent = 0;
    m_percent = percent;
    m_timer = new QTimer(this);
    m_timer->start(1000);
    m_text = new QLabel(tr("creating index lib  complete:"), this);
    m_text->setBackgroundMode(PaletteBase);
    m_text->setFixedHeight(20);
    m_number = new QLabel(QString::number(m_percent) + "%", this);
    m_number->setFixedSize(45, 20);
    m_cancel = new DSCharactorBtn(DS_BTN_LINK, tr("Cancel"), this);
    m_cancel->setFixedSize(45, 20);
    m_layout = new QHBoxLayout(this, 5, 0);
    m_layout->addWidget(m_text);
    m_layout->addWidget(m_number);
    m_layout->addWidget(m_cancel);
    m_layout->setResizeMode(QLayout::FreeResize);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(freshIndex()));
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(reject()));
}

DSCreatIndex::~DSCreatIndex()
{
    m_timer->stop();
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
    if (m_cancel) {
        delete m_cancel;
        m_cancel = 0;
    }
    if (m_text) {
        delete m_text;
        m_text = 0;
    }
}

void DSCreatIndex::freshIndex()
{
    int state = getIndexThreadState();
    NSLD_IndexStatus status;
    if (NSLD_Search_IndexStatus(&status))
        puts("DSCreatIndex::freshIndex()-------NSLD_Search_IndexStatus error state");
    m_percent = status.percent;
    if (state == NSLD_THREAD_RUN && m_percent != FULLPERCENT)
        m_number->setText(QString::number(m_percent) + "%");
    else {
        m_text->setText(tr("creat index complete"));
        m_number->setText("100%");
        QTimer::singleShot(1500, this, SLOT(accept()));
    }
}

DSResultProperty::DSResultProperty(QString &file, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    m_file = file;
    setFixedSize(226, 101);
    m_label = new QLabel(tr("get property info..."), this);
    m_label->setFont(QFont("noah", 12));
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(QPixmap(g_PicPath + "infobackimage.png"));
    m_layout = new QHBoxLayout(this, 0, 0);
    m_layout->addWidget(m_label);
    m_layout->setResizeMode(QLayout::FreeResize);
    QTimer::singleShot(0, this, SLOT(initPropertyStr()));
    QPalette pal = m_label->palette();
    pal.setColor(QColorGroup::Foreground, white);
    m_label->setPalette(pal);
}

DSResultProperty::~DSResultProperty()
{
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
    if (m_label) {
        delete m_label;
        m_label = 0;
    }
}

void DSResultProperty::initPropertyStr()
{
    QString file = m_file;
    QString text;
    QFileInfo fi(file);
    if (!fi.exists())
        puts("this file is not exist");

    QString name = fi.fileName();
    name = " " + tr("filename: ") + name;
    decString(width(), name);
    text += name + "\n";

    QString path = fi.dirPath();
    path.replace(QRegExp("/mnt/UsrDisk"), tr("/mnt/UsrDisk"));
    path.replace(QRegExp("/mnt/mmc"), tr("/mnt/mmc"));
    path = " " + tr("filepath: ") + path;
    decString(width(), path);
    text += path + "\n";

    QString size = QString::number(fi.size() / 1024 + (fi.size() % 1024 ? 1 : 0));
    text += " " + tr("filesize: ") + size + "k\n";

    QDateTime dt = fi.lastModified();
    QString time = QString::number(dt.date().year()) + "-" + ("00" + QString::number(dt.date().month())).right(2) + "-"
                   + ("00" + QString::number(dt.date().day())).right(2) + "  "
                   + ("00" + QString::number(dt.time().hour())).right(2) + ":"
                   + ("00" + QString::number(dt.time().minute())).right(2) + ":"
                   + ("00" + QString::number(dt.time().second())).right(2);
    text += " " + tr("filetime: ") + time + "\n";
    text += " " + tr("type: ") + getType();
    m_label->setText(text);
    QTimer::singleShot(2000, this, SLOT(accept()));
}

// Cuts a text that is too wide for a line.
void DSResultProperty::decString(int width, QString &s)
{
    QFontMetrics fm(m_label->font());
    int i;
    for (i = 0; i < s.length(); i++) {
        if (fm.width(s.left(i)) > width - 20)
            break;
    }
    if (i != s.length())
        s = s.left(i) + "...";
}

// The type that the file belongs to.
QString DSResultProperty::getType()
{
    QStringList types;
    NSLD_Search_classType(types);
    QStringList::Iterator it;
    for (it = types.begin(); it != types.end(); ++it) {
        QStringList files;
        NSLD_Search_classFileList(*it, files);
        if (files.find(m_file) != files.end())
            break;
    }
    if (it == types.end())
        return tr("alltype");
    printf("type is %s\n", (const char *)(*it).local8Bit());
    return *it;
}
