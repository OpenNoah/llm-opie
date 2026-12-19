/*
 * sysset.cpp: help menu, settings page, screenshot hint, system-key filter
 * (vendor TU ending at 0x5ebfe0). Only CaptureSysKey is reconstructed so far.
 */
#include <qapplication.h>
#include <qpixmap.h>
#include <qevent.h>
#include <dirent.h>
#include <string.h>

#include "sysset.h"
#include "pecommon.h"
#include "provisional.h"

bool G_saving_scr_file;

void CaptureSysKey::scan_engs_file()
{
    if (scanned)
        return;
    scanned = true;
    memset(used, 0, 50);

    DIR *dir;
    struct dirent *d;
    char hi, lo;
    int n;

    dir = opendir("/mnt/UsrDisk/学习/宠物创世纪/");
    if (dir == NULL)
        return;
    for (d = readdir(dir); d != NULL; d = readdir(dir)) {
        if (d->d_type != DT_REG && d->d_type != DT_LNK)
            continue;
        if (strlen(d->d_name) != 10)
            continue;
        if (strncmp("engs", d->d_name, 4) != 0)
            continue;
        if (strncmp(".png", d->d_name + 6, 4) != 0)
            continue;
        hi = d->d_name[4];
        lo = d->d_name[5];
        if (hi >= '0' && hi <= '9' && lo >= '0' && lo <= '9') {
            hi -= '0';
            lo -= '0';
            n = hi;
            n = n * 10;
            n = n + lo;
            n = n - 1;
            if (n < 50)
                used[n] = true;
        }
    }
    closedir(dir);
}

int CaptureSysKey::get_engs_file_no()
{
    if (scanned == false)
        scan_engs_file();
    for (int i = 0; i < 50; i++) {
        if (used[i] == false) {
            used[i] = true;
            return i;
        }
    }
    return -1;
}

bool CaptureSysKey::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyRelease) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Menu:
            if (G_saving_scr_file)
                return true;
            QWidget *w;
            w = qApp->activeWindow();
            if (w != NULL && !G_avi_playing) {
                QPixmap pix = QPixmap::grabWindow(w->winId());
                CaptureHintWnd *hint = new CaptureHintWnd(&pix, get_engs_file_no(), 0, 0,
                                                          true, WStyle_Customize);
                hint->exec();
            }
            return true;
        default:
            return QObject::eventFilter(o, e);
        }
    } else if (e->type() == QEvent::KeyPress) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Menu:
            return true;
        default:
            return QObject::eventFilter(o, e);
        }
    }
    return QObject::eventFilter(o, e);
}

CaptureSysKey::~CaptureSysKey()
{
}

CaptureSysKey::CaptureSysKey(QObject *parent, const char *name)
    : QObject(parent, name)
{
    if (parent != NULL)
        parent->installEventFilter(this);
    scanned = false;
}
