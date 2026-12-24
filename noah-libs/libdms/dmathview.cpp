// The view on the canvas: passes the pen on to DMSHandle, saves the drawing and its records.

#include <iostream>     // vendor: not used
#include "dmsnames.h"
#include "dmscolors.h"
#include "dmscolortable.h"

#include <time.h>

#include <semaphore.h>
#include <stdio.h>

#include <qapplication.h>
#include <qcanvas.h>
#include <qcstring.h>
#include <qfile.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qscrollview.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>

#include "dmathview.h"
#include "dmscanvas.h"
#include "dmscartoondlg.h"
#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "dmsloadlib.h"
#include "dmsobjectlist.h"
#include "dmsrecord.h"
#include "dmsthreepointangle.h"
#include "dmstracepixmap.h"
#include <qpushbutton.h>  // not needed; with it the compiler makes the same code as the vendor's
#include <qpe/noahrootfs.h>

bool bLoadSuccess = true;
DMathView *m_pDMathView;
DMSCanvas *m_pCanvas;
DMSTracePixmap *m_pTracePixmap;
DMSObjectList *m_pDMSObjectList;
DMSHandle *m_phandle;
QString DMSVersionInfo("v2.1.1");
MainWindow *m_pMainWin;

int DMathView::loadFromNeplayer(unsigned char *unchar, int n)
{
    return 0;
}

void DMathView::ZoomRadio(double d)
{
}

void DMathView::customEvent(QCustomEvent *e)
{
    if (e->type() == 1100) {
        if (m_pCanvas)
            m_pCanvas->update();
    }
    QWidget::customEvent(e);
}

void DMathView::ZoomDms(int n, int n2)
{
    if (!m_phandle)
        return;
    m_phandle->ZoomRadio(n, n2);
}

void DMathView::playCartoonNeplayer()
{
    if (m_phandle && m_phandle->m_408)
        m_phandle->m_408->PlayAll();
}

void DMathView::closeEvent(QCloseEvent *closeEvent2)
{
    QWidget::closeEvent(closeEvent2);
}

void DMathView::initialize()
{
    if (m_pRecordObj)
        m_pRecordObj->initRecord(true);
    if (m_phandle)
        m_phandle->initialize();
    m_216 = false;
    iRecordFlag = 0;
}

void DMathView::drawDMSshape(int n)
{
    if (!m_phandle)
        return;
    m_phandle->setDMSshape(n);
}

void writeQString(int pos, QArray<char> &array, QString &str, int size)
{
    char *data = array.data();
    const char *text = str.latin1();
    int n = str.length();
    int length = n;
    for (int i = 0; i < size; i++) {
        if (i < length)
            data[pos + i] = text[i];
        else
            data[pos + i] = 0;
    }
}

void DMathView::updateMoving()
{
    QWidget *widget = viewport();
    widget->repaint(0, 0, widget->width(), widget->height());
}

void DMathView::addMoveObject(QPoint pt, double x, double y)
{
    if (m_phandle)
        m_phandle->addMoveObject(pt, x, y);
}

void DMathView::displayMoveDlg()
{
    if (!m_phandle)
        return;
    m_phandle->displayMoveDlg();
}

void DMathView::contentsMousePressEvent(QMouseEvent *e)
{
    m_phandle->DmsMousePressEvent(e->pos());
}

void DMathView::ErasureTrace()
{
    if (m_pTracePixmap) {
        m_pTracePixmap->initPixmap();
        if (m_pCanvas)
            m_pCanvas->update();
    }
}

DMathView::DMathView(QCanvas *canvas, QWidget *parent, const char *name, WFlags wFlags)
    : QCanvasView(canvas, parent, name, wFlags)
{
    if (!canvas) {
        canvas = new DMSCanvas(gScreenWidth, gScreenHeight);
        setCanvas(canvas);
    }
    canvas->setDoubleBuffering(true);
    m_pCanvas = (DMSCanvas *)canvas;
    m_pCanvas->m_180 = this;
    m_pDMathView = this;
    m_phandle = new DMSHandle(canvas);
    setVScrollBarMode(AlwaysOff);
    setHScrollBarMode(AlwaysOff);
    m_216 = false;
}

void writeInt(int pos, QArray<char> &array, int value)
{
    char *data = array.data();
    data[pos] = (char)(value >> 24);
    data[pos + 1] = (char)(value >> 16);
    data[pos + 2] = (char)(value >> 8);
    data[pos + 3] = (char)value;
}

DMathView::DMathView(QWidget *parent, const char *name, WFlags wFlags)
    : QCanvasView(0, parent, name, wFlags)
{
    DMSCanvas *canvas = new DMSCanvas(gScreenWidth, gScreenHeight);
    m_pCanvas = canvas;
    setCanvas(canvas);
    m_pCanvas->setDoubleBuffering(true);
    m_pCanvas->m_180 = this;
    m_pDMathView = this;
    m_phandle = new DMSHandle(m_pCanvas);
    setVScrollBarMode(AlwaysOff);
    setHScrollBarMode(AlwaysOff);
    m_216 = false;
}

