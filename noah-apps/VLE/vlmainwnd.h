#ifndef VLMAINWND_H
#define VLMAINWND_H

/* VLMainWnd — the 电学实验室 (Electricity Lab, VLE) suite main window.
 * Decoded from the vendor bin/VLE in round 3b (2026-12-16); analysis in
 * np1501/notes/16-vle.md §12. Chain: VLMainWnd : NK2Dialog : NMQDialog :
 * QDialog + NMTitleButtonsInterface.
 *
 * Members (vendor offsets): +248 QListView* (the recent-files view —
 * loadRecent's opening vtable[139] call = a QListView clear-family
 * virtual), +252 VLPkgBrowser* (lazy, in procOpenAllClick; virtual-
 * deleted in dtor + procOpenAllClick), +256 QString (the package path).
 *
 * Ctor2 (0x4c9d1c): (const char* path, QWidget* parent, const char*
 * name) — the mangled S1_ = PKc (the vendor's gcc substitutes the
 * first param; an earlier reading as QWidget* was wrong — notes §12h).
 * path arrives GBK-encoded (codecForName("GBK")->toUnicode → +256).
 *
 * Fidelity: ctor1/ctor2/dtor/closeEvent/procDirectLoadFile/
 * procFlashHelpClick/procNewClick/procOpenAllClick/loadRecent are
 * instruction-level decoded (loadRecent: the per-item string→field
 * order pending); initUI/procRecentClicked are call-flow decoded
 * (register-level detail pending — see notes §12e/§12g/§15) and marked
 * APPROXIMATE in the .cpp. */

#include "nk2dialog.h"
#include "vldeps.h"

#include <qstring.h>

class QListView;
class QListViewItem;

class VLMainWnd : public NK2Dialog
{
    Q_OBJECT
public:
    VLMainWnd(const char *path, QWidget *parent, const char *name);
    VLMainWnd(QWidget *parent = 0, const char *name = 0);
    ~VLMainWnd();

    void initUI();
    void loadRecent();

protected:
    virtual void closeEvent(QCloseEvent *);

public slots:   /* the vendor's shared meta-string table @0x5d3cdc lists
                   exactly these five as VLMainWnd's slots */
    void procNewClick();
    void procOpenAllClick();
    void procFlashHelpClick();
    void procRecentClicked(QListViewItem *);
    void procDirectLoadFile();

private:
    QListView     *m_recentView;   /* +248 */
    VLPkgBrowser  *m_pkgBrowser;   /* +252 */
    QString        m_path;         /* +256 */
};

#endif /* VLMAINWND_H */