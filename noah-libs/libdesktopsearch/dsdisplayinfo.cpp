// libdesktopsearch.so (np1501): name, path, size, time and type of a file. np1501/notes/60-system-programs.md
#include <qlayout.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qfileinfo.h>
#include <qdatetime.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include "dsdisplayinfo.h"
#include "dstypemanager.h"

DSDisplayInfo::DSDisplayInfo(QString &file, QString &type, QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, white);
    setPalette(pal);
    setFixedSize(226, 101);
    setBackgroundPixmap(QPixmap(DS_PICS + "infobackimage.png"));
    init();
    m_file = file;
    m_type = type;
    if (m_file.left(4) == tr("本地磁盘"))
        m_file = m_file.replace(0, 4, tr("/mnt/UsrDisk"));
    else if (m_file.left(3) == tr("存储卡"))
        m_file = m_file.replace(0, 3, tr("/mnt/mmc"));

    QFileInfo fi(m_file);
    m_name = fi.fileName();
    m_path = m_file.left(m_file.length() - m_name.length());
    m_size = fi.size() / 1024;
    int year = fi.lastModified().date().year();
    int month = fi.lastModified().date().month();
    int day = fi.lastModified().date().day();
    QString date = QString::number(year) + "-" + QString::number(month) + "-" + QString::number(day);
    QString time = fi.lastModified().time().toString();
    m_time = date + " " + time;

    QVBoxLayout *lay = new QVBoxLayout(this, 0, 0);
    // vendor: the texts travel as names of fonts
    QFont nameFont(" " + tr("文件名:") + m_name, 12, QFont::Normal);
    nameFont.setPointSize(12);
    QFont pathFont(" " + tr("路径:") + m_path, 12, QFont::Normal);
    pathFont.setPointSize(12);
    QFont sizeFont(" " + tr("文件大小:") + QString::number(m_size) + "KB", 12, QFont::Normal);
    sizeFont.setPointSize(12);
    QFont timeFont(" " + tr("时间:") + m_time, 12, QFont::Normal);
    timeFont.setPointSize(12);
    QFont typeFont(" " + tr("类别:") + m_type, 12, QFont::Normal);
    typeFont.setPointSize(12);

    m_nameLabel = new QLabel(this);
    m_pathLabel = new QLabel(this);
    m_sizeLabel = new QLabel(this);
    m_timeLabel = new QLabel(this);
    m_typeLabel = new QLabel(this);
    m_nameLabel->setFont(nameFont);
    QString s1 = nameFont.family();
    QString t1 = getStr(s1);
    m_nameLabel->setText(t1);
    m_pathLabel->setFont(pathFont);
    QString s2 = pathFont.family();
    if (s2.mid(4, 12) == tr("/mnt/UsrDisk"))
        s2 = s2.replace(4, 12, tr("本地磁盘"));
    else if (s2.mid(4, 8) == tr("/mnt/mmc"))
        s2 = s2.replace(4, 8, tr("存储卡"));
    QString t2 = getStr(s2);
    m_pathLabel->setText(t2);
    m_sizeLabel->setFont(sizeFont);
    QString s3 = sizeFont.family();
    QString t3 = getStr(s3);
    m_sizeLabel->setText(t3);
    m_timeLabel->setFont(timeFont);
    QString s4 = timeFont.family();
    QString t4 = getStr(s4);
    m_timeLabel->setText(t4);
    m_typeLabel->setFont(typeFont);
    QString s5 = typeFont.family();
    QString t5 = getStr(s5);
    m_typeLabel->setText(t5);
    m_nameLabel->setFixedWidth(226);
    m_pathLabel->setFixedWidth(226);
    m_sizeLabel->setFixedWidth(226);
    m_timeLabel->setFixedWidth(226);
    m_typeLabel->setFixedWidth(226);
    m_nameLabel->setBackgroundOrigin(ParentOrigin);
    m_pathLabel->setBackgroundOrigin(ParentOrigin);
    m_sizeLabel->setBackgroundOrigin(ParentOrigin);
    m_timeLabel->setBackgroundOrigin(ParentOrigin);
    m_typeLabel->setBackgroundOrigin(ParentOrigin);
    m_nameLabel->setBackgroundPixmap(*backgroundPixmap());
    m_pathLabel->setBackgroundPixmap(*backgroundPixmap());
    m_sizeLabel->setBackgroundPixmap(*backgroundPixmap());
    m_timeLabel->setBackgroundPixmap(*backgroundPixmap());
    m_typeLabel->setBackgroundPixmap(*backgroundPixmap());
    lay->addStretch(1);
    lay->addWidget(m_nameLabel);
    lay->addWidget(m_pathLabel);
    lay->addWidget(m_sizeLabel);
    lay->addWidget(m_timeLabel);
    lay->addWidget(m_typeLabel);
    lay->addStretch(1);
    m_timer = startTimer(1500);
}

// The text cut to 262 pixels, with "..." if it does not fit
QString DSDisplayInfo::getStr(QString &s)
{
    QString str = s;
    QFont font;
    QFontMetrics fm(font);
    int i;
    for (i = 0; i < (int)str.length(); i++) {
        if (fm.width(str.left(i)) >= 262)
            break;
    }
    if (i != (int)str.length())
        str = str.left(i - 1) + "...";
    return str;
}

DSDisplayInfo::~DSDisplayInfo()
{
}

void DSDisplayInfo::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_timer) {
        killTimers();
        accept();
    } else
        QObject::timerEvent(e);
}

void DSDisplayInfo::init()
{
    m_timer = 0;
    m_nameLabel = 0;
    m_pathLabel = 0;
    m_sizeLabel = 0;
    m_timeLabel = 0;
    m_typeLabel = 0;
    m_file = "";
    m_type = "";
    m_name = "";
    m_path = "";
    m_size = 0;
    m_time = "";
}
