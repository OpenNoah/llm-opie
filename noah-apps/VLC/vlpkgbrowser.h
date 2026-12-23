#ifndef VLPKG_BROWSER_H
#define VLPKG_BROWSER_H

#include "vldeps.h"        /* NK2Dialog, NK2Config */

class QIconViewItem;
class QIconView;
class QShowEvent;

class VLPkgBrowser : public NK2Dialog
{
    Q_OBJECT
public:
    VLPkgBrowser(QWidget* parent, const char* name = 0);
    ~VLPkgBrowser();

public slots:
    void procTitleButtonClicked();
    void procSearchPkg();

private slots:
    void procLoadPkg();
    void procIconViewItemClicked(QIconViewItem*);
    void addOnePackage(const QString&);
    void showFileBrowser();
    void toProcSearchPkg();

protected:
    void showEvent(QShowEvent*);

private:
    void initUI();
    void initIconView();
    void initTitleWidgets();
    int  addPackageToView(const QString&);
    void loadPkgFromConfig();

    QWidget*    m_ownButton;  /* vendor +236 — procTitleButtonClicked's
                                 comparison target */
    QIconView*  m_iconView;   /* vendor +240 — initUI: new(196)
                                 QIconView(this, 0, 0), move(0,0),
                                 setFixedSize(320, 214) */
    NK2Config   m_config;
    NK2Dialog*  m_nested;     /* vendor +272 — showFileBrowser execs it,
                                 D0s it on non-accept, clears it */
    unsigned char m_flag276;
};

#endif /* VLPKG_BROWSER_H */