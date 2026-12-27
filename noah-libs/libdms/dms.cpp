// The plugin of the desktop: makes the main window and hands files and pictures to it.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <qapplication.h>
#include <qhbox.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <sys/wait.h>
#include <unistd.h>

#include "applnk.h"
#include "dmathview.h"
#include "dms.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "global.h"
#include "qpeapplication.h"
#include "dmshostinit.h"
#include <qpe/noahrootfs.h>
#include <qpe/noahfileops.h>   /* empty on the device */

void createProcess(char *name, const char *arg);
int detect_Process(char *name);

int DMS::Play(char type, int x, int y, int w, int h, const char *name, unsigned int offset, unsigned int size,
               int (*cb)(FILE*, unsigned char*, int))
{
    isApp = 0;
    setGeometry(x, y, w, h);
    if (m_176 != "") {
        if (istmpFile(m_176.latin1()))
            remove(NOAH_PATH_C(m_176.latin1()));
    }
    if (size == 0)
        return 0;
    QString str;
    m_168 = false;
    char file[260];
    if (QString(name).right(4).lower().compare(QString("*.dms").right(4).lower()) != 0) {
        FILE *fp = fopen(NOAH_PATH_C(name), "rb");
        if (!fp)
            return 0;
        char *data = new char[size];
        int n = size / 512 + (size % 512 != 0);
        unsigned int len = 0;
        unsigned char buf[512];
        fseek(fp, offset, SEEK_SET);
        for (int i = 0; i < n; i++) {
            unsigned int k = 512;
            if (size - len < 512)
                k = size - len;
            k = cb(fp, buf, k);
            memcpy(data + len, buf, k);
            len += k;
        }
        fclose(fp);
        strcpy(file, "/tmp/nhdmstmp.dms");
        fp = fopen(NOAH_PATH_C(file), "wb");
        if (!fp) {
            delete[] data;
            return 0;
        }
        fwrite(data, len, 1, fp);
        fclose(fp);
#ifndef NOAH_HOST_PORT
        sync();
        system("cat /proc/jz/ssfdc ");
#endif
        delete[] data;
    } else {
        HOST_COPY(file, name, sizeof(file));
    }
    str = file;
    if (m_160->loadAllObject(str)) {
        printf("Play 3\n");
        m_176 = file;
        if (type == 0) {
            setType(false);
        } else {
            setType(true);
            if ((type & 4) && m_phandle)
                m_phandle->ShowRegionHandle(false);
            if (type & 0x80)
                m_160->drawDMSshape(0xa13);
            else
                m_160->drawDMSshape(0xa00);
        }
    }
    return 1;
}

DMS::DMS(QWidget *parent, const char *name, WFlags wFlags)
    : QWidget(parent, name, wFlags)
{
    onInitMain();
    qApp->setDefaultCodec(QTextCodec::codecForName("GBK"));
    m_168 = false;
    m_176 = "";
    m_164 = 0;
    m_160 = 0;
    m_172 = 0;
    m_156 = 0;
    m_169 = false;
    initUI();
}

void DMS::initUI()
{
    QFont font2(font());
    font2.setPointSize(14);
    m_164 = new QVBoxLayout(this);
    m_160 = new DMathView(this);
    m_164->addWidget(m_160);
    m_156 = new QHBox(this);
    m_156->setFixedHeight(26);
    m_164->addWidget(m_156);
    m_172 = new QPushButton(m_156);
    m_172->setText(tr("编辑"));
    m_172->setFont(font2);
    m_172->setFixedSize(m_172->sizeHint());
    connect(m_172, SIGNAL(clicked ()), this, SLOT(clickedEditBt()));
    m_172->setFocusPolicy(NoFocus);
}

void DMS::clickedEditBt()
{
    if (m_169)
        return;
    m_169 = true;
    m_160->pauseCartoonNeplayer();
    m_172->hide();
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/dynamaths/01dms.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2######%3").arg(lnk.exec()).arg("-r").arg(m_176);
        Global::xxExecute(cmd, QString::null);
    }
    m_169 = false;
    m_160->resumeCartoonNeplayer();
    m_172->show();
    printf("--------dddddddd 000-------\n");
}

DMS::~DMS()
{
    if (m_160) {
        delete m_160;
        m_pDMathView = 0;
        m_160 = 0;
    }
    if (m_176 != "") {
        if (istmpFile(m_176.latin1()) != 0)
            remove(NOAH_PATH_C(m_176.latin1()));
    }
}

// Vendor bug: 1 for every name, not only for the temporary copy. Play() and ~DMS() then remove the user's own file if
// m_176 is one (Play() with a name that ends in .dms). The one caller in the firmware passes the name of a film.
int DMS::istmpFile(const char *name)
{
    if (!name)
        return 0;
    QString str(name);
#ifdef __mips__
    return str.left(17) == "/tmp/nhdmstmp.dms" ? 1 : 1;
#else
    return str.left(17) == "/tmp/nhdmstmp.dms" ? 1 : 0;
#endif
}

#endif

void DMS::loadDMS()
{
#ifdef NOAH_HOST_ROOTFS
    noahLaunch("dms", m_176);
#else
    if (detect_Process("dms") != 1)
        createProcess("dms", m_176.latin1());
#endif
    if (parent()) {
        QEvent e(QEvent::WindowActivate);
        QApplication::sendEvent(parent(), &e);
    }
    printf("--------dddddddd 000-------\n");
    m_169 = false;
}

#ifndef NOAH_HOST_ROOTFS
int detect_Process(char *name)
{
    char cmd[HOST_TEXT(128)];
    char buf[512];
    sprintf(cmd, "ps | grep   -c   '%s$'", name);
    strcpy(buf, "ABNORMAL");
    FILE *fp = popen(cmd, "r");
    if (fp) {
        while (fgets(buf, 512, fp)) {
            if (atoi(buf) > 0) {
                printf(" ------dms count =%d\n", atoi(buf));
                pclose(fp);
                return 1;
            }
        }
    }
    if (strcmp(buf, "ABNORMAL") == 0)
        return -1;
    pclose(fp);
    return 0;
}

void DMS::customEvent(QCustomEvent *e)
{
    if (e->type() == 1102 && m_160)
        m_160->stopCartoonNeplayer();
    QWidget::customEvent(e);
}

bool DMS::event(QEvent *e)
{
    return QWidget::event(e);
}

void DMS::show()
{
    QWidget::show();
}

void DMS::showEvent(QShowEvent *showEvent2)
{
    QWidget::showEvent(showEvent2);
}

void DMS::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
}

#endif

void DMS::polish()
{
    QWidget::polish();
}

#ifndef NOAH_HOST_ROOTFS
void createProcess(char *name, const char *arg)
{
    pid_t pid = fork();
    if (pid == -1) {
        printf("fork failed\n");
    } else if (pid == 0) {
        if (execlp(name, "-r", arg, (char *)0) == -1)
            printf("execlp failed\n");
    } else {
        wait(0);
        printf("--------wait 000000 011-------\n");
    }
}

void DMS::clickedPlayBt()
{
}

void DMS::setType(bool ok)
{
    if (!ok) {
        m_156->hide();
        return;
    }
    m_156->show();
}
