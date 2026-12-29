#ifndef VLPKG_BROWSER_H
#define VLPKG_BROWSER_H

#include "vldeps.h"        /* NK2Dialog, NK2Config */

class QIconViewItem;
class QIconView;
class QShowEvent;

extern QString PACK_ICON_NAME;   /* vlfile.cpp, "icon.png" */
void losetuploop();              /* vlfile.cpp */

inline PKGIconViewItem::PKGIconViewItem(VLPackage* pkg, QIconView* view)
    : QIconViewItem(view)
{
    m_pkg = pkg;                                  /* vendor +112 */
    setText(pkg->m_tag.name);
    QString iconPath = m_pkg->m_strMountDir;
    iconPath += "/" + PACK_ICON_NAME;             /* Qt's inline fromLatin1 + += */
    QPixmap pm(iconPath, 0, QPixmap::Auto);
    if (pm.isNull())                              /* the [pm+12]/[data+4] pair */
        pm = vlcLoadPixmap(QString("folder"));
    if (!pm.isNull())
        setPixmap(pm);
    m_pkg->umountISO();
    losetuploop();
}

inline PKGIconViewItem::~PKGIconViewItem()
{
    qDebug("~PKGIconViewItem");
    if (m_pkg) {
        delete m_pkg;
        m_pkg = 0;
    }
}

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