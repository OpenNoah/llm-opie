/* photoscreen.cpp - see photoscreen.h */
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <qpainter.h>
#include <qtimer.h>
#include "nm_map.h"
#include "photoscreen.h"

#define DURATION 1000                   /* of a transition, ms */
#define TURNS 1000                      /* its steps */

PhotoScreen::PhotoScreen()
    : QWidget(0, "PhotoScreen", WResizeNoErase | WRepaintNoErase), done(0), last(-1),
      playing(false), moving(false), random(false), effects(false), seconds(2)
{
    setCaption(QObject::tr("photo"));
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    setBackgroundMode(NoBackground);
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(tick()));
    srand(time(0));
}

void PhotoScreen::open(const QWidget *opener, const QString &k, const QString &f)
{
    timer->stop();
    moving = false;
    key = k;
    file = f;
    load();
    if (opener->width() > 320 || opener->height() > 214) {
        resize(opener->size());
        show();
    } else
        showMaximized();
    raise();
    setActiveWindow();
    setFocus();
    compose(shown);
    repaint(false);
}

void PhotoScreen::showPicture(const QWidget *opener, const QString &k, const QString &f)
{
    playing = false;
    open(opener, k, f);
}

void PhotoScreen::play(const QWidget *opener, const QString &k, const QString &f,
                       bool rnd, bool eff, int sec)
{
    playing = true;
    random = rnd;
    effects = eff;
    seconds = QMAX(sec, 1);
    open(opener, k, f);
    timer->start(seconds * 1000, true);
}

void PhotoScreen::load()
{
    picture = QImage(file);
    if (!picture.isNull())
        picture = picture.convertDepth(32);
}

// The next or the previous picture, without a transition
void PhotoScreen::step(int by)
{
    if (key.isNull() || !NM_Map::count())
        return;
    file = by > 0 ? NM_Map::nextImage(&key) : NM_Map::preImage(&key);
    load();
    moving = false;
    compose(shown);
    repaint(false);
    if (playing)
        timer->start(seconds * 1000, true);
}

// The picture in the middle, as large as the window allows, on black
void PhotoScreen::compose(QImage &to) const
{
    const int w = QMAX(width(), 1), h = QMAX(height(), 1);
    to.create(w, h, 32);
    to.fill(0);
    if (picture.isNull())
        return;
    double f = QMIN((double)w / picture.width(), (double)h / picture.height());
    const int pw = QMIN(QMAX((int)(f * picture.width() + 0.5), 1), w);
    const int ph = QMIN(QMAX((int)(f * picture.height() + 0.5), 1), h);
    const QImage img = pw == picture.width() && ph == picture.height()
                       ? picture : picture.smoothScale(pw, ph);
    const bool alpha = picture.hasAlphaBuffer();
    for (int y = 0; y < ph; y++) {
        const QRgb *s = (const QRgb *)img.scanLine(y);
        QRgb *d = (QRgb *)to.scanLine((h - ph) / 2 + y) + (w - pw) / 2;
        for (int x = 0; x < pw; x++) {
            const int a = alpha ? qAlpha(s[x]) : 255;
            d[x] = qRgb(qRed(s[x]) * a / 255, qGreen(s[x]) * a / 255, qBlue(s[x]) * a / 255);
        }
    }
}

