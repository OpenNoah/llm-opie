// NK2_PlayWindow: plays the film of an examination paper in a package with neplayer.

#ifndef NK2PLAYWINDOW_H
#define NK2PLAYWINDOW_H

#include <qdialog.h>

class QLabel;

class NK2_PlayWindow : public QDialog
{
    Q_OBJECT
public:
    NK2_PlayWindow(const QString &path, long offset, long size, QWidget *parent = 0, const char *name = 0);
    static void play(const char *path, int offset, int size, QWidget *parent, const char *name = 0);
    void play();

protected:
    void showEvent(QShowEvent *e);
    void timerEvent(QTimerEvent *e);

private:
    // RE: nothing creates this window any more
    QString m_path;
    long m_offset;
    long m_size;
    QLabel *m_label;
};

#endif
