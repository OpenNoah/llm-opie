// HBBookSelector: the first window, the packages (*.ssl) found on the card and the user disk as icons.
// A relative of the class in HandBookcase.

#ifndef HBBOOKSELECTOR_H
#define HBBOOKSELECTOR_H

#include "readpublic.h"
#include <iostream>
#include "nk2window.h"
#include "nk2config.h"

class QIconView;
class QIconViewItem;
class NK2SkinButton;
class RCMainWindow;

class HBBookSelector : public NK2Window
{
    Q_OBJECT
public:
    HBBookSelector(QWidget *parent = 0, const char *name = 0);
    ~HBBookSelector();

    QString currentPackage() const;

public slots:
    void procIconViewItemClicked(QIconViewItem *item);
    void addOnePackage(const QString &file);

private slots:
    void refreshPackages();
    void delPackage();
    void loadData();

protected:
    virtual void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    void initIconView();
    bool addPackageToView(const QString &file);

    NK2SkinButton *m_btnRefresh;    // +224
    NK2SkinButton *m_btnDelete;     // +228
    QIconView *m_iconView;          // +232
    void *m_unused;                 // +236
    NK2Config m_config;             // +240 datapacks.conf: PACK_NUM, PACK0..
    QString m_curPackage;           // +268
    RCMainWindow *m_mainWindow;     // +272
};

#endif
