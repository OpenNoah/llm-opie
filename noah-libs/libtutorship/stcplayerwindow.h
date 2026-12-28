// Starts the player for a course in a pack (libtutorship.so).
#ifndef CPLAYERWINDOW_H
#define CPLAYERWINDOW_H

#include <qdialog.h>

class STCPlayerWindow : public QDialog
{
    Q_OBJECT
public:
    STCPlayerWindow(QString f, int o, int s, QWidget *parent = 0, const char *name = 0);

    static void play(const char *file, int offset, int size, QWidget *parent = 0, const char *name = 0);
    void play();

protected:
    void timerEvent(QTimerEvent *e);
    void showEvent(QShowEvent *e);

private:
    QString file;               // 168
    int offset;                 // 172
    int size;                   // 176
};

#endif
