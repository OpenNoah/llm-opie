#include "qbtnbar.h"

#include <qimage.h>
#include <qpainter.h>
#include <stdio.h>
#include "mainwnd.h"

struct BUTTON
{
    PIXMAP_INDEX index;
    BTNSTATE state;
    int x, y, width, height;
    char normal[25];
    char pressed[25];
    char gray[25];
    char pressed2[25];
};

struct SKIN
{
    int id;
    char background[25];
    BUTTON button[PIXMAPS];
};

static SKIN skins[] = {
    { 0, "board.png",
      {
          { Play, Normal, 6, 19, 32, 32, "play.png", "play_clk.png", "play_gry.png", "" },
          { Pause, Normal, 6, 19, 32, 32, "pause.png", "pause_clk.png", "pause_gry.png", "" },
          { Stop, Gray, 41, 24, 22, 22, "stop.png", "stop_clk.png", "stop_gry.png", "" },
          { Previous, Normal, 69, 24, 22, 22, "previous.png", "previous_clk.png", "previous_gry.png", "" },
          { Next, Normal, 93, 24, 22, 22, "next.png", "next_clk.png", "next_gry.png", "" },
          { Open, Normal, 118, 23, 24, 24, "open.png", "open_clk.png", "open_gry.png", "" },
          { PartA, Normal, 168, 25, 18, 21, "A-B_A.png", "A-B_A_clk.png", "A-B_A_gry.png", "" },
          { PartB, Normal, 186, 25, 18, 21, "A-B_B.png", "A-B_B_clk.png", "A-B_B_gry.png", "" },
          { Volume, Normal, 208, 23, 24, 24, "volume.png", "volume_clk.png", "mute.png", "mute_clk.png" },
          { Hint, Pressed2, 0, 0, 0, 0, "", "", "", "" },
          { Progress, NoPicture, 5, 3, 310, 12, "progressbar.png", "progressbar_clk.png", "slider.png", "abpiont.png" },
          { VolumeBar, NoPicture, 233, 27, 83, 16, "volbar.png", "volbar_clk.png", "volslider.png", "" },
      } },
};

/* The states of the pictures in the states of the player */
static const BTNSTATE states[6][PIXMAPS] = {
    { Normal, Gray, Gray, Normal, Normal, Normal, Gray, Gray, Normal, Pressed2, Normal, NoPicture },
    { Gray, Normal, Normal, Normal, Normal, Normal, Normal, Gray, Normal, Pressed2, Normal, NoPicture },
    { Normal, Gray, Normal, Normal, Normal, Normal, Normal, Gray, Normal, Pressed2, Normal, NoPicture },
    { Gray, Normal, Normal, Normal, Normal, Normal, Gray, Gray, Normal, Pressed2, Normal, NoPicture },
    { Gray, Normal, Normal, Normal, Normal, Normal, Gray, Gray, Normal, Pressed2, Normal, NoPicture },
    { Gray, Gray, Gray, Gray, Gray, Gray, Gray, Gray, Normal, Pressed2, Normal, NoPicture },
};

QBtnBar::QBtnBar(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f), progress(this), volume(this)
{
    aPos = 0;
    bPos = 0;
    fileMax = 0;
    fileCurrent = 0;
    maximum = 0;
    stopped = false;
#ifndef __mips__
    hidden = false;             // Vendor bug: not set
#endif
    unused3 = false;
    state = MP4_STOP;
    gettimeofday(&lastTime, 0);
    connect(&progress, SIGNAL(sliderPressed()), this, SLOT(ProSliderPressed()));
    connect(&progress, SIGNAL(sliderReleased()), this, SLOT(ProSliderReleased()));
    connect(&volume, SIGNAL(valueChanged(int)), this, SLOT(VolSliderChangeVol(int)));
    progress.setEnable(false);
}

