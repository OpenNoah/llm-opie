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

#ifndef DRAWPADCANVAS_H
#define DRAWPADCANVAS_H

#include <qscrollview.h>

#include <qlist.h>
#include <qpointarray.h>

class DrawPad;
class Page;

class DrawPadCanvas : public QScrollView
{
    Q_OBJECT

public:
    DrawPadCanvas(DrawPad* drawPad, QWidget* parent = 0, const char* name = 0);
    ~DrawPadCanvas();

    void load(QIODevice* ioDevice);
    void load(const QString& fileName); // np1501: a page is a picture file
    void initialPage();
#ifdef NOAH_HOST_RESIZE
    void fitEmptyPage();
#endif
    void save(QIODevice* ioDevice);

    void importPage(const QString& fileName);
    void exportPage(uint fromPage, uint toPage, const QString& name, const QString& format);
    void importPixmap( const QPixmap& );

    bool goPreviousPageEnabled();
    bool goNextPageEnabled();

    Page* currentPage();
    QList<Page> pages();
    uint pagePosition();
    uint pageCount();

    void selectPage(Page* page);
    void selectPage(uint pagePosition);
    void backupPage();

    void comeback(); // np1501

public slots:
    void deleteAll();
    void newPage(QString title, uint width, uint height, const QColor& color);
    void clearPage();
    void deletePage();
    void movePageUp();
    void movePageDown();

    void undo();
    void redo();
    void setCurrentPixmap(QPixmap* pixmap); // np1501

    void goFirstPage();
    void goPreviousPage();
    void goNextPage();
    void goLastPage();

signals:
    void pagesChanged();
    void pagesChanging(); // np1501

protected:
    void contentsMousePressEvent(QMouseEvent* e);
    void contentsMouseReleaseEvent(QMouseEvent* e);
    void contentsMouseMoveEvent(QMouseEvent* e);
    void drawContents(QPainter* p, int cx, int cy, int cw, int ch);

private:
    DrawPad* m_pDrawPad;
    QList<Page> m_pages;
};

#endif // DRAWPADCANVAS_H
