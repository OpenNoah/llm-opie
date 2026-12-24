#include "ad_hoclist.h"
#include "netutil.h"

#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include <qdatastream.h>
#include "nmmessagedialog.h"

// Vendor bug: see networkwidget.cpp
#define DROP(w) if (w) { w = NULL; delete w; }

Ad_HocList::Ad_HocList(QString)
    : NMQDialog(0, 0, FALSE, 0, TRUE)
{
    setCaption(GB("点对点模式"));
    attributeWidget = NULL;
    mode = NULL;
    keyDialog = NULL;
    newSSID = NULL;
    linkedItem = NULL;
    linked = FALSE;
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    setName("Ad_HocList");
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

Ad_HocList::~Ad_HocList()
{
    if (newButton)
        delete newButton;
    if (highClassButton)
        delete highClassButton;
#ifndef __mips__
    highClassButton = NULL;
#endif
    if (cancelButton)
        delete cancelButton;
    if (attributeWidget)
        delete attributeWidget;
    if (list)
        delete list;
    // Vendor bug: a second time, instead of attributeButton
    if (highClassButton)
        delete highClassButton;
    if (mode)
        delete mode;
    if (keyDialog)
        delete keyDialog;
    if (newSSID)
        delete newSSID;
}

void Ad_HocList::refresh()
{
    NMMessageDialog::information(this, GB("正在搜索网络,请稍候......"), 3000, 220, 124);
    list->clear();
#ifndef __mips__
    linkedItem = NULL;
#endif
    initMenuList();
}

void Ad_HocList::initMenuList()
{
    int num;
    net_site sites[50];

    memset(sites, 0, sizeof(sites));
    num = noah_net_scan_site(cEquipment, sites);
    if (num > 0) {
        char type[] = "Adhoc";
        char none[] = "NONE";
        QPixmap pix;
        QPixmap pix2;
        QString path = QPEApplication::qpeDir() + QString("pics/np1000/network/");
        system("echo ' ' >/Settings/wirelesslist.conf");
        Config wifi("WIFI");
        wifi.setGroup("WIFI");
        QString essid = "";
        if (cEquipment == NetUsbWireless)
            essid = wifi.readEntry("USBWIFI");
        else if (cEquipment == NetInnerWireless)
            essid = wifi.readEntry("SDWIFI");
        wifi.write();
        Config cfg("wirelesslist");
        for (int i = num - 1; i >= 0; i--) {
            printf("\n\n\n-----------essid:%s-----\tType:%s---", sites[i].essid, sites[i].type);
            if (strcmp(sites[i].type, type) == 0) {
                printf("\n\n\n-----------essid:%s-----\tQuality:%d---", sites[i].essid, sites[i].quality);
                QListViewItem *item = new QListViewItem(list);
                list->insertItem(item);
                item->setText(1, GBK(sites[i].essid));
                if (strcmp(sites[i].enc, "NONE") != 0)
                    item->setText(2, sites[i].enc);
                QString quality = QString("%1").arg(sites[i].quality) + "%";
                item->setText(3, quality);
                if (!essid.isEmpty()) {
                    if (strcmp(essid, GBK(sites[i].essid)) == 0) {
                        item->setPixmap(0, mark);
                        linkedItem = item;
                        linked = TRUE;
                    }
                }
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
    newButton = new QPushButton(tr("New"), this);
    newButton->setGeometry(25, 175, 55, 30);
    newButton->disconnect(newButton, SIGNAL(clicked()), this, SLOT(procNewBtnClick()));
    newButton->connect(newButton, SIGNAL(clicked()), this, SLOT(procNewBtnClick()));
    highClassButton = new QPushButton(tr("High-Class"), this);
    highClassButton->setGeometry(100, 175, 55, 30);
    highClassButton->disconnect(highClassButton, SIGNAL(clicked()), this, SLOT(procHighClassBtnClick()));
    highClassButton->connect(highClassButton, SIGNAL(clicked()), this, SLOT(procHighClassBtnClick()));
    attributeButton = new QPushButton(tr("Attribute"), this);
    attributeButton->setGeometry(175, 175, 55, 30);
    attributeButton->disconnect(attributeButton, SIGNAL(clicked()), this, SLOT(attributeButtonSet()));
    attributeButton->connect(attributeButton, SIGNAL(clicked()), this, SLOT(attributeButtonSet()));
    if (linked)
        attributeButton->setDisabled(FALSE);
    else
        attributeButton->setDisabled(TRUE);
    cancelButton = new QPushButton(tr("Cancel"), this);
    cancelButton->setGeometry(250, 175, 55, 30);
    cancelButton->disconnect(cancelButton, SIGNAL(clicked()), this, SLOT(close()));
    cancelButton->connect(cancelButton, SIGNAL(clicked()), this, SLOT(close()));
    QListViewItem *first = list->firstChild();
    if (first) {
        currentItem = QTextCodec::codecForName("gbk")->fromUnicode(first->text(1));
        list->setCurrentItem(first);
    }
}

void Ad_HocList::procHighClassBtnClick()
{
    DROP(mode)
    mode = new Ad_HocMode("");
    mode->show();
}

void Ad_HocList::procNewBtnClick()
{
    DROP(newSSID)
    newSSID = new NewSSID("");
    // Vendor bug: the parameters do not fit, Qt refuses the connection
    newSSID->connect(newSSID, SIGNAL(newSSIDOver()), this, SLOT(refreshIcon(int )));
    newSSID->show();
}

void Ad_HocList::attributeButtonSet()
{
    DROP(attributeWidget)
    attributeflag = 1;
    attributeWidget = new AttributeWidget("");
    attributeWidget->connect(attributeWidget, SIGNAL(linkHotOver(int )), this, SLOT(refreshIcon(int )));
    attributeWidget->show();
}

void Ad_HocList::keyPressEvent(QKeyEvent *e)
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

void Ad_HocList::clickedItem(QListViewItem *item)
{
    if (item) {
        QString s = item->text(1);
        currentItem = (const char *)QTextCodec::codecForName("gbk")->fromUnicode(s);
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

void Ad_HocList::linkHotspot(const QString &k)
{
    QString cmd = "";
    QString ip = "";
    char auth[64];
    char enc[64];
    char essid[128];
    char key[128];

    memset(essid, 0, 128);
    memset(key, 0, 128);
    memset(auth, 0, 64);
    memset(enc, 0, 64);
    strcpy(key, k);
    strcpy(essid, currentItem);
    Config cfg("wirelesslist");
    cfg.setGroup(GBK(currentItem));
    strcpy(auth, cfg.readEntry("Auth"));
    strcpy(enc, cfg.readEntry("Enc"));
    int ret = noah_net_set_param(cEquipment, essid, auth, enc, "Adhoc", cfg.readNumEntry("Channel"), key);
    NMMessageDialog::information(this, GB("正在获取IP，请稍候......"), 2000, 220, 124);
    ip = autoGetIP(cEquipment);
    if (ip.isEmpty())
        ip = noah_net_calc_ip(cEquipment);
    QString mask = "";
    if (!ip.isEmpty()) {
        mask = getMask(ip);
        NMMessageDialog::information(this, GB("自动获取IP成功!"), 2000, 220, 124);
        if (cEquipment == NetUsbWireless)
            cmd = " ifconfig rausb0 " + ip;
        else if (cEquipment == NetInnerWireless)
            cmd = " ifconfig spiwlan0 " + ip;
        system(cmd);
        attributeButton->setDisabled(FALSE);
    } else {
        NMMessageDialog::information(this, GB("自动获取IP失败!"), 2000, 220, 124);
        return;
    }
    Config wifi("WIFI");
    wifi.setGroup("WIFI");
    if (cEquipment == NetUsbWireless)
        wifi.writeEntry("USBWIFI", GBK(currentItem));
    else if (cEquipment == NetInnerWireless)
        wifi.writeEntry("SDWIFI", GBK(currentItem));
    wifi.writeEntry("CurrentESSID", GBK(currentItem));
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
    wifi.setGroup(GBK(currentItem));
    wifi.writeEntry("ESSID", GBK(currentItem));
    wifi.writeEntry("Key", k);
    wifi.writeEntry("IP", ip.stripWhiteSpace());
    wifi.writeEntry("Mask", mask);
    wifi.writeEntry("Gateway", "");
    wifi.writeEntry("Type", cfg.readEntry("Type"));
    wifi.writeEntry("Auth", cfg.readEntry("Auth"));
    wifi.writeEntry("Channel", cfg.readEntry("Channel"));
    wifi.writeEntry("Mac", cfg.readEntry("Mac"));
    wifi.writeEntry("GetIPMode", 1);
    wifi.write();
    system("sync");
    emit linkHotOver(cEquipment);
}

void Ad_HocList::procSelectMenuItem(QListViewItem *item)
{
    if (item) {
        QString s = item->text(1);
        currentItem = (const char *)QTextCodec::codecForName("gbk")->fromUnicode(s);
    }
}

void Ad_HocList::NetMessage(const QCString &msg, const QByteArray &data)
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
        if (mode) {
            mode->showMinimized();
            mode->close();
        }
        if (newSSID) {
            newSSID->showMinimized();
            newSSID->close();
        }
        close();
    }
}

void Ad_HocList::refreshIcon(int)
{
    emit linkHotOver(cEquipment);
}
