// HBBookSelector: the main window, an icon view of the book packs (*.ssl) found on the
// storage card and the user disk. Clicking a pack opens it in HBMainWindow.
//
// Reconstructed from the HandBookcase binary. Function names are the vendor's (dynamic
// symbols); member and parameter names and the names of the unreferenced functions ours.

#ifndef HBBOOKSELECTOR_H
#define HBBOOKSELECTOR_H

#include "nk2window.h"
#include "nk2config.h"
#include "hbpublic.h"

class QIconView;
class QIconViewItem;
class NK2SkinButton;
class HBMainWindow;

class HBBookSelector : public NK2Window
{
    Q_OBJECT
public:
    HBBookSelector(QWidget *parent = 0, const char *name = 0);
    // Unreferenced in the vendor binary: opens the pack file directly (procDirectPackage).
    HBBookSelector(const char *file, QWidget *parent, const char *name = 0);
    ~HBBookSelector();

    // Opens the pack file in HBMainWindow as the application's main widget (the
    // command-line start). Returns 0 when the pack cannot be loaded.
    static int directShowMainWindow(const char *file);

    // Unreferenced in the vendor binary.
    QString currentPackage() const;

public slots:
    void procIconViewItemClicked(QIconViewItem *item);
    void addOnePackage(const QString &file);

private slots:
    void refreshPackages();
    void delPackage();
    void procDirectPackage();
    void loadData();
    void procOpenSelfIndexApp();

protected:
    virtual void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    void initIconView();
    bool addPackageToView(const QString &file);
    // Unreferenced in the vendor binary: adds the "self index" item.
    void addSelfIndexItem();
    bool showMainWindow(const QString &file);

    NK2SkinButton *m_btnRefresh;
    NK2SkinButton *m_btnDelete;
    QIconView *m_iconView;
    void *m_unused;                 // RE: +0xf4, never used
    NK2Config m_config;             // datapacks.conf: PACK_NUM, PACK0..
    QString m_curPackage;
    HBMainWindow *m_mainWindow;
    QString m_file;                 // the pack to open at start, or empty
};

#endif
