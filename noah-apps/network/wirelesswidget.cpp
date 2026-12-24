#include "wirelesswidget.h"
#include "netutil.h"

#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include <qdatastream.h>
#include "nmmessagedialog.h"

// Vendor bug: see networkwidget.cpp
#define DROP(w) if (w) { w = NULL; delete w; }

WirelessWidget::WirelessWidget(QString)
    : NMQDialog(0, 0, FALSE, 0, TRUE)
{
    setCaption(tr("Wireless connections"));
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    setName("WirelessWidget");
    attributeWidget = NULL;
    keyDialog = NULL;
    linkedItem = NULL;
    linked = FALSE;
    unused1 = "";
    unused2 = "";
    unused3 = "";
    QString path = QPEApplication::qpeDir() + QString("pics/np1000/network/");
    mark.load(path + QString("sel.png"));
    list = new QListView(this);
    list->setGeometry(0, 0, 320, 165);
    list->addColumn(tr(""), 20);
    list->addColumn(tr("SSID"), 150);
    list->addColumn(GB("安全"), 90);
    list->addColumn(GB("信号"), 56);
    list->setSorting(-1, FALSE);
    list->setAllColumnsShowFocus(TRUE);
    list->connect(list, SIGNAL(clicked(QListViewItem *)), this, SLOT(clickedItem(QListViewItem *)));
    list->connect(list, SIGNAL(selectionChanged(QListViewItem *)), this, SLOT(procSelectMenuItem(QListViewItem *)));
    initMenuList();
    channel = new QCopChannel("QPE/Net", this);
    channel->connect(channel, SIGNAL(received(const QCString&,const QByteArray&)), this, SLOT(NetMessage(const QCString&,const QByteArray&)));
    setFixedSize(320, 240);
    move(-1, -1);
    showMaximized();
}

WirelessWidget::~WirelessWidget()
{
    if (list)
        delete list;
    if (attributeWidget)
        delete attributeWidget;
    if (keyDialog)
        delete keyDialog;
    if (refreshButton)
        delete refreshButton;
    if (cancelButton)
        delete cancelButton;
    if (attributeButton)
        delete attributeButton;
}

void WirelessWidget::Refresh()
{
    NMMessageDialog::information(this, GB("正在搜索网络,请稍候......"), 3000, 220, 124);
    // Vendor bug: linkedItem keeps the item that is deleted here
    list->clear();
#ifndef __mips__
    linkedItem = NULL;
#endif
    initMenuList();
}

void WirelessWidget::initMenuList()
{
    int num;
    net_site sites[50];

    memset(sites, 0, sizeof(sites));
    num = noah_net_scan_site(cEquipment, sites);
    if (num > 0) {
        char type[] = "Infra";
        QPixmap pix;
        QString path = QPEApplication::qpeDir() + QString("pics/np1000/network/");
        system("echo ' ' >/Settings/wirelesslist.conf");
        Config wifi("WIFI");
        wifi.setGroup("WIFI");
        QString essid = "";
        if (cEquipment == NetUsbWireless)
            essid = wifi.readEntry("USBWIFI");
        else if (cEquipment == NetInnerWireless)
            essid = wifi.readEntry("SDWIFI");
        Config cfg("wirelesslist");
        for (int i = num - 1; i >= 0; i--) {
            if (strcmp(sites[i].type, type) == 0) {
                QListViewItem *item = new QListViewItem(list);
                list->insertItem(item);
                printf("\n\n\n-----------essid:%s-----\tQuality:%d---", sites[i].essid, sites[i].quality);
                printf("\n\n\n-----------essid:%s--------", sites[i].essid);
                item->setText(1, GBK(sites[i].essid));
                if (strcmp(sites[i].enc, "NONE") != 0)
                    item->setText(2, sites[i].enc);
                if (!essid.isEmpty()) {
                    if (strcmp(essid, GBK(sites[i].essid)) == 0) {
                        item->setPixmap(0, mark);
                        linkedItem = item;
                        linked = TRUE;
                    }
                }
                QString quality = QString("%1").arg(sites[i].quality) + "%";
                item->setText(3, quality);
                cfg.setGroup(GBK(sites[i].essid));
                cfg.writeEntry("Type", sites[i].type);
                cfg.writeEntry("Auth", sites[i].auth);
                cfg.writeEntry("Channel", sites[i].channel);
                cfg.writeEntry("Enc", sites[i].enc);
                cfg.writeEntry("Mac", sites[i].mac);
            }
        }
        cfg.write();
        system("sync");
    }
    refreshButton = new QPushButton(tr("refresh"), this);
    refreshButton->setGeometry(100, 175, 55, 30);
    refreshButton->connect(refreshButton, SIGNAL(clicked()), this, SLOT(Refresh()));
    attributeButton = new QPushButton(tr("attribute"), this);
    attributeButton->setGeometry(175, 175, 55, 30);
    if (linked)
        attributeButton->setDisabled(FALSE);
    else
        attributeButton->setDisabled(TRUE);
    attributeButton->connect(attributeButton, SIGNAL(clicked()), this, SLOT(attributeButtonSet()));
    cancelButton = new QPushButton(tr("Cancel"), this);
    cancelButton->setGeometry(250, 175, 55, 30);
    cancelButton->connect(cancelButton, SIGNAL(clicked()), this, SLOT(close()));
    QListViewItem *first = list->firstChild();
    if (first) {
        currentItem = QTextCodec::codecForName("gb2312")->fromUnicode(first->text(1));
        list->setCurrentItem(first);
    }
}

