#include <qpainter.h>     /* QPixmap/QRect — initUI's bg pixmap + geometry */
#include <qregexp.h>      /* QRegExp — searchDir's newline strip */
#include <qlayout.h>      /* QVBoxLayout — the +176 layout holder (8at) */
#include <stdlib.h>
#include <qpixmap.h>
#include <qdir.h>
#include <qtimer.h>
#include <qbitmap.h>
#include <qvaluelist.h>   /* QValueList<QString> — the +188 dir queue */
#include <qobjectlist.h>
#include <qtextstream.h>
#include "nk2searchfiledialog.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahpage.h>
#endif
#include <stdio.h>        /* puts — the vendor debug print in stop() */
#include <qapplication.h> /* QApplication::processEvents — updateInfo */
#include "psstudymainwnd.h"     // not needed; with it the compiler makes the same code as the vendor's
#include <qpalette.h>     /* QPalette — initUI's white-Foreground (8at) */
#include <qpe/qpeapplication.h> /* QPEApplication::setInputMethodHint (8at) */
#include <qiconset.h>
#include "nk2pub.h"
#include <qtextcodec.h>
#include <qlabel.h>
#include "pscbrowser.h"         // not needed; with it the compiler makes the same code as the vendor's
#include <qevent.h>       /* QShowEvent/QCloseEvent/QKeyEvent/QTimerEvent */
#include <qmessagebox.h>

static QRect   s_nk2Rect( 57, 67, 205, 79 );

NK2SearchFileDialog::NK2SearchFileDialog(QWidget* parent, const char* name)
    : QDialog(parent, name, TRUE, 0x10), m_shown184("")
{
    m_list188.clear();
    m_timer196 = 0;
    m_timer200 = 0;
    m_state204 = 0;
    initUI();
}

NK2SearchFileDialog::~NK2SearchFileDialog()
{

    /* vendor: the null store sits inside the non-null test */
    if (m_label168) {
        delete m_label168;
        m_label168 = 0;
    }
    if (m_label172) {
        delete m_label172;
        m_label172 = 0;
    }
    if (m_layout176) {
        delete m_layout176;
        m_layout176 = 0;
    }
}

void NK2SearchFileDialog::start(const QStringList& paths, const QString& ext)
{

    m_list188 = paths;
    m_ext192 = ext;
    m_timer196 = startTimer(60);
    m_timer200 = startTimer(100);
}

void NK2SearchFileDialog::run()
{

    m_state204 = 1;
    int count = m_list188.count();
    for (int i = 0; i < count; i++) {
        if (m_state204 == 3)
            break;
        searchDir(m_list188[i]);
    }
    m_state204 = 2;
}

void NK2SearchFileDialog::searchDir(const QString& dir)
{

    QDir d(dir, QString::null, 16, 7);
    m_info180 = getShortPathInfo(d.absPath());
#ifdef NOAH_HOST_PORT
    const QStringList found = noahFind(dir, "*" + m_ext192);
    for (uint i = 0; i < found.count() && m_state204 != 3; i++) {
        m_info180 = getShortPathInfo(found[i]);
        emit oneFileHaveFound(found[i]);
        qApp->processEvents();
    }
#else
    QString cmd = QString("find %1 -name \"*%1\" -print > /tmp/sslfile.lst")
                      .arg(dir, 0).arg(m_ext192, 0);
    printf("cmd: %s\n", QTextCodec::codecForName("GBK")->fromUnicode(cmd).data());
    system(QTextCodec::codecForName("GBK")->fromUnicode(cmd).data());
    QFile f(QString("/tmp/sslfile.lst"));
    QString line;
    if (f.exists()) {
        f.open(IO_ReadOnly);
        while (!f.atEnd() && m_state204 != 3 && f.readLine(line, 1024) != -1) {
            line = QTextCodec::codecForLocale()->toUnicode(
                       line.replace(QRegExp(QString("\n"), TRUE, FALSE),
                                    QString::null).latin1());
            m_info180 = getShortPathInfo(line);
            emit oneFileHaveFound(line);
            qApp->processEvents();
        }
        f.close();
    }
#endif
}

#define GBK_LOCAL_DISK "\xb1\xbe\xb5\xd8\xb4\xc5\xc5\xcc:"
#define GBK_STORAGE_CARD "\xb4\xe6\xb4\xa2\xbf\xa8:"

QString NK2SearchFileDialog::getShortPathInfo(const QString& path)
{

    static const char usrDisk[] = "/mnt/UsrDisk";
    static const char mmc[] = "/mnt/mmc";
    QString s = path;
    if (s.startsWith(QString(usrDisk)))
        s.replace(0, 12, QTextCodec::codecForName("GBK")->toUnicode(GBK_LOCAL_DISK));
    else if (s.startsWith(QString(mmc)))
        s.replace(0, 8, QTextCodec::codecForName("GBK")->toUnicode(GBK_STORAGE_CARD));
    if (s.length() > 20)
        s = s.left(10) + "..." + s.right(10);
    return s;
}

void NK2SearchFileDialog::initUI()
{

    setCaption(tr("Search"));
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parentWidget(), s_nk2Rect));
#else
    setGeometry(s_nk2Rect);
#endif
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, Qt::white);
    setPalette(pal);
    QPixmap bg = nk2LoadPixmap(QString("bg_popup_large"));
    setBackgroundPixmap(bg);
    m_label168 = new QLabel(tr("\xcb\xd1\xcb\xf7..."), this, 0);  /* GBK "搜索..." */
    m_label168->setBackgroundOrigin(QWidget::ParentOrigin);
    m_label168->setBackgroundPixmap(bg);
    m_label168->setFixedWidth(185);
    m_label172 = new QLabel(this, 0);
    m_label172->setBackgroundOrigin(QWidget::ParentOrigin);
    m_label172->setBackgroundPixmap(bg);
    m_label172->setFixedWidth(185);
    m_layout176 = new QVBoxLayout(this, 10, 8);
    m_layout176->addWidget(m_label168);
    m_layout176->addWidget(m_label172);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
}

void NK2SearchFileDialog::timerEvent(QTimerEvent* e)
{

    if (!e)
        return;
    if (e->timerId() == m_timer196) {
        updateInfo();
    } else if (e->timerId() == m_timer200 && m_state204 == 2) {
        killTimers();
        accept();
    } else {
        QObject::timerEvent(e);
    }
}

void NK2SearchFileDialog::updateInfo()
{

    if (!(m_info180 != m_shown184))   /* the vendor calls operator!= */
        return;
    m_shown184 = m_info180;
    m_label172->setText(m_info180);
    m_label172->update();
    qApp->processEvents();
}

void NK2SearchFileDialog::keyPressEvent(QKeyEvent* e)
{

    if (!e)
        return;
    if (e->key() == Qt::Key_Escape)
        stop();
    else
        QDialog::keyPressEvent(e);
}

void NK2SearchFileDialog::stop()
{

    puts("void NK2SearchFileDialog::stop(void)");
    if (m_state204 == 0 || m_state204 == 2)
        reject();
    else if (m_state204 == 1)
        m_state204 = 3;
}

void NK2SearchFileDialog::closeEvent(QCloseEvent* e)
{

    QDialog::closeEvent(e);
}

/* ------------------------------------------------------------------ */

void NK2SearchFileDialog::showEvent(QShowEvent* e)
{

    QTimer::singleShot(10, this, SLOT(run()));
    QWidget::showEvent(e);
}
