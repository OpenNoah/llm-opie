// The canvas of a drawing: computes and draws all objects into a pixmap and shows it.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <semaphore.h>

#include <qgfx_qws.h>
#include <qpainter.h>
#include <qscrollview.h>

#include "dmsbaseattribute.h"
#include "dmscanvas.h"
#include "dmsglobals.h"
#include "dmsvariables.h"
#include "mainwindow.h"

sem_t eventSem;

DMSCanvas::~DMSCanvas()
{
    m_pCanvas = 0;
    if (m_168)
        m_168->end();
    if (m_164) {
        delete m_164;
        m_164 = 0;
    }
    if (m_168) {
        delete m_168;
        m_168 = 0;
    }
    sem_destroy(&eventSem);
}

DMSCanvas::DMSCanvas(int w, int h)
    : QCanvas(w, h)
{
    m_180 = 0;
#ifndef __mips__
    m_172 = m_176 = 0;          // read by update() before setSize()
#endif
    CreatePixmap();
    sem_init(&eventSem, 0, 1);
}

DMSCanvas::DMSCanvas(QPixmap pixmap, int h, int v, int tilewidth, int tileheight)
    : QCanvas(pixmap, h, v, tilewidth, tileheight)
{
    m_180 = 0;
#ifndef __mips__
    m_172 = m_176 = 0;          // read by update() before setSize()
#endif
    CreatePixmap();
    sem_init(&eventSem, 0, 1);
}

DMSCanvas::DMSCanvas(QObject *parent, const char *name)
    : QCanvas(parent, name)
{
    m_180 = 0;
#ifndef __mips__
    m_172 = m_176 = 0;          // read by update() before setSize()
#endif
    CreatePixmap();
    m_132.setAutoDelete(false);
    sem_init(&eventSem, 0, 1);
}

void DMSCanvas::UpdatePixmap()
{
    bitBlt(m_180->viewport(), 0, 0, m_164);
}

void DMSCanvas::update()
{
    sem_wait(&eventSem);
    QListIterator<DMSBaseAttribute> it(m_132);
    for (DMSBaseAttribute *p = it.toFirst(); p; p = ++it) {
        if (ComputeAll || p->getModified()) {
            p->compute();
            p->setModified(false);
        }
        if ((p->getRTTI() & 0xff00) == 0xa00)
            ((DMSVariables *)p)->execStat();
    }
    ComputeAll = 0;
    m_168->fillRect(0, 0, m_172, m_176, QBrush(Qt::white));
    drawArea(QRect(0, 0, m_172, m_176), m_168, true);
    bitBlt(m_180->viewport(), 0, 0, m_164);
    if (!bCartoonUpdate && m_pMainWin)
        m_pMainWin->UpdateTitlebar();
    bCartoonUpdate = false;
    sem_post(&eventSem);
}

void DMSCanvas::AddUpdateItem(const DMSBaseAttribute *item)
{
    if (!InList(item))
        m_132.append(item);
}

int DMSCanvas::InList(const DMSBaseAttribute *item)
{
    QListIterator<DMSBaseAttribute> it(m_132);
    for (DMSBaseAttribute *p = it.toFirst(); p; p = ++it) {
        if (item == p)
            return 1;
    }
    return 0;
}

void DMSCanvas::RemoveUpdateItem(const DMSBaseAttribute *item)
{
    m_132.remove(item);
}

void DMSCanvas::CreatePixmap()
{
    m_164 = new QPixmap(gScreenWidth, gScreenHeight, qt_screen->depth());
    m_164->fill(Qt::white);
    m_168 = new QPainter;
    m_168->begin(m_164);
}

void DMSCanvas::setSize(int w, int h)
{
#ifdef NOAH_HOST_PORT
    // a host window can be larger than the screen
    if (m_164 && (w > m_164->width() || h > m_164->height())) {
        sem_wait(&eventSem);
        const int width = QMAX(w, m_164->width());
        const int height = QMAX(h, m_164->height());
        m_168->end();
        m_164->resize(width, height);
        m_164->fill(Qt::white);
        m_168->begin(m_164);
        QCanvas::resize(width, height);
        ComputeAll = 1;         // curves reach to the new edge
        sem_post(&eventSem);
    }
#endif
    m_172 = w;
    m_176 = h;
}

QPainter *DMSCanvas::getDMSPainter()
{
    return m_168;
}

QPixmap *DMSCanvas::getDMSPixmap()
{
    return m_164;
}