void DMathView::resumeCartoonNeplayer()
{
    if (m_phandle && m_phandle->m_408)
        m_phandle->m_408->ResumeAll();
}

void DMathView::stopCartoonNeplayer()
{
    if (m_phandle->m_408)
        m_phandle->m_408->StopAll();
}

void DMathView::pauseCartoonNeplayer()
{
    if (m_phandle && m_phandle->m_408)
        m_phandle->m_408->PauseAll();
}

void DMathView::setMyGrid(bool show)
{
    if (show && m_phandle)
        m_phandle->m_510 = false;
    if (m_phandle) {
        m_phandle->m_508 = show;
        m_phandle->repaintAxesAndGrid();
    }
    if (m_pCanvas)
        m_pCanvas->update();
}

void DMathView::setMyAxes(bool show)
{
    if (show && m_phandle)
        m_phandle->m_510 = false;
    if (m_phandle) {
        m_phandle->setAxes(show);
        m_phandle->repaintAxesAndGrid();
    }
    if (m_pCanvas)
        m_pCanvas->update();
}

void DMathView::contentsMouseReleaseEvent(QMouseEvent *e)
{
    if (m_phandle)
        m_phandle->DmsMouseReleaseEvent(e->pos());
}

void DMathView::contentsMouseMoveEvent(QMouseEvent *e)
{
    m_208 = e->x();
    m_212 = e->y();
    if (m_phandle)
        m_phandle->DmsMouseMoveEvent(e->pos());
}

void DMathView::setPolarCoodinates(bool show)
{
    if (show) {
        if (m_phandle)
            m_phandle->setAxes(false);
        if (m_phandle)
            m_phandle->m_508 = false;
    }
    if (m_phandle) {
        m_phandle->m_510 = show;
        m_phandle->repaintAxesAndGrid();
    }
    if (m_pCanvas)
        m_pCanvas->update();
}

void DMathView::drawContents(QPainter *painter, int, int, int, int)
{
    sem_wait(&eventSem);
    if (canvas())
        ((DMSCanvas *)canvas())->UpdatePixmap();
    sem_post(&eventSem);
}

void DMathView::viewportResizeEvent(QResizeEvent *e)
{
    int w = e->size().width();
    int h = e->size().height();
    if (w <= 0 || h <= 0) {
        QScrollView::viewportResizeEvent(e);
    } else {
        DmsWidth = w;
        DmsHeigth = h;
        if (m_pCanvas)
            m_pCanvas->setSize((int)DmsWidth, (int)DmsHeigth);
        if (m_phandle)
            m_phandle->repaintAxesAndGrid();
        QScrollView::viewportResizeEvent(e);
        QApplication::postEvent(this, new QCustomEvent(1100));
    }
}

DMathView::~DMathView()
{
    m_pDMathView = 0;
    if (m_phandle) {
        delete m_phandle;
        m_phandle = 0;
    }
    if (m_pCanvas) {
        delete m_pCanvas;
        m_pCanvas = 0;
    }
    DMSGiacFunction::unloadso();
    DMSLoadLib::unloadso();
    QFile::remove("/tmp/tmpdms.dms");
}

void DMathView::LoadStatTable(QString str)
{
    m_phandle->LoadStatFile(QString(str));
}

int DMathView::saveAllObjectRecord(bool finish, QString name)
{
    QByteArray buffer;
    QDataStream s(buffer, IO_WriteOnly);
    if (!finish) {
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        s << 0x55aa55aa;
        if (m_phandle)
            m_phandle->save(s);
        if (m_pDMSObjectList)
            m_pDMSObjectList->saveAllObjectToFile(s);
        if (m_phandle)
            m_phandle->saveCartoon(s);
        FILE *fp = fopen(NOAH_PATH_C("/tmp/tmpdms.dms"), "wb");
        if (fp) {
            fwrite(buffer.data(), buffer.size(), 1, fp);
            fclose(fp);
        }
        m_216 = true;
    } else {
        QString fileName("/tmp/tmpdms.dms");
        QFile file(fileName);
        file.open(IO_ReadOnly);
        char *data = new char[file.size()];
        qDebug("---------tmp file size = %d", file.size());
        file.readBlock(data, file.size());
        s.writeBytes(data, file.size());
        // writeBytes put the length in front, over it goes the mark
        writeInt(0, buffer, 0x55aa55aa);
        qDebug("---------buffer size = %d", buffer.size());
        file.close();
        delete[] data;
        if (iRecordFlag == 1 && m_pRecordObj->m_36->count() != 0) {
            m_pRecordObj->save(s);
            qDebug("---------tmp buffer s");
        }
        qDebug("---------tmp buffer size = %d", buffer.size());
        int sum = 0;
        int size = buffer.size();
        const char *p = buffer.data();
        for (int i = 64; i < size; i++)
            sum += p[i];
        writeInt(4, buffer, sum);
        writeInt(8, buffer, size);
        writeQString(12, buffer, DMSVersionInfo, 8);
        writeInt(20, buffer, 1);
        FILE *fp = fopen(NOAH_PATH_C(QTextCodec::codecForName("GBK")->fromUnicode(name)), "wb");
        if (fp) {
            fwrite(buffer.data(), buffer.size(), 1, fp);
            fclose(fp);
        } else {
            QMessageBox::warning(0, tr("警告"), tr("文件保存失败!!!"));
            if (QFile::exists(name))
                QFile::remove(name);
        }
    }
    return 0;
}

