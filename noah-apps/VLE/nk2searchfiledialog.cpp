/* nk2searchfiledialog.cpp: the dialog that searches directories for files
 * with a given extension. */
#include "nk2searchfiledialog.h"
#include <qtimer.h>
#include <qapplication.h> /* QApplication::processEvents — updateInfo */
#include <qlabel.h>
#include <qlayout.h>
#include <qevent.h>       /* QShowEvent/QCloseEvent/QKeyEvent/QTimerEvent */
#include <stdio.h>        /* puts — the vendor debug print in stop() */
#include <stdlib.h>
#include <qvaluelist.h>   /* QValueList<QString> — the +188 dir queue */

/* The vendor's file-scope statics for this unit (2026-12-18), built by
 * its .ctors initialiser (0x450d28): the nk2public picture directory and the
 * dialog geometry. QRect(x, y, w, h): the stored corners are
 * (57,67)-(261,145). */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static QRect   s_nk2Rect( 57, 67, 205, 79 );

#include <qdir.h>
#include <qregexp.h>      /* QRegExp — searchDir's newline strip */
#include <qtextcodec.h>   /* QTextCodec — the GBK/locale decode legs */
#include <qpalette.h>
#include <qpainter.h>     /* QPixmap/QRect — initUI's bg pixmap + geometry */
#include <qpe/qpeapplication.h>
#include <qpopupmenu.h>
#include <qbitmap.h>
#include <qpe/noahrootfs.h>
#include <qpe/noahfileops.h>   /* empty on the device */

extern QPixmap nk2LoadPixmap(const QString&); /* the vendor image loader */

/* ------------------------------------------------------------------ */

void NK2SearchFileDialog::showEvent(QShowEvent* e)
{
    /* vendor @0x44db10 (100 B): QTimer::singleShot(10, this,
     * SLOT(run())) @0x44db30-0x44db4c — the search kicks off 10 ms
     * after the show ('1run()' @0x5ccdb0 — the meta-object resolves
     * it; run() is a slot); then the TAIL QWidget::showEvent via
     * [0x645db8] (probe: 0x2ba5cef8 = QWidget::showEvent). */
    QTimer::singleShot(10, this, SLOT(run()));
    QWidget::showEvent(e);
}

void NK2SearchFileDialog::closeEvent(QCloseEvent* e)
{
    /* vendor @0x44db74 (28 B): the PURE tail QDialog::closeEvent via
     * [0x647794] (probe: 0x2b9ad9f0 = QDialog::closeEvent). */
    QDialog::closeEvent(e);
}

void NK2SearchFileDialog::stop()
{
    /* vendor @0x44db90 (132 B): puts("void NK2SearchFileDialog::
     * stop(void)") @0x44dbb0-0x44dbc0 (the string @0x5ccdb8 — the
     * VENDOR DEBUG PRINT, quirk, literal); the state machine:
     * state(+204) == 1 → state = 3 (0x44dbe4-0x44dbe8) and return;
     * state == 3 (the != 1 fall-through) → return; state == 0 or 2
     * → the TAIL vtable[102] = QDialog::reject (0x44dbfc-0x44dc10 —
     * the QDialog slots: 100=done, 101=accept, 102=reject). */
    puts("void NK2SearchFileDialog::stop(void)");
    if (m_state204 == 0 || m_state204 == 2)
        reject();
    else if (m_state204 == 1)
        m_state204 = 3;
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

void NK2SearchFileDialog::updateInfo()
{
    /* vendor @0x44dc5c (212 B): if ([+180] == [+184]) return (the
     * operator!= @0x44dc80 + the bnez @0x44dca8 — the equal path is
     * the plain epilogue, NO processEvents); [+184] = [+180] (the
     * operator= @0x44dcc8); the label@+172: vtable[113](label,
     * [+180]) — QLabel's vtable (524 B — slot 113 WITHIN range) —
     * **slot 113 = QLabel::setText** (libqte .rel.dyn: _ZTV6QLabel+8+
     * 452 → R_MIPS_REL32 QLabel::setText); then label->update()
     * @0x44dcf4-0x44dd00; then the TAIL QApplication::processEvents
     * @0x44dd10-0x44dd28 (the a0 = [saveRecentToFile-code-bytes] load
     * @0x44dd18 = a harmless artifact — processEvents takes no args;
     * the [0x645700] slot = saveRecentToFile's address). */
    if (!(m_info180 != m_shown184))   /* the vendor calls operator!= */
        return;
    m_shown184 = m_info180;
    m_label172->setText(m_info180);
    m_label172->update();
    qApp->processEvents();   /* the vendor tails the MEMBER
                              * processEvents with a junk this (the
                              * a0 = saveRecentToFile-code-bytes load
                              * @0x44dd18 — harmless: the member never
                              * derefs this) — qApp->processEvents()
                              * is the clean equivalent */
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
void NK2SearchFileDialog::initUI()
{
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, Qt::white);
    setPalette(pal);
    setCaption(tr("Search"));
    setGeometry(s_nk2Rect);   /* 205x79; ours was 261x145 until 2026-12-18 */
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

#define GBK_LOCAL_DISK "\xb1\xbe\xb5\xd8\xb4\xc5\xc5\xcc:"
#define GBK_STORAGE_CARD "\xb4\xe6\xb4\xa2\xbf\xa8:"

QString NK2SearchFileDialog::getShortPathInfo(const QString& path)
{
    QString s = path;
    if (s.startsWith(QString("/mnt/UsrDisk")))
        s.replace(0, 12, QTextCodec::codecForName("GBK")->toUnicode(GBK_LOCAL_DISK));
    else if (s.startsWith(QString("/mnt/mmc")))
        s.replace(0, 8, QTextCodec::codecForName("GBK")->toUnicode(GBK_STORAGE_CARD));
    if (s.length() > 20)
        s = s.left(10) + "..." + s.right(10);
    return s;
}

void NK2SearchFileDialog::searchDir(const QString& dir)
{
    QDir d(dir, QString::null, 16, 7);
    m_info180 = getShortPathInfo(d.absPath());
#ifdef NOAH_HOST_ROOTFS
    /* find(1) would give the host's paths */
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
    system(NOAH_SHELL_C( QTextCodec::codecForName("GBK")->fromUnicode(cmd).data() ));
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

void NK2SearchFileDialog::start(const QStringList& paths, const QString& ext)
{
    m_list188 = paths;
    m_ext192 = ext;
    m_timer196 = startTimer(60);
    m_timer200 = startTimer(100);
}

NK2SearchFileDialog::NK2SearchFileDialog(QWidget* parent, const char* name)
    : QDialog(parent, name, TRUE, 0x10), m_shown184("")
{
    /* vendor C1 @0x450170 (1548 B). Ghidra + objdump (2026-12-18):
     * m_info180 default, m_shown184 = "" (@0x450210), the m_list188
     * default ctor (two new(12)) then Qt's inline clear() on the fresh
     * list (@0x450250..0x450314 — the vendor wrote it out), m_ext192
     * default; the three zero stores; initUI(). */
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
