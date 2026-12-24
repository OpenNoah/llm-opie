/***************************************************************************
 *                                                                         *
 *   DrawPad - a drawing program for Opie Environment                      *
 *                                                                         *
 *   (C) 2002 by S. Prud'homme <prudhomme@laposte.net>                     *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#include "drawpad.h"

#include "clearedellipsetool.h"
#include "clearedrectangletool.h"
#include "drawpadcanvas.h"
#include "ellipsetool.h"
#include "erasetool.h"
#include "filledellipsetool.h"
#include "filledrectangletool.h"
#include "filltool.h"
#include "linetool.h"
#include "newpagedialog.h"
#include "page.h"
#include "pageinformationdialog.h"
#include "pastetool.h"
#include "pointtool.h"
#include "rectangletool.h"
#include "selectedrectangletool.h"
#include "stamptool.h"
#include "texttool.h"
#include "thumbnailview.h"

#include <iostream>
#include <stdlib.h>
#include <sys/vfs.h>
#include <unistd.h>

#include <qpe/config.h>
#include <qpe/qpeapplication.h>

#include <qclipboard.h>
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <qdatastream.h>
#include <qdir.h>
#include <qfile.h>
#include <qimage.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qtextcodec.h>

// np1501: free bytes of the file system
unsigned int GetDiskFreeSize(const char* path)
{
    struct statfs fs;
    unsigned int size = 0;

#ifdef NOAH_HOST_PORT       // the product does not fit into 32 bits
    if (statfs(NOAH_PATH_C(path), &fs) == 0)
        size = (unsigned int)QMIN((unsigned long long)fs.f_bsize * fs.f_bavail, 0x7fffffffULL);
#else
    sync();
    system("cat /proc/jz/ssfdc");
    if (statfs(path, &fs) == 0)
        size = fs.f_bsize * fs.f_bfree;
#endif
    return size;
}

DrawPad::DrawPad(QWidget* parent, const char* name, WFlags fl)
    : QWidget(parent, name)
{
    initUI();

    if (m_fileName == "") {
        m_fileName = tr("未命名.bmp");
        newPixmap();
    } else {
        loadPixmap(getPicturePath() + m_fileName);
    }
    m_pBakTool = 0;
}

DrawPad::~DrawPad()
{
    if (m_pTool) {
        delete m_pTool;
        m_pTool = 0;
    }
    if (m_pBakTool) {
        delete m_pBakTool;
        m_pBakTool = 0;
    }
}

void DrawPad::initUI()
{
    m_pDrawPadCanvas = new DrawPadCanvas(this, this);
    m_pDrawPadCanvas->resize(266, 214);

    connect(m_pDrawPadCanvas, SIGNAL(pagesChanged()), this, SLOT(updateView()));
    connect(m_pDrawPadCanvas, SIGNAL(pagesChanging()), this, SLOT(setEditFlag()));

    m_pTool = new PointTool(this, m_pDrawPadCanvas);

    changePenWidth(1);
    changePenColor(Qt::black);
    changeBrushColor(Qt::white);
    m_brush = QBrush(Qt::black);

    m_pClipboard = QApplication::clipboard();
    m_pClipboard->clear();

    finishStartup();
    m_edited = false;
    m_copies = 0;
}

QString DrawPad::getPicturePath()
{
    return QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/娱乐/诺亚画王/");
}

void DrawPad::finishStartup()
{
    m_pDrawPadCanvas->initialPage();
}

void DrawPad::newPage()
{
    QRect rect = m_pDrawPadCanvas->contentsRect();

    NewPageDialog newPageDialog(rect.width(), rect.height(), m_pen.color(), m_brush.color(), this);

    if (newPageDialog.exec() == QDialog::Accepted) {
        m_pDrawPadCanvas->newPage(newPageDialog.selectedTitle(), newPageDialog.selectedWidth(),
                                  newPageDialog.selectedHeight(), newPageDialog.selectedColor());
    }
}

void DrawPad::clearPage()
{
    QMessageBox messageBox(tr("Clear Page"), tr("Do you want to clear\nthe current page?"),
                           QMessageBox::Information, QMessageBox::Yes,
                           QMessageBox::No | QMessageBox::Escape | QMessageBox::Default,
                           QMessageBox::NoButton, this);

    messageBox.setButtonText(QMessageBox::Yes, tr("Yes"));
    messageBox.setButtonText(QMessageBox::No, tr("No"));

    if (messageBox.exec() == QMessageBox::Yes) {
        m_pDrawPadCanvas->clearPage();
    }
}

void DrawPad::deletePage()
{
    QMessageBox messageBox(tr("Delete Page"), tr("Do you want to delete\nthe current page?"),
                           QMessageBox::Information, QMessageBox::Yes,
                           QMessageBox::No | QMessageBox::Escape | QMessageBox::Default,
                           QMessageBox::NoButton, this);

    messageBox.setButtonText(QMessageBox::Yes, tr("Yes"));
    messageBox.setButtonText(QMessageBox::No, tr("No"));

    if (messageBox.exec() == QMessageBox::Yes) {
        m_pDrawPadCanvas->deletePage();
    }
}

void DrawPad::setPointTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new PointTool(this, m_pDrawPadCanvas);
}

void DrawPad::setLineTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new LineTool(this, m_pDrawPadCanvas);
}

void DrawPad::setRectangleTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new RectangleTool(this, m_pDrawPadCanvas);
}

void DrawPad::setFilledRectangleTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new FilledRectangleTool(this, m_pDrawPadCanvas);
}

void DrawPad::setClearedRectangleTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new ClearedRectangleTool(this, m_pDrawPadCanvas);
}

void DrawPad::setEllipseTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new EllipseTool(this, m_pDrawPadCanvas);
}

void DrawPad::setFilledEllipseTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new FilledEllipseTool(this, m_pDrawPadCanvas);
}

void DrawPad::setClearedEllipseTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new ClearedEllipseTool(this, m_pDrawPadCanvas);
}

void DrawPad::setTextTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new TextTool(this, m_pDrawPadCanvas);
}

void DrawPad::setFillTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new FillTool(this, m_pDrawPadCanvas);
}

void DrawPad::setEraseTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new EraseTool(this, m_pDrawPadCanvas);
}

void DrawPad::setSelectedRectangleTool()
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new SelectedRectangleTool(this, m_pDrawPadCanvas);
}

void DrawPad::setStamp(const QString& name)
{
    if (m_pTool) {
        delete m_pTool;
    }

    m_pTool = new StampTool(name, this, m_pDrawPadCanvas);
}

// the number of a tool is the place of its button (NK2ArtistTool), item the button below the tools
void DrawPad::setPainterMode(int mode, int item)
{
    switch (mode) {
    case 0:
        setSelectedRectangleTool();
        break;
    case 1:
        setLineTool();
        changePenWidth(item + 1);
        break;
    case 2:
        if (item == 0)
            setRectangleTool();
        else if (item == 1)
            setFilledRectangleTool();
        else
            setClearedRectangleTool();
        break;
    case 3:
        if (item == 0)
            setEllipseTool();
        else if (item == 1)
            setFilledEllipseTool();
        else
            setClearedEllipseTool();
        break;
    case 4:
        setPointTool();
        changePenWidth(item + 1);
        break;
    case 5:
        setFillTool();
        break;
    case 7:
        setEraseTool();
        changePenWidth(item * 2 + 2);
        break;
    case 10:
        setTextTool();
        break;
    default:
        break;
    }
}

void DrawPad::changePenWidth(int value)
{
    m_pen.setWidth(value);
}

void DrawPad::changePenColor(const QColor& color)
{
    m_pen.setColor(color);
}

void DrawPad::changeBrushColor(const QColor& color)
{
    m_brush = QBrush(color);
}

void DrawPad::setPainterColor(const QColor& color)
{
    m_color = color;
    changePenColor(color);
    changeBrushColor(color);
}

void DrawPad::updateView()
{
}

void DrawPad::deleteAll()
{
    QMessageBox messageBox(tr("Delete All"), tr("Do you want to delete\nall the pages?"),
                           QMessageBox::Information, QMessageBox::Yes,
                           QMessageBox::No | QMessageBox::Escape | QMessageBox::Default,
                           QMessageBox::NoButton, this);

    messageBox.setButtonText(QMessageBox::Yes, tr("Yes"));
    messageBox.setButtonText(QMessageBox::No, tr("No"));

    if (messageBox.exec() == QMessageBox::Yes) {
        m_pDrawPadCanvas->deleteAll();
    }
}

void DrawPad::importPage()
{
}

void DrawPad::exportPage()
{
}

void DrawPad::thumbnailView()
{
    ThumbnailView thumbnailView(this, m_pDrawPadCanvas, this);

    QPEApplication::showWidget( &thumbnailView );
    thumbnailView.exec();
}

void DrawPad::pageInformation()
{
    PageInformationDialog pageInformationDialog(m_pDrawPadCanvas->currentPage());

    if (pageInformationDialog.exec() == QDialog::Accepted) {
        m_pDrawPadCanvas->currentPage()->setTitle(pageInformationDialog.selectedTitle());
    }
}

void DrawPad::loadConfig()
{
    Config config("/mnt/Settings/artist.conf", Config::File);
    config.setGroup("General");

    changePenColor(QColor(config.readEntry("m_pen", Qt::black.name())));
    changeBrushColor(QColor(config.readEntry("m_brush", Qt::white.name())));
}

void DrawPad::saveConfig()
{
    Config config("/mnt/Settings/artist.conf", Config::File);
    config.setGroup("General");

    config.writeEntry("m_pen", m_pen.color().name());
    config.writeEntry("m_brush", m_brush.color().name());
}

void DrawPad::copyPixmap()
{
    if (QString::compare(m_pTool->getNameString(), QString("SelectedRectangleTool")) != 0)
        return;

    QRect rect = ((SelectedRectangleTool*)m_pTool)->m_rect;
    if (rect.width() > 2 && rect.height() > 2) {
        QPixmap pixmap(rect.width() - 2, rect.height() - 2);
        bitBlt(&pixmap, 0, 0, m_pDrawPadCanvas->currentPage()->pixmap(), rect.x() + 1, rect.y() + 1, rect.width() - 2, rect.height() - 2);
        m_pClipboard->clear();
        m_pClipboard->setPixmap(pixmap);
        m_copies++;
        ((SelectedRectangleTool*)m_pTool)->clearSelectedRect();
    }
}

void DrawPad::cutPixmap()
{
    if (QString::compare(m_pTool->getNameString(), QString("SelectedRectangleTool")) != 0)
        return;

    QRect rect = ((SelectedRectangleTool*)m_pTool)->m_rect;
    if (rect.width() > 2 && rect.height() > 2) {
        QPixmap pixmap(rect.width() - 2, rect.height() - 2);
        bitBlt(&pixmap, 0, 0, m_pDrawPadCanvas->currentPage()->pixmap(), rect.x() + 1, rect.y() + 1,
               rect.width() - 2, rect.height() - 2);
        QPainter painter;
        painter.begin(m_pDrawPadCanvas->currentPage()->pixmap());
        painter.setRasterOp(Qt::CopyROP);
        painter.fillRect(rect, Qt::white);
        painter.end();
        m_pDrawPadCanvas->viewport()->update();
        ((SelectedRectangleTool*)m_pTool)->savePasteToOldPixmap();
        m_pClipboard->clear();
        m_pClipboard->setPixmap(pixmap);
        m_copies++;
    }
}

// $OPIEDIR with a slash at the end; not used, name ours
QString opieDir()
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += QString("/");
    return path;
}

void DrawPad::pastePixmap()
{
    if (m_copies <= 0 || !m_pClipboard)
        return;

    bool pasting = false;
    if (m_pTool) {
        if (m_pTool->getNameString() != "PasteTool") {
            m_pBakTool = m_pTool;
            if (m_pTool->getNameString() == "SelectedRectangleTool")
                ((SelectedRectangleTool*)m_pTool)->clearSelectedRect();
            else if (m_pTool->getNameString() == "StampTool")
                ((StampTool*)m_pTool)->clearSelectedRect();
        } else {
            pasting = true;
        }
    }

    QPixmap pixmap = m_pClipboard->pixmap();
    if (!pixmap.isNull()) {
        if (!pasting)
            m_pTool = new PasteTool(pixmap, this, m_pDrawPadCanvas);
        else
            ((PasteTool*)m_pTool)->setPasteToolPixmap(pixmap);
    }
}

void DrawPad::newPixmap()
{
    if (m_edited) {
        if (!saveEditFile())
            return;
    }
    m_edited = false;

    if (m_pTool->getNameString() == "PasteTool") {
        ((PasteTool*)m_pTool)->initBakPixmap();
        if (m_pBakTool) {
            delete m_pBakTool;
            m_pBakTool = 0;
        }
        emit sendStampToolChange(4);
    } else if (m_pTool->getNameString() == "StampTool") {
        emit sendStampToolChange(4);
    } else if (m_pTool->getNameString() == "SelectedRectangleTool") {
        ((SelectedRectangleTool*)m_pTool)->initNewPage();
        if (m_pBakTool) {
            delete m_pBakTool;
            m_pBakTool = 0;
        }
        emit sendStampToolChange(4);
    }

    m_pDrawPadCanvas->deleteAll();
    m_pDrawPadCanvas->initialPage();
    m_fileName = tr("未命名.bmp");
}

void DrawPad::loadPixmap(const QString& fileName)
{
    if (m_edited) {
        if (!saveEditFile())
            return;
    }

    if (m_pTool->getNameString() == "PasteTool") {
        ((PasteTool*)m_pTool)->initBakPixmap();
        if (m_pBakTool) {
            delete m_pBakTool;
            m_pBakTool = 0;
        }
        emit sendStampToolChange(4);
    } else if (m_pTool->getNameString() == "StampTool") {
        emit sendStampToolChange(4);
    } else if (m_pTool->getNameString() == "SelectedRectangleTool") {
        ((SelectedRectangleTool*)m_pTool)->initNewPage();
        if (m_pBakTool) {
            delete m_pBakTool;
            m_pBakTool = 0;
        }
        emit sendStampToolChange(4);
    }

    QFile file(fileName);
    if (file.open(IO_ReadOnly)) {
        // the first two bytes and the last one; never freed (vendor)
        char* mark = new char[3];
#ifndef __mips__
        mark[0] = mark[1] = mark[2] = 0; // an empty file fills none of them
#endif
        file.readBlock(mark, 2);
        file.at(file.size() - 1);
        file.readBlock(mark + 2, 1);
        if ((mark[0] == 'B' && mark[1] == 'M') || (mark[0] == (char)0x89 && mark[1] == 'P')
                || (mark[0] == (char)0xff && mark[2] == (char)0xd9)) {
            bool fits = false;
            {
                QImage image(fileName);
#ifdef NOAH_HOST_PORT       // the drawing scrolls; the limit is for the undo steps
                if (image.width() <= 4096 && image.height() <= 4096)
#else
                if (image.width() <= 320 && image.height() <= 240)
#endif
                    fits = true;
            }
            if (fits) {
                file.close();
                m_pDrawPadCanvas->load(fileName);
                m_fileName = fileName.mid(fileName.findRev("/") + 1);
            } else {
                file.close();
                QMessageBox::information(this, tr("警告"), 
#ifdef NOAH_HOST_PORT
                                         tr("<qt>图片太大，请使用4096X4096以内的图片.</qt>"));
#else
                                         tr("<qt>图片太大，请使用320X240以内的图片.</qt>"));
#endif
            }
            return;
        }
    }
    file.close();
    QMessageBox::information(this, tr("警告"), tr("<qt>格式不支持，支持的图片格式为BMP、PNG、JPEG.</qt>"));
}

void DrawPad::savePixmap(const QString& fileName)
{
    m_edited = false;

    QString mnt = QTextCodec::codecForName("GBK")->toUnicode("/mnt");
    QString disk = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk");
    QString amusement = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/娱乐");
    QString artist = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/娱乐/诺亚画王");
    QDir dir(mnt);

    if ((!dir.exists() && !dir.mkdir(mnt)) || (!dir.cd(disk) && !dir.mkdir(disk)) || (!dir.cd(amusement) && !dir.mkdir(amusement))
        || (!dir.cd(artist) && !dir.mkdir(artist))) {
        QMessageBox::information(this, tr("警告"), tr("不能建立文件夹:/本地\n磁盘/娱乐/诺亚画王!"));
        if (QFile::exists(fileName))
            QFile::remove(fileName);
        m_edited = true;
        return;
    }

    bool saved = false;
    if (GetDiskFreeSize("/mnt/UsrDisk/") >= 0x100000) {
        m_fileName = fileName.mid(fileName.findRev("/") + 1);
        m_format = fileName.mid(fileName.findRev(".") + 1).upper();
        if (m_format == "JPG")
            m_format = "JPEG";
        m_pDrawPadCanvas->currentPage()->pixmap()->save(fileName, m_format.latin1(), 100);

        QFile file(fileName);
        if (file.size() > 54 && file.open(IO_ReadOnly)) {
            // the size a bitmap file has in its header
            unsigned int size = 0;
            file.at(2);
            file.readBlock((char*)&size, 4);
            m_format = fileName.mid(fileName.findRev(".") + 1).upper();
            if (file.size() == size || m_format != "JPG" || m_format != "JPEG")
                ; // a wrong size changes nothing (vendor)
            file.close();
            saved = true;
        }
    }

    if (!saved) {
        QMessageBox::information(this, tr("警告"), tr("文件保存失败,可能\n是存储空间不足."));
        if (QFile::exists(fileName))
            QFile::remove(fileName);
        m_edited = true;
    }

#ifndef NOAH_HOST_PORT
    sync();
    system("cat /proc/jz/ssfdc ");
#endif
}

#ifdef NOAH_HOST_RESIZE
/* The canvas fills the window; a page nothing was drawn on follows it. */
void DrawPad::resizeEvent(QResizeEvent* e)
{
    QWidget::resizeEvent(e);
    m_pDrawPadCanvas->resize(size());
    if (!m_edited && m_pTool->getNameString() != "SelectedRectangleTool")
        m_pDrawPadCanvas->fitEmptyPage();
}
#endif