int DMathView::saveAllObject(QString &name)
{
    if (iRecordFlag == 1) {
        if (m_216 && m_pRecordObj->m_36->count() != 0) {
            return saveAllObjectRecord(true, name);
        }
    }
    QByteArray buffer;
    QDataStream s(buffer, IO_WriteOnly);
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    if (iRecordFlag == 1 && m_pRecordObj->m_36->count() != 0)
        s << 1;
    else
        s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    s << 0x55aa55aa;
    if (m_phandle)
        m_phandle->save(s);
    if (m_pDMSObjectList)
        m_pDMSObjectList->saveAllObjectToFile(s);
    if (m_phandle)
        m_phandle->saveCartoon(s);
    if (iRecordFlag == 1 && m_pRecordObj->m_36->count() != 0)
        m_pRecordObj->save(s);
    int sum = 0;
    int size = buffer.size();
    const char *p = buffer.data();
    for (int i = 64; i < size; i++)
        sum += p[i];
    writeInt(4, buffer, sum);
    writeInt(8, buffer, size);
    writeQString(12, buffer, DMSVersionInfo, 8);
    FILE *fp = fopen(NOAH_PATH_C(QTextCodec::codecForName("GBK")->fromUnicode(name)), "wb");
    if (fp) {
        fwrite(buffer.data(), buffer.size(), 1, fp);
        fclose(fp);
    } else {
        QMessageBox::warning(0, tr("警告"), tr("文件保存失败!!!"));
        if (QFile::exists(name))
            QFile::remove(name);
    }
    return 0;
}

int DMathView::loadAllObject(QString &name)
{
    timespec limit;
    limit.tv_sec = time(0) + 1;
    limit.tv_nsec = 0;
    if (sem_timedwait(&eventSem, &limit) != 0)
        return 0;
    QString version("");
    bLoadSuccess = true;
    m_phandle->initializeNoUpdate();
    iRecordFlag = 0;
    QFile file(name);
    if (file.size() == 0 || !file.open(IO_ReadOnly)) {
        sem_post(&eventSem);
    } else {
        int ret = 0;
        {
            QDataStream s(&file);
            bool record = false;
            int magic = 0;
            s >> magic;
            if (magic == 0x55aa55aa) {
                int sum = 0;
                int size = 0;
                s >> sum;
                s >> size;
                if ((int)file.size() != size) {
                    QMessageBox::warning(0, tr("警告"), tr("文件大小被改变!!"));
                    file.close();
                    sem_post(&eventSem);
                    return 0;
                }
                char c;
                int i;
                for (i = 0; i < 8; i++) {
                    file.readBlock(&c, 1);
                    version += c;
                }
                file.at(64);
                int total = 0;
                for (i = 64; i < size; i++) {
                    file.readBlock(&c, 1);
                    total += c;
                }
                if (total != sum) {
                    QMessageBox::warning(0, tr("警告"), tr("文件校验失败!!"));
                    file.close();
                    sem_post(&eventSem);
                    return 0;
                }
                file.at(20);
                int flag = 0;
                s >> flag;
                record = flag == 1;
                m_216 = record;
                file.at(64);
            } else {
                file.at(0);
            }
            if (m_phandle)
                ret = m_phandle->load(s);
            DMSBaseAttribute::clearItemList();
            if (ret) {
                if (m_pDMSObjectList)
                    ret = m_pDMSObjectList->loadAllObjectFormFile(s);
                if (ret && m_phandle)
                    ret = m_phandle->loadCartoon(s);
            }
            if (record) {
                m_pRecordObj->load(s);
                iRecordFlag = 2;
                // repaint the title bar above the window
                QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
            } else {
                m_phandle->setDMSshape(0);
            }
            file.close();
        }
        sem_post(&eventSem);
        if (ret) {
            if (m_pCanvas)
                m_pCanvas->update();
            return 1;
        }
    }
    int pos = DMSVersionInfo.find(".");
    int major = DMSVersionInfo.mid(1, pos - 1).toInt();
    double minor = DMSVersionInfo.mid(pos + 1).toDouble();
    pos = version.find(".");
    int fileMajor = version.mid(1, pos - 1).toInt();
    double fileMinor = version.mid(pos + 1).toDouble();
    if (major < fileMajor || minor < fileMinor)
        QMessageBox::warning(0, tr("警告"), tr("你的系统版本太旧,不能加载此文\n件,请升级到到最新的版本!"));
    else
        QMessageBox::warning(0, tr("警告"), tr("文件加载失败!!"));
    initialize();
    return 0;
}
