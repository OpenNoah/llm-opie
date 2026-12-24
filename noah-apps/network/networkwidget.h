// network: the main window with a picture for every device
#ifndef NETWORKWIDGET_H
#define NETWORKWIDGET_H

#include "nmqdialog.h"
#include <qiconview.h>
#include <qpushbutton.h>
#include <qtimer.h>
#include <qcopchannel_qws.h>
#include <qstring.h>

#include "ad_hoclist.h"
#include "attributewidget.h"
#include "wirelesswidget.h"

class NetworkWidget : public NMQDialog
{
    Q_OBJECT
public:
    NetworkWidget(const QString &name);
    ~NetworkWidget();

public slots:
    void NetMessage(const QCString &msg, const QByteArray &data);

private slots:
    void StoporStartButtonClicked();
    void Ad_HocButtonClicked();
    void procSelectEquipmentItem(QIconViewItem *item);
    void procSelectChangedItem(QIconViewItem *item);
    void refreshIcon(int device);
    void procTimeOut();

protected:
    bool event(QEvent *e);

private:
    void initMenuList();
    bool getEquipmentState(int device);
    bool isLinked(int device);
    void getLinkESSID();
    QString getIPAddress(int device);
    int checkIPAddress(QString ip);
    void refreshView(int device);

    QCopChannel *channel;
    QIconView *view;
    QIconViewItem *wire;
    QIconViewItem *usbWireless;
    QIconViewItem *innerWireless;
    QPushButton *startButton;
    QPushButton *modeButton;        // attributes, or point to point
    QPushButton *returnButton;
    bool linked;
    QTimer *timer;
    WirelessWidget *wirelessWidget;
    AttributeWidget *attributeWidget;
    Ad_HocList *adhocList;
};

#endif