void QBtnBar::setProBarSkin(QString p, int s)
{
    skin = s;
    path = p;
    QPixmap part;
    QString file = path + skins[skin].background;
    QPixmap board(file);
    setBackgroundPixmap(board);
    QImage image = board.convertToImage();

    QRect r(skins[skin].button[VolumeBar].x, skins[skin].button[VolumeBar].y,
            skins[skin].button[VolumeBar].width, skins[skin].button[VolumeBar].height);
    volume.setGeometry(r);
    volume.setOrientation(Horizontal);
    part.convertFromImage(image.copy(r));
    volume.setBackgroundPixmap(part);
    volume.setRange(0, 99);
    QString normal(skins[skin].button[VolumeBar].normal);
    QString done(skins[skin].button[VolumeBar].pressed);
    QString slider(skins[skin].button[VolumeBar].gray);
    QString mark(skins[skin].button[VolumeBar].pressed2);
    if (!normal.isEmpty())
        normal = path + normal;
    if (!done.isEmpty())
        done = path + done;
    if (!slider.isEmpty())
        slider = path + slider;
    if (!mark.isEmpty())
        mark = path + mark;
    volume.setPixmap(normal, done, slider, mark, 0, 0);

    r = QRect(skins[skin].button[Progress].x, skins[skin].button[Progress].y,
            skins[skin].button[Progress].width, skins[skin].button[Progress].height);
    progress.setGeometry(r);
    progress.setOrientation(Horizontal);
    part.convertFromImage(image.copy(r));
    progress.setBackgroundPixmap(part);
    normal = skins[skin].button[Progress].normal;
    done = skins[skin].button[Progress].pressed;
    slider = skins[skin].button[Progress].gray;
    mark = skins[skin].button[Progress].pressed2;
    if (!normal.isEmpty())
        normal = path + normal;
    if (!done.isEmpty())
        done = path + done;
    if (!slider.isEmpty())
        slider = path + slider;
    if (!mark.isEmpty())
        mark = path + mark;
    progress.setPixmap(normal, done, slider, mark, 0, 0);
}

void QBtnBar::mousePressEvent(QMouseEvent *e)
{
    gettimeofday(&lastTime, 0);
    PIXMAP_INDEX index = calcPixmapIndex(e->x(), e->y());
    if (index >= PIXMAPS)
        return;
    switch (index) {
    case Hint:
    case Progress:
    case VolumeBar:
        return;
    case Play:
        index = (state == 0 || state == 2 || state == 6) ? Play : Pause;
        break;
    }
    BTNSTATE s;
    if (index == Volume)
        s = skins[skin].button[Volume].state == Normal ? Pressed : Pressed2;
    else {
        if (skins[skin].button[index].state == Gray)
            return;
        s = Pressed;
    }
    redrawbtn(index, s);
    emit pressed();
}

void QBtnBar::mouseReleaseEvent(QMouseEvent *e)
{
    PIXMAP_INDEX index = calcPixmapIndex(e->x(), e->y());
    if (index == PIXMAPS)
        return;
    if (index == Play)
        index = (state == 0 || state == 2 || state == 6) ? Play : Pause;
    if (index != Volume && skins[skin].button[index].state == Gray)
        return;
    switch (index) {
    case Play:
        if (!((mainWnd *)parent())->PlayMP4(PLAY_CURRENT))
            redrawbtn(index, skins[skin].button[Play].state);
        break;
    case Pause:
        ((mainWnd *)parent())->PauseMP4();
        break;
    case Stop:
        ((mainWnd *)parent())->playNext = false;
        ((mainWnd *)parent())->StopMP4(1);
        break;
    case Previous:
        ((mainWnd *)parent())->playNext = false;
        ((mainWnd *)parent())->PlayMP4(PLAY_PREVIOUS);
        redrawbtn(index, skins[skin].button[Previous].state);
        break;
    case Next:
        ((mainWnd *)parent())->playNext = false;
        ((mainWnd *)parent())->PlayMP4(PLAY_NEXT);
        redrawbtn(index, skins[skin].button[Next].state);
        break;
    case Open:
        ((mainWnd *)parent())->PlayMP4(PLAY_OPEN);
        redrawbtn(index, skins[skin].button[Open].state);
        break;
    case Volume:
        if (skins[skin].button[Volume].state == Gray)
            ((mainWnd *)parent())->setvolMute(false);
        else
            ((mainWnd *)parent())->setvolMute(true);
        break;
    case PartA:
        if (skins[skin].button[PartA].state == Gray)
            return;
        aPos = ((mainWnd *)parent())->readPlayPos();
        setABstate(false);
        break;
    case PartB:
        if (skins[skin].button[PartB].state == Gray)
            return;
        if (aPos > 0) {
            bPos = ((mainWnd *)parent())->readPlayPos();
            ((mainWnd *)parent())->setMP4playAB(aPos, bPos);
        }
        setABstate(false);
        break;
    case Hint:
    case Progress:
    case VolumeBar:
        return;
    }
    emit released();
}

