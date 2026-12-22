// NK2PlayWnd: starts the media player (neplayer) on a file. The static play() asks the
// launcher to run it; the window ("Opening player...") forks and execs it directly.
//
// Reconstructed from the HandBookcase binary. The class has no destructor of its own
// (the implicit one is emitted with the vtable, in the moc object).

#ifndef NK2PLAYWND_H
#define NK2PLAYWND_H

#include <qdialog.h>
#include <qstring.h>

class NK2PlayWnd : public QDialog
{
    Q_OBJECT
public:
    // Plays file from start to end (the player's two numeric arguments).
    static void play(const char *file, unsigned long start, unsigned long end,
                     QWidget *parent = 0, const char *name = 0);

    NK2PlayWnd(const QString &file, unsigned long start, unsigned long end,
               QWidget *parent = 0, const char *name = 0);

    void play();

protected:
    void timerEvent(QTimerEvent *e);

private:
    QString m_file;
    unsigned long m_start;
    unsigned long m_end;
};

#endif // NK2PLAYWND_H
