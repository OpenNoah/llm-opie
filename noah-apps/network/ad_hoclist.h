// The networks between two devices that are in reach
#ifndef AD_HOCLIST_H
#define AD_HOCLIST_H

#include "nmqdialog.h"
#include <qcopchannel_qws.h>
#include <qlistview.h>
#include <qpixmap.h>
#include <qpushbutton.h>

#include "ad_hocmode.h"
#include "attributewidget.h"
#include "keyinputdialog.h"
#include "newssid.h"

class Ad_HocList : public NMQDialog
{
    Q_OBJECT
public:
    Ad_HocList(QString name);
    ~Ad_HocList();

signals:
    void linkHotOver(int device);

public slots:
    void NetMessage(const QCString &msg, const QByteArray &data);

private slots:
    void procNewBtnClick();
    void attributeButtonSet();
    void procHighClassBtnClick();
    void clickedItem(QListViewItem *item);
    void linkHotspot(const QString &key);
    void procSelectMenuItem(QListViewItem *item);
    void refresh();
    void refreshIcon(int device);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void initMenuList();

    QCopChannel *channel;
    AttributeWidget *attributeWidget;
    QListView *list;
    QPushButton *highClassButton;
    QPushButton *cancelButton;
    QPushButton *newButton;
    QPushButton *attributeButton;
    Ad_HocMode *mode;
    keyInputDialog *keyDialog;
    NewSSID *newSSID;
    QListViewItem *linkedItem;
    bool linked;
    QPixmap mark;
};

#endif