void QBtnBar::setPlayState(mp4_status s)
{
    if (s >= 6)
        return;
    state = s;
    if (s == MP4_STOP)
        progress.setEnable(false);
    else
        progress.setEnable(true);
    for (int i = 0; i < PIXMAPS; i++) {
        switch (i) {
        case Play:
            if (state == 0 || state == 2 || state == 6) {
                skins[skin].button[Play].state = states[s][Play];
                redrawbtn(Play, skins[skin].button[Play].state);
            }
            break;
        case Pause:
            if (state != 0 && state != 2 && state != 6) {
                skins[skin].button[Pause].state = states[s][Pause];
                redrawbtn(Pause, skins[skin].button[Pause].state);
            }
            break;
        case Previous:
        case Next:
            setpn_btnState(fileMax, fileCurrent);
            break;
        case PartA:
        case PartB:
            setABstate(false);
            break;
        case Volume:
        case Hint:
        case Progress:
        case VolumeBar:
            break;
        default:
            if (states[s][i] != skins[skin].button[i].state) {
                skins[skin].button[i].state = states[s][i];
                redrawbtn((PIXMAP_INDEX)i, skins[skin].button[i].state);
            }
            break;
        }
    }
}

void QBtnBar::setpn_btnState(int max, int current)
{
    BTNSTATE previous, next;
    fileMax = max;
    fileCurrent = current;
    if (state == 3 || state == 5 || max == 0) {
        previous = Gray;
        next = Gray;
    } else if (current == 0) {
        previous = Gray;
        next = Normal;
    } else {
        previous = current < 2 ? Gray : Normal;
        next = current < max ? Normal : Gray;
    }
    skins[skin].button[Previous].state = previous;
    redrawbtn(Previous, previous);
    skins[skin].button[Next].state = next;
    redrawbtn(Next, next);
}

void QBtnBar::setMutestate(bool mute)
{
    BTNSTATE s = mute ? Gray : Normal;
    if (skins[skin].button[Volume].state != s) {
        skins[skin].button[Volume].state = s;
        redrawbtn(Volume, s);
    }
}

/* The buttons A and B and the marks in the progress bar; reset: forget the part */
void QBtnBar::setABstate(bool reset)
{
    BTNSTATE a, b;
    if (reset) {
        aPos = 0;
        bPos = 0;
        progress.resetABValue();
    }
    if (state == 2) {
        a = Gray;
        b = Gray;
    } else if (state == 0 || state == 3 || state == 5) {
        aPos = 0;
        bPos = 0;
        progress.resetABValue();
        a = Gray;
        b = Gray;
    } else if (aPos == 0 && bPos == 0) {
        a = Normal;
        b = Gray;
    } else if (aPos != 0 && bPos == 0) {
        progress.setABValue(aPos);
        a = Gray;
        b = Normal;
    } else {
        if (aPos < bPos) {
            progress.setABValue(bPos);
            a = Gray;
            b = Gray;
        } else {
            int pos = aPos;
            aPos = bPos;
            bPos = pos;
            progress.resetABValue();
            progress.setABValue(aPos);
            progress.setABValue(bPos);
            // Vendor bug: the states are not set
#ifndef __mips__
            a = Gray;
            b = Gray;
#endif
        }
    }
    if (skins[skin].button[PartA].state != a) {
        skins[skin].button[PartA].state = a;
        redrawbtn(PartA, a);
    }
    if (skins[skin].button[PartB].state != b) {
        skins[skin].button[PartB].state = b;
        redrawbtn(PartB, b);
    }
}