bool DrawPad::saveEditFile()
{
    int result = QMessageBox::information(this, tr("提示"), tr("是否保存更改?"), tr("是"), tr("否"), tr("取消"), 0, 2);
    switch (result) {
    case 0:
        emit sendSaveFileSignal();
#ifdef NOAH_HOST_PORT       // not saved (cancelled, disk full): keep the drawing
        return !m_edited;
#endif
        break;
    case 1:
        m_edited = false;
        break;
    default:
        return false;
    }
    return true;
}

void DrawPad::resumeBakTool()
{
    if (m_pTool->getNameString() == "PasteTool") {
        if (!((PasteTool*)m_pTool)->m_active) {
            delete m_pTool;
            m_pTool = m_pBakTool;
            m_pBakTool = 0;
            if (m_pTool->getNameString() == "SelectedRectangleTool")
                ((SelectedRectangleTool*)m_pTool)->savePasteToOldPixmap();
            else if (m_pTool->getNameString() == "StampTool")
                ((StampTool*)m_pTool)->saveStampToPixmap();
        }
    }
}

void DrawPad::dealSpecial()
{
    if (m_pTool->isA("StampTool"))
        ((StampTool*)m_pTool)->drawFinalStamp();
}

/*
 * Import a  Thumbnail from SCAP or similiar
 */
void DrawPad::slotAppMessage( const QCString& str, const QByteArray& ar ) {
    QDataStream stream(ar, IO_ReadOnly );
    /*
     * import the pixmap
     */
    if ( str == "importPixmap(QPixmap)" ) {
        QPixmap pix;
        stream >> pix;;
        m_pDrawPadCanvas->importPixmap( pix );
        QPEApplication::setKeepRunning();
    }
}

// np1501: always on
bool DrawPad::antiAliasing()
{
    return true;
}

void DrawPad::setEditFlag()
{
    m_edited = true;
}

void DrawPad::changeToolTo()
{
}
