#include "msmovieplayer.h"
#include <qsound.h>
#include <qtimer.h>
#include <qpixmap.h>

MSMoviePlayer::MSMoviePlayer(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
    m_iLoop = -1;
    m_pSound = 0;
}

MSMoviePlayer::~MSMoviePlayer()
{
}

void MSMoviePlayer::loadMovie(QString file, int loop)
{
    m_movie = QMovie(file);
    m_iLoop = loop;
    playMovieInTime(20);
}

void MSMoviePlayer::playMovieInTime(int msec)
{
    QTimer::singleShot(msec, this, SLOT(playMovie()));
}

void MSMoviePlayer::loadImage(QString file)
{
    QPixmap pm(file);
    setPixmap(pm);
}

void MSMoviePlayer::loadSound(const QString &file)
{
    if (m_pSound)
        delete m_pSound;
    m_pSound = new QSound(file, this);
    qDebug("sound loaded.");
}

void MSMoviePlayer::onStatus(int status)
{
    if (status == QMovie::EndOfLoop)
        playSound();
}

void MSMoviePlayer::playSound()
{
    if (QSound::available()) {
        if (m_pSound)
            m_pSound->play();
        else
            qDebug("Null sound");
    } else
        qDebug("no sound available.");
}

void MSMoviePlayer::mouseReleaseEvent(QMouseEvent *e)
{
    if (rect().contains(e->pos()))
        emit clicked();
}

void MSMoviePlayer::playMovie()
{
    setMovie(m_movie);
}
