// CMovieScreen: plays a moving picture file (libtutorship.so).
// After the class MovieScreen of Qt 2.3.10's examples/movies/main.cpp (an example program that may be used without limitation).
#include "cmoviescreen.h"

#include <qpainter.h>

CMovieScreen::CMovieScreen(QString f, QWidget *parent, const char *name)
    : QFrame(parent, name), movie(f), file(f)
{
    movie.connectUpdate(this, SLOT(movieUpdated(const QRect&)));
}

void CMovieScreen::setFileName(QString &f)
{
    movie = QMovie(f);
}

void CMovieScreen::drawContents(QPainter *p)
{
    QPixmap pm = movie.framePixmap();
    QRect r = contentsRect();
    if (!pm.isNull())
        p->drawPixmap((r.width() - pm.width()) / 2, (r.height() - pm.height()) / 2, pm);
}

void CMovieScreen::movieUpdated(const QRect &area)
{
    QRect r = contentsRect();
    if (r.size() != movie.framePixmap().size())
        repaint(r);
    else
        // RE: vendor (and Qt's example): r.x() where r.y() is meant
#ifdef __mips__
        repaint(area.x() + r.x(), area.y() + r.x(), area.width(), area.height());
#else
        repaint(area.x() + r.x(), area.y() + r.y(), area.width(), area.height());
#endif
}
