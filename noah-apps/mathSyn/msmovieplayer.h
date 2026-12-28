#ifndef MSMOVIEPLAYER_H
#define MSMOVIEPLAYER_H

#include <qlabel.h>
#include <qmovie.h>
#include <qstring.h>

class QMouseEvent;
class QSound;
class QWidget;

class MSMoviePlayer : public QLabel
{
    Q_OBJECT
public:
    MSMoviePlayer(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSMoviePlayer();
    virtual void mouseReleaseEvent(QMouseEvent *);
    void playSound();
    void loadSound(const QString &);
    void loadImage(QString);
    void playMovieInTime(int);
    void loadMovie(QString, int);

public slots:
    void onStatus(int);
    void playMovie();

signals:
    void clicked();

public:
    QMovie m_movie;
    QSound *m_pSound;
    int m_iLoop;
};

#endif
