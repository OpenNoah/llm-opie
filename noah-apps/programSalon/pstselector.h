#ifndef PSTSELECTOR_H
#define PSTSELECTOR_H

#include <qiconview.h>

#include "nk2dialog.h"
#include "nk2config.h"

// The packages with lessons (Flash films) that were found
class PSTSelector : public NK2Dialog
{
    Q_OBJECT
public:
    PSTSelector(QWidget *parent = 0, const char *name = 0);
    ~PSTSelector();

public slots:
    void procTitleButtonClicked();
    void procSearchPkg();

private slots:
    void procLoadPkg();
    void procIconViewItemClicked(QIconViewItem *item);
    void addOnePackage(const QString &path);
    void showFileBrowser();

protected:
    void showEvent(QShowEvent *e);

private:
    void nothing(); // Nobody calls it.
    void initUI();
    void initIconView();
    void initTitleWidgets();
    int addPackageToView(const QString &path);
    void loadPkgFromConfig();

    NK2SkinButton *m_button[1];
    QIconView *m_view;
    NK2Config m_config;
    NK2Dialog *m_browser;
    bool m_flag;
};

#endif
