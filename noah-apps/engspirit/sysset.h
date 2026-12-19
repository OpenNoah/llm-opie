/*
 * sysset.h: help menu, settings page, screenshot hint and the system-key
 * filter (vendor TU ..0x5ebfe0, moc TU 0x6aa174..0x6aba64; moc class order
 * MainHelpWnd, system_set, CaptureHintWnd, CaptureSysKey).
 *
 * Only CaptureSysKey is reconstructed so far; the other three are declared in
 * provisional.h.
 */
#ifndef SYSSET_H
#define SYSSET_H

#include <qobject.h>

/*
 * CaptureSysKey: application-wide event filter (installed on the
 * QPEApplication by main). The Menu key saves a screenshot of the active
 * window as <game dir>/engsNN.png through CaptureHintWnd; NN is the first
 * free number 01..50 (the directory is scanned once).
 * size 88
 */
class CaptureSysKey : public QObject
{
    Q_OBJECT
public:
    CaptureSysKey(QObject *parent, const char *name);
    ~CaptureSysKey();
    void scan_engs_file();
    int get_engs_file_no();
protected:
    bool eventFilter(QObject *o, QEvent *e);
private:
    bool scanned;                   /* +0x24 */
    bool used[50];                  /* +0x25 used[n-1]: engsNN.png exists or is taken */
};

#endif
