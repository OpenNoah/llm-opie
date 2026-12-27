/* Plays the film of a pack that explains how to get an activation code. */
#ifndef REGHELPWINDOW_H
#define REGHELPWINDOW_H

#include <qdialog.h>

class CReadZip;
class QLabel;

class RegCHelpWindow : public QDialog
{
    Q_OBJECT

public:
    RegCHelpWindow(CReadZip *zip, QWidget *parent = 0, const char *name = 0);

    /* By the running player instead of the window */
    static void help(CReadZip *zip, QWidget *parent = 0, const char *name = 0);

protected:
    void timerEvent(QTimerEvent *e);
    void play();
    void showEvent(QShowEvent *e);

private:
    CReadZip *m_zip;
    int m_offset;
    int m_size;
    QLabel *m_label;
};

#endif