void WirelessWidget::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        QListViewItem *item = list->currentItem();
        switch (e->key()) {
        case Key_Enter:
            if (item)
                clickedItem(item);
            break;
        case Key_Escape:
            close();
            break;
        }
    }
}

void WirelessWidget::clickedItem(QListViewItem *item)
{
    if (item) {
        QString s = item->text(1);
        currentItem = QTextCodec::codecForName("gbk")->fromUnicode(s);
        Config cfg("wirelesslist");
        cfg.setGroup(s);
        if (cfg.readEntry("Enc").compare("none") == 0 || cfg.readEntry("Enc").compare("NONE") == 0) {
            char key[] = "";
            linkHotspot(key);
        } else {
            DROP(keyDialog)
            keyDialog = new keyInputDialog("");
            keyDialog->connect(keyDialog, SIGNAL(setKeyOver(const QString & )), this, SLOT(linkHotspot(const QString & )));
            keyDialog->show();
        }
    }
}

// Vendor bug, here and in Ad_HocList and NewSSID: names and keys of any length are copied into the arrays, and currentItem's text,
// that comes over the air, goes into the commands of system() by way of the addresses
void WirelessWidget::linkHotspot(const QString &k)
{
    QString ip = "";
    QString mask = "";
    QString gateway = "";
    QString cmd = "";
    char enc[32];
    char auth[32];
    char type[32];
    char essid[64];
    char key[128];
    char unused[128];

    memset(essid, 0, 64);
    memset(enc, 0, 32);
    memset(auth, 0, 32);
    memset(type, 0, 32);
    memset(key, 0, 128);
    memset(unused, 0, 128);
    strcpy(essid, currentItem.stripWhiteSpace());
    Config cfg("wirelesslist");
    cfg.setGroup(GB(currentItem.stripWhiteSpace()));
    strcpy(enc, cfg.readEntry("Enc"));
    strcpy(auth, cfg.readEntry("Auth"));
    strcpy(type, cfg.readEntry("Type"));
    if (!k.isEmpty())
        strcpy(key, k);
    for (int i = 0; i < 4; i++) {
        int ret = noah_net_set_param(cEquipment, essid, auth, enc, type, cfg.readNumEntry("Channel"), key);
        if (ret == 1)
            break;
    }
    usleep(2000);
    NMMessageDialog *dlg = new NMMessageDialog(this, TRUE, 0, 0);
    dlg->setText(GB("正在获取IP地址,请稍候......"));
    dlg->show();
    qApp->processEvents();
    for (int i = 0; i < 4; i++) {
        ip = autoGetIP(cEquipment);
        if (!ip.isEmpty())
            break;
    }
    dlg->close();
    delete dlg;
    if (ip.isEmpty()) {
        Config wifi("WIFI");
        wifi.setGroup("WIFI");
        if (cEquipment == NetUsbWireless)
            wifi.writeEntry("USBWIFI", "");
        else if (cEquipment == NetInnerWireless)
            wifi.writeEntry("SDWIFI", "");
        wifi.write();
        system("sync");
        if (NMMessageDialog::confirm(this, tr("Fail to auto get IP address,manual set?"), tr("OK"), tr("Cannel"), 0, 0, -1, 220, 124)) {
            DROP(attributeWidget)
            attributeWidget = new AttributeWidget("");
            attributeWidget->connect(attributeWidget, SIGNAL(linkHotOver(int )), this, SLOT(refreshIcon(int )));
            attributeWidget->show();
        } else {
            if (linkedItem) {
                QPixmap pix;
                QString path = QPEApplication::qpeDir() + QString("pics/np1000/network/");
                pix.load(path + QString("no_sel.png"));
                linkedItem->setPixmap(0, pix);
            }
            linkedItem = NULL;
        }
    } else {
        NMMessageDialog::information(this, tr("Automatic access to the success of IP!"), 2000, 220, 124);
        if (ip.find("\n") > 0) {
            int len = ip.length();
            mask = getMask(ip.left(len - 1));
        } else {
            mask = getMask(ip);
        }
        gateway = getGateway(cEquipment);
        if (gateway.find("\n") > 0) {
            int len = gateway.length();
            gateway = gateway.left(len - 1);
        }
        if (cEquipment == NetUsbWireless)
            cmd = " ifconfig rausb0 " + ip;
        else if (cEquipment == NetInnerWireless)
            cmd = " ifconfig spiwlan0 " + ip;
        cmd += "  netmask   " + mask + " ; ";
        cmd += " route add default gw   " + gateway;
        system(cmd);
        attributeButton->setDisabled(FALSE);
        Config wifi("WIFI");
        wifi.setGroup("WIFI");
        if (cEquipment == NetUsbWireless)
            wifi.writeEntry("USBWIFI", GB(currentItem));
        else if (cEquipment == NetInnerWireless)
            wifi.writeEntry("SDWIFI", GB(currentItem));
        if (linkedItem) {
            QPixmap pix;
            QString path = QPEApplication::qpeDir() + QString("pics/np1000/network/");
            pix.load(path + QString("no_sel.png"));
            linkedItem->setPixmap(0, pix);
        }
        QListViewItem *item = list->currentItem();
        if (item)
            item->setPixmap(0, mark);
        linkedItem = item;
        wifi.writeEntry("CurrentESSID", GB(currentItem));
        int num = wifi.readNumEntry("Num");
        wifi.writeEntry("Num", num + 1);
        if (num > 0)
            wifi.writeEntry("Num", num + 1);
        else
            wifi.writeEntry("Num", 1);
        wifi.setGroup(GB(currentItem));
        wifi.writeEntry("ESSID", GB(currentItem));
        QString keyText = key;
        wifi.writeEntry("Key", keyText);
        wifi.writeEntry("IP", ip.stripWhiteSpace());
        wifi.writeEntry("Mask", mask.stripWhiteSpace());
        wifi.writeEntry("Gateway", gateway.stripWhiteSpace());
        wifi.writeEntry("Type", cfg.readEntry("Type"));
        wifi.writeEntry("Auth", cfg.readEntry("Auth"));
        wifi.writeEntry("Channel", cfg.readEntry("Channel"));
        wifi.writeEntry("Enc", cfg.readEntry("Enc"));
        wifi.writeEntry("Mac", cfg.readEntry("Mac"));
        wifi.writeEntry("GetIPMode", 1);
        wifi.write();
        system("sync");
        emit linkHotOver(cEquipment);
    }
}

