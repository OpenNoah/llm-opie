#ifndef VLFILEBROWSER_H
#define VLFILEBROWSER_H

#include "vldeps.h"        /* VLNodeItem, VLPackage, NK2Dialog, vlcLoadPixmap */
#include "nk2skinbutton.h" /* the up button */

#include <qlist.h>
#include <qlistview.h>
#include <qstring.h>

class QListViewItem;
class QKeyEvent;

inline FileIconItem::FileIconItem(VLNodeItem* node, QListView* view,
                                  QListViewItem* after)
    : QListViewItem(view, after)
{
    m_nodeItem = node;                    /* vendor +36 */
    setText(0, node->name());
    if (m_nodeItem->tag() == "item")
        setPixmap(0, vlcLoadPixmap(QString("labsmall")));
    else
        setPixmap(0, vlcLoadPixmap(QString("foldersmall")));
}

class VLFileBrowser : public NK2Dialog
{
    Q_OBJECT
public:
    VLFileBrowser(VLPackage* pkg, QWidget* parent, const char* name = 0);
    ~VLFileBrowser();

public slots:
    void procIconViewItemClicked(QListViewItem*);
    void procEnter();
    void procUp();
    void procTitleButtonClicked();

protected:
    void keyPressEvent(QKeyEvent*);

private:
    void initUI();
    void initIconView();
    void initTitleWidgets();
    void loadItem(VLNodeItem& node);

    NK2SkinButton*  m_upButton;   /* vendor +236 — the 向上 (up) button
                                     on customBar(); initTitleWidgets */
    QListView*       m_view;      /* vendor +240 — the icon view
                                     (initUI: new QListView(this, 0)) */
    VLPackage*          m_pkg;    /* vendor +244 */
    QList<VLNodeItem>   m_items;  /* vendor +248 (QGList 32 B + the
                                     QList<VLNodeItem> vtable) */
    VLNodeItem          m_root;   /* vendor +280 — the root node; the
                                     ctor calls loadItem(m_root) */
    /* +36/+168 secondary vtable pointers + the icon-view/title-widget
     * members: with initIconView/initTitleWidgets (6b). */
};

#endif /* VLFILEBROWSER_H */