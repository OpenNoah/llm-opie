#ifndef NMFULLSCREENDIALOG_H
#define NMFULLSCREENDIALOG_H

#include <nmqdialog.h>

// A dialog over the whole screen, without a title bar
class NMFullscreenDialog : public NMQDialog
{
    Q_OBJECT
public:
    NMFullscreenDialog(QWidget *parent = 0, const char *name = 0, bool modal = TRUE, WFlags f = 0, bool hasTaskBar = false);

protected:
    bool event(QEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
#ifdef NOAH_HOST_PORT
    void keyPressEvent(QKeyEvent *e);   // letters from the keyboard, as if written
#endif

protected slots:
    virtual void openHelp();
};

#endif