void QBtnBar::setScalestate(bool)
{
}

void QBtnBar::setGeometry(const QRect &r)
{
    place = r;
    setGeometry(r.x(), r.y(), r.width(), r.height());
}

void QBtnBar::paintEvent(QPaintEvent *)
{
    repaintbtn();
}

QBtnBar::~QBtnBar()
{
}

void QBtnBar::repaintbtn()
{
    for (int i = 0; i < PIXMAPS; i++) {
        BTNSTATE s = skins[skin].button[i].state;
        if (s != Pressed2 && s != NoPicture) {
            switch (i) {
            case Play:
                if (state == 0 || state == 2)
                    redrawbtn(Play, s);
                break;
            case Pause:
                if (state != 0 && state != 2)
                    redrawbtn(Pause, s);
                break;
            default:
                redrawbtn((PIXMAP_INDEX)i, s);
                break;
            }
        }
    }
}

void QBtnBar::redrawbtn(PIXMAP_INDEX index, BTNSTATE s)
{
    if (index >= PIXMAPS || hidden)
        return;
    QString file = path;
    switch (s) {
    case Normal:
        file += QString(skins[skin].button[index].normal);
        break;
    case Pressed:
        file += QString(skins[skin].button[index].pressed);
        break;
    case Gray:
        file += QString(skins[skin].button[index].gray);
        break;
    case Pressed2:
        file += QString(skins[skin].button[index].pressed2);
        break;
    }
    int x = skins[skin].button[index].x;
    int y = skins[skin].button[index].y;
    QPixmap pixmap(file);
    QPainter p(this);
    p.drawPixmap(QPoint(x, y), pixmap);
}

void QBtnBar::show()
{
    hidden = false;
    gettimeofday(&lastTime, 0);
    setGeometry(place.x(), place.y(), place.width(), place.height());
    QWidget::show();
}

void QBtnBar::hide()
{
    hidden = true;
    setGeometry(0, 240, 320, 0);
    QWidget::hide();
}

void QBtnBar::ProSliderReleased()
{
    if (state == 3 || state == 5)
        return;
    ((mainWnd *)parent())->setMP4playPos(progress.value());
    setProBarStop(false);
}

void QBtnBar::setProBarStop(bool stop)
{
    stopped = stop;
}

void QBtnBar::VolSliderChangeVol(int value)
{
    gettimeofday(&lastTime, 0);
    ((mainWnd *)parent())->Setvolume(value);
}

void QBtnBar::ProSliderPressed()
{
    gettimeofday(&lastTime, 0);
    setProBarStop(true);
}

void QBtnBar::setProBarMax(int max)
{
    progress.setRange(0, max);
    maximum = max;
}

void QBtnBar::setProBarVal(int value)
{
    if (state == 3 || state == 5 || stopped)
        return;
    progress.setLineStep(maximum / 100);
    progress.setValue(value);
}

void QBtnBar::setVolBarVal(int value)
{
    volume.setValue(value);
}

PIXMAP_INDEX QBtnBar::calcPixmapIndex(int x, int y)
{
    for (int i = 0; i < PIXMAPS; i++) {
        if (skins[skin].button[i].state == Pressed2 || skins[skin].button[i].state == NoPicture)
            continue;
        int left = skins[skin].button[i].x;
        int top = skins[skin].button[i].y;
        int w = skins[skin].button[i].width;
        int h = skins[skin].button[i].height;
        if (x > left && x < left + w && y > top && y < top + h)
            return (PIXMAP_INDEX)i;
    }
    return PIXMAPS;
}

// not called
void QBtnBar::empty1()
{
}

// not called
void QBtnBar::empty2()
{
}
