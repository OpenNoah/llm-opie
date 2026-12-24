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

#include "page.h"

const int PAGE_BACKUPS = 9;

Page::Page()
{
    m_title = "";
    m_lastModified = QDateTime::currentDateTime();
    m_pPixmap = new QPixmap();
    m_pPixmap->setOptimization(QPixmap::NoOptim); // np1501

    m_backHistory.setAutoDelete(true);
    m_forwardHistory.setAutoDelete(true);
}

// np1501
Page::Page(QString fileName)
{
    m_title = fileName;
    m_lastModified = QDateTime::currentDateTime();
    m_pPixmap = new QPixmap(fileName);
    m_pPixmap->setOptimization(QPixmap::NoOptim);

    m_backHistory.setAutoDelete(true);
    m_forwardHistory.setAutoDelete(true);
}

Page::Page(QString title, int w, int h)
{
    m_title = title;
    m_lastModified = QDateTime::currentDateTime();
    m_pPixmap = new QPixmap(w, h);
    m_pPixmap->setOptimization(QPixmap::NoOptim); // np1501

    m_backHistory.setAutoDelete(true);
    m_forwardHistory.setAutoDelete(true);
}

Page::Page(QString title, const QSize& size)
{
    m_title = title;
    m_lastModified = QDateTime::currentDateTime();
    m_pPixmap = new QPixmap(size);
    m_pPixmap->setOptimization(QPixmap::NoOptim); // np1501

    m_backHistory.setAutoDelete(true);
    m_forwardHistory.setAutoDelete(true);
}

Page::~Page()
{
    delete m_pPixmap;
    m_backHistory.clear(); // np1501
    m_forwardHistory.clear();
}

QString Page::title() const
{
    return m_title;
}

QDateTime Page::lastModified() const
{
    return m_lastModified;
}

QPixmap* Page::pixmap() const

{
    return m_pPixmap;
}

void Page::setTitle(QString title)
{
    m_title = title;
}

void Page::setLastModified(QDateTime lastModified)
{
    m_lastModified = lastModified;
}

bool Page::undoEnabled()
{
    return (!m_backHistory.isEmpty());
}

bool Page::redoEnabled()
{
    return (!m_forwardHistory.isEmpty());
}

void Page::backup()
{
    setLastModified(QDateTime::currentDateTime());

    while (m_backHistory.count() >= (PAGE_BACKUPS + 1)) {
        m_backHistory.removeFirst();
    }

    m_backHistory.append(new QPixmap(*m_pPixmap));
    m_forwardHistory.clear();
}

// np1501: a new picture for the page; the undo list gets a copy of it
void Page::setCurrentPixmap(QPixmap* pixmap)
{
    setLastModified(QDateTime::currentDateTime());

    while (m_backHistory.count() >= (PAGE_BACKUPS + 1)) {
        m_backHistory.removeFirst();
    }

    m_backHistory.append(new QPixmap(*pixmap));
    m_forwardHistory.clear();
    delete m_pPixmap;
    m_pPixmap = new QPixmap(*pixmap);
}

void Page::redo()
{
    m_backHistory.append(new QPixmap(*m_pPixmap));
    delete m_pPixmap; // np1501
    m_pPixmap = new QPixmap(*(m_forwardHistory.last()));
    m_pPixmap->setOptimization(QPixmap::NoOptim); // np1501
    m_forwardHistory.removeLast();
}

void Page::undo()
{
    if (!m_backHistory.last()) // np1501
        return;

    m_forwardHistory.append(new QPixmap(*m_pPixmap));
    delete m_pPixmap; // np1501
    m_pPixmap = new QPixmap(*(m_backHistory.last()));
    m_pPixmap->setOptimization(QPixmap::NoOptim); // np1501
    m_backHistory.removeLast();
}

void Page::comeback()
{
}
