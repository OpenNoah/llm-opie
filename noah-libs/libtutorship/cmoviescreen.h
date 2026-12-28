// Plays a moving picture file (libtutorship.so).
#ifndef CMOVIESCREEN_H
#define CMOVIESCREEN_H

#include <qframe.h>
#include <qmovie.h>
#include <qstring.h>

class CMovieScreen : public QFrame
{
    Q_OBJECT
public:
    CMovieScreen(QString f, QWidget *parent = 0, const char *name = 0);

    void setFileName(QString &f);

protected:
    void drawContents(QPainter *p);

private slots:
    void movieUpdated(const QRect &r);

private:
    QMovie movie;               // 188
    QString file;               // 192
};

#endif
