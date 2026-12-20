/*
 * qpianokey.cpp: QPianoKey, the piano keyboard widget of the piano word
 * game (vendor TU 0x5a7210..0x5a87c0). The TU starts with the static
 * initialiser of arrPosKey (0x5a7210).
 */
#include "qpianokey.h"
#include "qpetsoundplayer.h"

#include <qpixmap.h>
#include <qpainter.h>
#include <qpen.h>
#include <qfont.h>
#include <qcolor.h>
#include <qrect.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MUSICIAN_DIR "/mnt/Data/pe/icons/Musician/"

/* The top-left corners of QPianoKey's 8 keys. */
QPoint QPianoKey::arrPosKey[8] = {
    QPoint(41, 11), QPoint(71, 11), QPoint(100, 11), QPoint(128, 11),
    QPoint(156, 11), QPoint(186, 11), QPoint(215, 11), QPoint(244, 11)
};

QPianoKey::QPianoKey(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    InitUI();
    ClearAll();
    QPetSoundPlayer::StopPlay();
}

void QPianoKey::ClearAll()
{
    memset(key_text, 0, sizeof(key_text));
}

QPianoKey::~QPianoKey()
{
    QPetSoundPlayer::StopPlay();
    for (unsigned int i = 0; i < 8; i++) {
        delete key_pix[i];
    }
}

void QPianoKey::paintKey()
{
    QPixmap pm(*backgroundPixmap());
    QPainter p(&pm);
    p.setPen(QPen(QColor(236, 0, 140), 0, SolidLine));
    p.setFont(QFont(QString("noah"), 24, 75, false));
    for (unsigned int i = 0; i < 8; i++) {
        if (key_down[i])
            p.drawPixmap(arrPosKey[i], *key_pix[i]);
        QPoint pt = arrPosKey[i];
        pt.setX(pt.x() + 6);
        pt.setY(pt.y() + 59);
        if (key_text[i] != 0)
            p.drawText(pt, QString(QChar(key_text[i])));
    }
    bitBlt(this, 0, 0, &pm, 0, 0, pm.width(), pm.height(), CopyROP, false);
}

/* Put letter c on key n and random letters of the same case on the others;
 * a random letter equal to c is shifted by one so c appears once only. */
void QPianoKey::SetText(int n, char c)
{
    ClearAll();
    if (c != 0) {
        char base;
        if (islower(c))
            base = 'a';
        else
            base = 'A';
        srand(time(NULL));
        for (unsigned int i = 0; i < 8; i++) {
            char ch = (unsigned char)rand() / 26 + base;
            if (ch == c) {
                if (ch == base)
                    key_text[i] = base + 1;
                else
                    key_text[i] = ch - 1;
            } else {
                key_text[i] = ch;
            }
        }
        if (n >= 0 && n < sizeof(key_text))
            key_text[n] = c;
    }
}

void QPianoKey::InitUI()
{
    memset(key_down, 0, sizeof(key_down));
    for (int i = 0; i < 8; i++) {
        char path[256];
        sprintf(path, "%skey%d.png", MUSICIAN_DIR, i + 1);
        key_pix[i] = new QPixmap(QString(path));
        if (key_pix[i]->isNull())
            printf("Error Load Pixmap :%s\n", path);
    }
}

void QPianoKey::mousePressEvent(QMouseEvent *e)
{
    for (int i = 0; i < 8; i++) {
        QRect r(arrPosKey[i], key_pix[i]->size());
        if (r.contains(e->x(), e->y()))
            PianoKeyDown(i);
    }
    paintKey();
}

void QPianoKey::mouseReleaseEvent(QMouseEvent *e)
{
    memset(key_down, 0, sizeof(key_down));
    paintKey();
}

void QPianoKey::paintEvent(QPaintEvent *e)
{
    paintKey();
}

void QPianoKey::PianoKeyDown(int n)
{
    PlayPianoKey(n);
    key_down[n] = 1;
    if (key_text[n] != 0)
        emit OnPianoKey(n, QChar(key_text[n]));
}

void QPianoKey::PlayPianoKey(int n)
{
    char path[256];

    sprintf(path, MUSICIAN_DIR "钢琴游戏单音—%d.mp3", n + 1);
    printf("Play Drum Mp3:%s\n", path);
    QPetSoundPlayer::PlaySound(path, false);
}
