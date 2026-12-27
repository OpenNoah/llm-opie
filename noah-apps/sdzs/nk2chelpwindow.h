// NK2CHelpWindow: plays the demonstration film in a package with neplayer.

#ifndef NK2CHELPWINDOW_H
#define NK2CHELPWINDOW_H

#include <qdialog.h>

class QLabel;

class NK2CHelpWindow : public QDialog
{
    Q_OBJECT
public:
    NK2CHelpWindow(const QString &path, QWidget *parent = 0, const char *name = 0);
    static void help(const char *path, QWidget *parent, const char *name = 0);
    void play();

protected:
    void showEvent(QShowEvent *e);
    void timerEvent(QTimerEvent *e);

private:
    // RE: nothing creates this window any more
    QString m_path;
    int m_offset;
    int m_size;
    QLabel *m_label;
};

#endif
