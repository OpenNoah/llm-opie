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
 * Vendor quirk (ctor2): the mangled third parameter is S1_ = P7QWidget
 * (same type as param2), but the body passes it to NK2Dialog's const
 * char* name slot — type-confused in the vendor binary (dead path; the
 * name reaches NMQDialog/QObject::setObjectName as a QWidget*).
 * Reproduced with the vendor's declared type.
 *
 * Fidelity: ctor1/ctor2/dtor/closeEvent/procDirectLoadFile/
 * procFlashHelpClick/procNewClick/procOpenAllClick are instruction-level
 * decoded; initUI/loadRecent/procRecentClicked are call-flow decoded
 * (register-level detail pending — see notes §12e/§12g) and marked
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
    VLMainWnd(const char *path, QWidget *parent, QWidget *third);
    VLMainWnd(QWidget *parent = 0, const char *name = 0);
    ~VLMainWnd();

    void initUI();
    void loadRecent();
    void procDirectLoadFile();

protected:
    virtual void closeEvent(QCloseEvent *);

public slots:
    void procNewClick();
    void procOpenAllClick();
    void procFlashHelpClick();
    void procRecentClicked(QListViewItem *);

private:
    QListView     *m_recentView;   /* +248 */
    VLPkgBrowser  *m_pkgBrowser;   /* +252 */
    QString        m_path;         /* +256 */
};

#endif /* VLMAINWND_H */