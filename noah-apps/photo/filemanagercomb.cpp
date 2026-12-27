#include <qlabel.h>
#include <qpalette.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include "filemanagerbtn.h"
#include "filemanagercomb.h"

FileManagerComb::FileManagerComb(QWidget *parent)
    : QComboBox(parent)
{
    frame = new QLabel(this);
    frame->setBackgroundMode(PaletteBase);
    frame->installEventFilter(this);
    frame->setFrameStyle(QFrame::Panel | QFrame::Plain);
    frame->setLineWidth(1);
    QPalette pal(frame->palette());
    pal.setColor(QColorGroup::Foreground, QColor(43, 76, 166));
    frame->setPalette(pal);
    text = new QLabel(this);
    text->installEventFilter(this);
    text->setAlignment(AlignLeft);
    if (hasFocus()) {
        QPalette p;
        p.setColor(QColorGroup::Foreground, QColor(255, 255, 255));
        p.setColor(QColorGroup::Background, QColor(115, 173, 239));
        text->setPalette(p);
    } else {
        QPalette p;
        p.setColor(QColorGroup::Foreground, QColor(0, 0, 0));
        p.setColor(QColorGroup::Background, QColor(255, 255, 255));
        text->setPalette(p);
    }
    folder = new FileManagerBtn("np1000/photo/folder", "np1000/photo/folder", QString::null, "", this);
    folder->setFocusPolicy(NoFocus);
    pulldown = new FileManagerBtn("np1000/photo/pulldown", "np1000/photo/pulldown_clk", QString::null, "", this);
    pulldown->setFocusPolicy(NoFocus);
    connect(pulldown, SIGNAL(clicked()), this, SLOT(openDirList()));
}

FileManagerComb::~FileManagerComb()
{
    if (pulldown)
        delete pulldown;
    pulldown = 0;
    folder = 0;
    if (frame)
        delete frame;
    frame = 0;
    if (text)
        delete text;
    text = 0;
}

void FileManagerComb::openDirList()
{
    emit dispDirList(dir);
}

void FileManagerComb::dispText(QString t)
{
    dir = t;
    text->setText(convertDirText(t));
}

// The names of the two disks
QString FileManagerComb::convertDirText(QString text)
{
    QString s = QTextCodec::codecForName("gbk")->toUnicode(text.latin1());
    if (s.find(QRegExp("/")) != 0)
        return s;
    s = s.replace(QRegExp("/mnt/UsrDisk"), QTextCodec::codecForName("gbk")->toUnicode("本地磁盘"));
    s = s.replace(QRegExp("/mnt/mmc"), QTextCodec::codecForName("gbk")->toUnicode("存储卡"));
    return s;
}

void FileManagerComb::resizeEvent(QResizeEvent *)
{
    int w = width();
    int h = height();
    frame->setGeometry(0, 0, w, h);
    text->setGeometry(20, 2, w - 40, h - 4);
    pulldown->setGeometry(w - 18, 2, 16, h - 4);
    folder->setGeometry(2, 2, 16, h - 4);
}