// When every point gets the new picture, for the twelve transitions of the
// device (effects.c, show_one_bmp())
void PhotoScreen::order(int mode)
{
    const int w = next.width(), h = next.height();
    when.resize(w * h);
    const double diagonal = sqrt((double)w * w + (double)h * h) / 2;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const double dx = x + 0.5 - w / 2.0, dy = y + 0.5 - h / 2.0;
            const double nx = dx / (w / 2.0), ny = dy / (h / 2.0);      // -1 .. 1
            double t = 0;
            switch (mode) {
            case 0:                     // lines from the top
                t = (ny + 1) / 2;
                break;
            case 1:                     // from the bottom
                t = (1 - ny) / 2;
                break;
            case 2:                     // columns from the left
                t = (nx + 1) / 2;
                break;
            case 3:                     // from the right
                t = (1 - nx) / 2;
                break;
            case 4:                     // a line that turns, from the upper left corner
            case 9: {                   // from the lower left
                const double v = mode == 4 ? ny : -ny;
                if (fabs(nx) < fabs(v))
                    t = (1 - nx / v) / 4;
                else
                    t = 0.5 + (nx ? 1 + v / nx : 1) / 4;
                break;
            }
            case 5:                     // the middle grows
                t = QMAX(fabs(nx), fabs(ny));
                break;
            case 6:                     // the old picture shrinks
                t = 1 - QMAX(fabs(nx), fabs(ny));
                break;
            case 7:                     // a circle grows
                t = sqrt(dx * dx + dy * dy) / diagonal;
                break;
            case 8:                     // the old picture shrinks to a circle
                t = 1 - sqrt(dx * dx + dy * dy) / diagonal;
                break;
            case 10:                    // a ray that grows in four turns
            case 11: {                  // to the other side
                double a = atan2(mode == 10 ? dy : -dy, dx) / (2 * M_PI);       // turns
                if (a < 0)
                    a += 1;
                const double least = sqrt(dx * dx + dy * dy) / diagonal * 4;
                if (a < least)
                    a += ceil(least - a);
                t = a / 5;
                break;
            }
            }
            when[y * w + x] = (ushort)QMIN(QMAX((int)(t * TURNS), 0), TURNS - 1);
        }
}

void PhotoScreen::begin()
{
    if (!NM_Map::count()) {
        close();
        return;
    }
    if (random) {
        const int count = NM_Map::count();
        int number = rand() % count;
        if (number == key.toInt())
            number = (number + 1) % count;
        key = QString::number(number);
        file = NM_Map::getMap()->find(number).data();
    } else
        file = NM_Map::nextImage(&key);
    load();
    emit nextShown();
    compose(next);
    if (!effects) {
        shown = next.copy();
        repaint(false);
        timer->start(seconds * 1000, true);
        return;
    }
    int mode = rand() % 12;
    if (mode == last)
        mode = (mode + 1) % 12;
    last = mode;
    order(mode);
    done = 0;
    moving = true;
    since.start();
    timer->start(20, true);
}

void PhotoScreen::tick()
{
    if (!playing)
        return;
    if (!moving) {
        begin();
        return;
    }
    const int now = QMIN(since.elapsed() * TURNS / DURATION, TURNS);
    const int n = next.width() * next.height();
    const QRgb *s = (const QRgb *)next.bits();
    QRgb *d = (QRgb *)shown.bits();
    const ushort *w = when.data();
    for (int i = 0; i < n; i++)
        if (w[i] < now && w[i] >= done)
            d[i] = s[i];
    done = now;
    repaint(false);
    moving = now < TURNS;
    timer->start(moving ? 20 : seconds * 1000, true);
}

void PhotoScreen::paintEvent(QPaintEvent *)
{
    if (shown.isNull())
        return;
    pm.convertFromImage(shown);
    bitBlt(this, 0, 0, &pm);
}

void PhotoScreen::resizeEvent(QResizeEvent *)
{
    if (moving) {                       // the new picture at once
        moving = false;
        timer->start(seconds * 1000, true);
    }
    compose(shown);
    repaint(false);
}

void PhotoScreen::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
    case Key_Menu:
    case Key_F12:
        close();
        break;
    case Key_Left:
    case Key_Up:
    case Key_Prior:
        step(-1);
        break;
    case Key_Right:
    case Key_Down:
    case Key_Next:
        step(1);
        break;
    default:
        e->ignore();
    }
}

void PhotoScreen::mouseDoubleClickEvent(QMouseEvent *)
{
    close();
}

void PhotoScreen::closeEvent(QCloseEvent *e)
{
    timer->stop();
    playing = moving = false;
    e->accept();
    emit finished(key, file);
}
