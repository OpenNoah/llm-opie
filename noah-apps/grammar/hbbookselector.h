// HBBookSelector: the first window, the packages (*.ssl) found on the card and the user disk as icons.
// A relative of the classes in HandBookcase and read.

#ifndef HBBOOKSELECTOR_H
#define HBBOOKSELECTOR_H

#include "readpublic.h"
#include <iostream>
#include "nk2window.h"
#include "nk2config.h"
#include <qtimer.h>

class QIconView;
class QIconViewItem;
class NK2SkinButton;
class RCMainWindow;

class HBBookSelector : public NK2Window
{
    Q_OBJECT
public:
    /* package: is opened at once */
    HBBookSelector(QWidget *parent = 0, const char *package = 0);
    ~HBBookSelector();

    QString currentPackage() const;

public slots:
    void procIconViewItemClicked(QIconViewItem *item);
    void addOnePackage(const QString &file);

private slots:
    void processOneStepA();             // opens the package of the command line
    void refreshPackages();
    void delPackage();
    void loadData();

protected:
    void showEvent(QShowEvent *e);
    virtual void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    void initIconView();
    bool addPackageToView(const QString &file);

    NK2SkinButton *m_btnRefresh;    // +224
    NK2SkinButton *m_btnDelete;     // +228
    char m_package[256];            // +232 the package of the command line
    QIconView *m_iconView;          // +488
    void *m_unused;                 // +492
    NK2Config m_config;             // +496 datapacks.conf: PACK_NUM, PACK0..
    QString m_curPackage;           // +524
    bool m_first;                   // +528 not shown yet
    QTimer m_timer;                 // +532
    RCMainWindow *m_mainWindow;     // +576
};

#endif