void WirelessWidget::procSelectMenuItem(QListViewItem *item)
{
    if (item) {
        QString s = item->text(1);
        currentItem = QTextCodec::codecForName("gbk")->fromUnicode(s);
    }
}

void WirelessWidget::attributeButtonSet()
{
    DROP(attributeWidget)
    attributeflag = 1;
    attributeWidget = new AttributeWidget("");
    attributeWidget->connect(attributeWidget, SIGNAL(linkHotOver(int )), this, SLOT(refreshIcon(int )));
    attributeWidget->show();
}

void WirelessWidget::NetMessage(const QCString &msg, const QByteArray &data)
{
    QDataStream stream(data, IO_ReadOnly);
    if (msg == "net(QString,QString)") {
        QString a, b;
        stream >> a >> b;
        if (attributeWidget) {
            attributeWidget->showMinimized();
            attributeWidget->close();
        }
        if (keyDialog) {
            keyDialog->showMinimized();
            keyDialog->close();
        }
        close();
    }
}

void WirelessWidget::refreshIcon(int device)
{
    attributeButton->setDisabled(FALSE);
    QListViewItem *item = list->currentItem();
    Config wifi("WIFI");
    wifi.setGroup("WIFI");
    if (cEquipment == NetUsbWireless)
        wifi.writeEntry("USBWIFI", GB(currentItem));
    else if (cEquipment == NetInnerWireless)
        wifi.writeEntry("SDWIFI", GB(currentItem));
    if (linkedItem) {
        QPixmap pix;
        QString path = QPEApplication::qpeDir() + QString("pics/np1000/network/");
        pix.load(path + QString("no_sel.png"));
        linkedItem->setPixmap(0, pix);
    }
    if (item)
        item->setPixmap(0, mark);
    linkedItem = item;
    wifi.writeEntry("CurrentESSID", GB(currentItem));
    emit linkHotOver(device);
}
