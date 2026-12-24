#include "networkwidget.h"
#include "netutil.h"

#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include <qdatastream.h>
#include <qpixmap.h>
#include "nmmessagedialog.h"

int cEquipment;
QString currentItem = "";
int attributeflag;

// Vendor bug, here and in the other windows: a window that is made again is not deleted, its pointer is set to 0 first. It stays in memory
#define DROP(w) if (w) { w = NULL; delete w; }

NetworkWidget::NetworkWidget(const QString &)
    : NMQDialog(0, 0, FALSE, 0, TRUE)
{
    view = NULL;
    wire = NULL;
    usbWireless = NULL;
    innerWireless = NULL;
    startButton = NULL;
    modeButton = NULL;
    returnButton = NULL;
    adhocList = NULL;
    wirelessWidget = NULL;
    attributeWidget = NULL;
    linked = FALSE;
    setCaption(tr("Network Setting"));
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    setName("NetworkWidget");
    getLinkESSID();
    view = new QIconView(this);
    view->setGeometry(0, 0, 320, 165);
    view->setFocusPolicy(NoFocus);
    view->connect(view, SIGNAL(clicked(QIconViewItem *)), this, SLOT(procSelectEquipmentItem(QIconViewItem *)));
    view->connect(view, SIGNAL(selectionChanged(QIconViewItem *)), this, SLOT(procSelectChangedItem(QIconViewItem *)));
    startButton = new QPushButton(tr(""), this);
    startButton->setGeometry(100, 175, 55, 30);
    startButton->connect(startButton, SIGNAL(clicked()), this, SLOT(StoporStartButtonClicked()));
    modeButton = new QPushButton(tr(""), this);
    modeButton->setGeometry(175, 175, 55, 30);
    modeButton->connect(modeButton, SIGNAL(clicked()), this, SLOT(Ad_HocButtonClicked()));
    returnButton = new QPushButton(tr("Return"), this);
    returnButton->setGeometry(250, 175, 55, 30);
    returnButton->connect(returnButton, SIGNAL(clicked()), this, SLOT(close()));
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), SLOT(procTimeOut()));
    initMenuList();
    channel = new QCopChannel("QPE/Net", this);
    channel->connect(channel, SIGNAL(received(const QCString&,const QByteArray&)), this, SLOT(NetMessage(const QCString&,const QByteArray&)));
    setFocusPolicy(StrongFocus);
    setFixedSize(320, 240);
    move(-1, -1);
    showMaximized();
}

NetworkWidget::~NetworkWidget()
{
    if (view)
        delete view;
    if (wire)
        delete wire;
    if (usbWireless)
        delete usbWireless;
    if (innerWireless)
        delete innerWireless;
    if (startButton)
        delete startButton;
    if (modeButton)
        delete modeButton;
    if (returnButton)
        delete returnButton;
    if (adhocList)
        delete adhocList;
    if (wirelessWidget)
        delete wirelessWidget;
    if (attributeWidget)
        delete attributeWidget;
    if (timer)
        delete timer;
}

void NetworkWidget::StoporStartButtonClicked()
{
    QIconViewItem *item = view->currentItem();
    if (item) {
        QString path = QPEApplication::qpeDir() + QString("pics/np1000/network/");
        QPixmap pix;
        int device = 0;
        if (innerWireless == item)
            device = NetInnerWireless;
        else if (usbWireless == item)
            device = NetUsbWireless;
        else if (wire == item)
            device = NetWire;
        if (getEquipmentState(device)) {
            int ret = noah_net_disable(device);
            if (ret == 1) {
                if (device == NetInnerWireless || device == NetWire) {
                    NMMessageDialog::information(this, tr("Stop OK!"), 2000, 220, 124);
                    initMenuList();
                    refreshView(device);
                }
            } else {
                NMMessageDialog::information(this, tr("Stop fail!"), 3000, 220, 124);
            }
        } else {
            int ret = noah_net_enable(device);
            if (ret == 1) {
                if (device == NetInnerWireless || device == NetWire) {
                    NMMessageDialog::information(this, tr("Start OK!"), 2000, 220, 124);
                    getLinkESSID();
                    initMenuList();
                    refreshView(device);
                }
                if (device == NetWire) {
                    Config cfg("IPAdressWire");
                    cfg.setGroup("IPAdressWire");
                    QString ip = cfg.readEntry("IP");
                    QString gateway = cfg.readEntry("Gateway");
                    if (!gateway.isEmpty()) {
                        QString cmd = "";
                        cmd = "route add default gw   " + gateway.stripWhiteSpace();
                        system(cmd);
                    }
                }
            } else {
                NMMessageDialog::information(this, tr("Start Fail!"), 2000, 220, 124);
            }
        }
    }
}

void NetworkWidget::NetMessage(const QCString &msg, const QByteArray &data)
{
    QDataStream stream(data, IO_ReadOnly);
    if (msg == "net(QString,QString)") {
        QString a, b;
        stream >> a >> b;
        if (wirelessWidget) {
            wirelessWidget->showMinimized();
            wirelessWidget->close();
        }
        if (adhocList) {
            adhocList->showMinimized();
            adhocList->close();
        }
        if (attributeWidget) {
            attributeWidget->showMinimized();
            attributeWidget->close();
        }
        if (cEquipment == NetUsbWireless)
            getLinkESSID();
        initMenuList();
        refreshView(cEquipment);
    }
}

void NetworkWidget::initMenuList()
{
    if (innerWireless)
        innerWireless = NULL;
    if (usbWireless)
        usbWireless = NULL;
    if (wire)
        wire = NULL;
    int hasInner = 0;
    int hasUsb = 0;
    int hasWire = 0;
    if (noah_net_valid(NetInnerWireless) == 1)
        hasInner = 1;
    if (noah_net_valid(NetUsbWireless) == 1)
        hasUsb = 1;
    if (noah_net_valid(NetWire) == 1)
        hasWire = 1;
    else if (timer->isActive())
        timer->stop();
    if (!hasInner && !hasUsb && !hasWire) {
        setFixedSize(320, 240);
        move(-1, -1);
        showMaximized();
        view->setFocusPolicy(NoFocus);
        setFocusPolicy(StrongFocus);
        view->clear();
        startButton->hide();
        modeButton->hide();
        qApp->processEvents();
        NMMessageDialog::information(this, tr("Has not examined any network equipment!"), 2000, 220, 124);
        return;
    }
    QString path = QPEApplication::qpeDir() + QString("pics/np1000/network/");
    QPixmap innerPix;
    QPixmap usbPix;
    QPixmap wirePix;
    if (hasInner == 1) {
        if (getEquipmentState(NetInnerWireless)) {
            if (isLinked(NetInnerWireless))
                innerPix.load(path + QString("wireless.png"));
            else
                innerPix.load(path + QString("wireless_disconnected.png"));
        } else {
            innerPix.load(path + QString("wireless_gry.png"));
        }
    }
    if (hasUsb == 1) {
        if (getEquipmentState(NetUsbWireless)) {
            if (isLinked(NetUsbWireless))
                usbPix.load(path + QString("wireless.png"));
            else
                usbPix.load(path + QString("wireless_disconnected.png"));
        } else {
            usbPix.load(path + QString("wireless_gry.png"));
        }
    }
    if (hasWire == 1) {
        if (getEquipmentState(NetWire)) {
            if (isLinked(NetWire))
                wirePix.load(path + QString("local.png"));
            else
                wirePix.load(path + QString("local_disconnected.png"));
        } else {
            wirePix.load(path + QString("local_gry.png"));
        }
        timer->start(8000);
    }
    view->clear();
    if (hasInner > 0) {
        innerWireless = new QIconViewItem(view);
        innerWireless->setPixmap(innerPix);
        innerWireless->setText(tr("Inner Wireless"));
        view->insertItem(innerWireless);
    }
    if (hasUsb > 0) {
        usbWireless = new QIconViewItem(view);
        usbWireless->setPixmap(usbPix);
        usbWireless->setText(tr("USB Wireless"));
        view->insertItem(usbWireless);
        if (innerWireless)
            usbWireless->moveBy(10, 0);
    }
    if (hasWire > 0) {
        wire = new QIconViewItem(view);
        wire->setPixmap(wirePix);
        wire->setText(tr("USB Wire"));
        view->insertItem(wire);
        if (innerWireless && usbWireless)
            wire->moveBy(90, 0);
        else if (innerWireless || usbWireless)
            wire->moveBy(10, 0);
    }
    QIconViewItem *item = view->firstItem();
    int device = 0;
    view->setCurrentItem(item);
    if (wire == item)
        device = NetWire;
    else if (usbWireless == item)
        device = NetUsbWireless;
    else if (innerWireless == item)
        device = NetInnerWireless;
    cEquipment = device;
    if (device == NetWire)
        modeButton->setText(GB("属性"));
    else
        modeButton->setText(GB("点对点"));
    if (getEquipmentState(device)) {
        startButton->setText(tr("Stop"));
        if (device == NetUsbWireless || device == NetInnerWireless)
            modeButton->setDisabled(FALSE);
    } else {
        startButton->setText(tr("Start"));
        if (device == NetUsbWireless || device == NetInnerWireless)
            modeButton->setDisabled(TRUE);
    }
    startButton->show();
    modeButton->show();
    setFixedSize(320, 240);
    move(-1, -1);
    showMaximized();
}

bool NetworkWidget::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (noah_net_valid(NetWire) == 1)
            timer->start(8000);
        printf("\n\n--------Timer:Start---------\n\n");
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (timer->isActive())
            timer->stop();
        printf("\n\n--------Timer:Stop---------\n\n");
    } else if (e->type() == QEvent::Accel) {
        QKeyEvent *k = (QKeyEvent *)e;
        if (!k)
            return FALSE;
        int key = k->key();
        setFocusPolicy(StrongFocus);
        QIconViewItem *item = view->currentItem();
        switch (key) {
        case Key_Enter:
            if (item)
                procSelectEquipmentItem(item);
            break;
        case Key_Left:
        case Key_Up:
            if (item) {
                if (wire == item) {
                    if (usbWireless)
                        view->setCurrentItem(usbWireless);
                    else if (innerWireless)
                        view->setCurrentItem(innerWireless);
                } else if (usbWireless == item) {
                    if (innerWireless)
                        view->setCurrentItem(innerWireless);
                    else if (wire)
                        view->setCurrentItem(wire);
                } else if (innerWireless == item) {
                    if (wire)
                        view->setCurrentItem(wire);
                    else if (usbWireless)
                        view->setCurrentItem(usbWireless);
                }
            }
            break;
        case Key_Right:
        case Key_Down:
            if (item) {
                if (wire == item) {
                    if (innerWireless)
                        view->setCurrentItem(innerWireless);
                    else if (usbWireless)
                        view->setCurrentItem(usbWireless);
                } else if (usbWireless == item) {
                    if (wire)
                        view->setCurrentItem(wire);
                    else if (innerWireless)
                        view->setCurrentItem(innerWireless);
                } else if (innerWireless == item) {
                    if (usbWireless)
                        view->setCurrentItem(usbWireless);
                    else if (wire)
                        view->setCurrentItem(wire);
                } else {
                    view->setCurrentItem(wire);
                }
            }
            break;
        case Key_Escape:
            close();
            break;
        }
    }
    return NMQDialog::event(e);
}

void NetworkWidget::procSelectEquipmentItem(QIconViewItem *item)
{
    if (!item)
        return;
    if (innerWireless == item) {
        if (getEquipmentState(NetInnerWireless)) {
            NMMessageDialog::information(this, GB("正在搜索网络，请稍候......"), 2000, 220, 124);
            view->setCurrentItem(innerWireless);
            DROP(wirelessWidget)
            wirelessWidget = new WirelessWidget("");
            wirelessWidget->connect(wirelessWidget, SIGNAL(linkHotOver(int )), this, SLOT(refreshIcon(int )));
            wirelessWidget->show();
        } else {
            NMMessageDialog::information(this, GB("网卡已关闭，请先开启网卡!"), 2000, 220, 124);
        }
    } else if (usbWireless == item) {
        if (getEquipmentState(NetUsbWireless)) {
            NMMessageDialog::information(this, GB("正在搜索网络，请稍候......"), 2000, 220, 124);
            view->setCurrentItem(usbWireless);
            DROP(wirelessWidget)
            wirelessWidget = new WirelessWidget("");
            wirelessWidget->connect(wirelessWidget, SIGNAL(linkHotOver(int)), this, SLOT(refreshIcon(int )));
            wirelessWidget->show();
        } else {
            NMMessageDialog::information(this, GB("网卡已关闭，请先开启网卡!"), 2000, 220, 124);
        }
    } else if (wire == item) {
        view->setCurrentItem(wire);
        if (getEquipmentState(NetWire)) {
            if (!isLinked(NetWire)) {
                NMMessageDialog::information(this, GB("网线未连上!"), 2000, 220, 124);
                return;
            }
            QString ip = "";
            QString gateway = "";
            ip = getIPAddress(cEquipment);
            if (!ip.isEmpty() && checkIPAddress(ip) == 1) {
                gateway = getGateway(cEquipment);
                if (checkIPAddress(ip) == 0)
                    gateway = "";
            } else {
                ip = "";
            }
            if (ip.isEmpty() && gateway.isEmpty()) {
                NMMessageDialog *dlg = new NMMessageDialog(this, TRUE, 0, 0);
                dlg->setText(GB("正在获取IP地址,请稍候......"));
                dlg->show();
                qApp->processEvents();
                QString newIP = autoGetIP(NetWire);
                dlg->close();
                delete dlg;
                if (newIP.isEmpty()) {
                    if (NMMessageDialog::confirm(this, tr("Fail to auto get IP address,manual set?"), tr("OK"), tr("Cannel"), 0, 0, -1, 220, 124)) {
                        DROP(attributeWidget)
                        attributeWidget = new AttributeWidget("");
                        // Vendor bug: the wrong window
                        wirelessWidget->connect(wirelessWidget, SIGNAL(linkHotOver(int )), this, SLOT(refreshIcon(int )));
                        attributeWidget->show();
                    }
                } else {
                    NMMessageDialog::information(this, GB("获取IP成功!"), 2000, 220, 124);
                    QString mask = "";
                    if (newIP.find("\n") > 0) {
                        int len = newIP.length();
                        mask = getMask(newIP.left(len - 1));
                    } else {
                        mask = getMask(newIP);
                    }
                    QString newGateway = getGateway(NetWire);
                    Config cfg("IPAdressWire");
                    cfg.setGroup("IPAdressWire");
                    cfg.writeEntry("IP", newIP.stripWhiteSpace());
                    cfg.writeEntry("Mask", mask.stripWhiteSpace());
                    cfg.writeEntry("Gateway", newGateway.stripWhiteSpace());
                    cfg.writeEntry("GetIPMode", 1);
                    QString cmd = " ifconfig eth0 " + newIP;
                    cmd += "  netmask   " + mask + " ; ";
                    cmd += " route add default gw   " + newGateway;
                    cfg.write();
                    system("sync");
                    system(cmd);
                }
            } else if (!ip.isEmpty() && gateway.isEmpty()) {
                DROP(attributeWidget)
                attributeflag = 1;
                attributeWidget = new AttributeWidget("");
                attributeWidget->show();
            } else if (!ip.isEmpty() && !gateway.isEmpty()) {
                char address[32];
                memset(address, 0, 32);
                strcpy(address, gateway);
                NMMessageDialog *dlg = new NMMessageDialog(this, TRUE, 0, 0);
                dlg->setText(GB("正在检测网络,请稍候......"));
                dlg->show();
                qApp->processEvents();
                int ret = noah_net_check_connected(cEquipment, address);
                dlg->close();
                delete dlg;
                dlg = NULL;
                if (ret == 1) {
                    DROP(attributeWidget)
                    attributeflag = 1;
                    attributeWidget = new AttributeWidget("");
                    attributeWidget->show();
                } else {
                    NMMessageDialog *dlg = new NMMessageDialog(this, TRUE, 0, 0);
                    dlg->setText(GB("正在获取IP地址,请稍候......"));
                    dlg->show();
                    qApp->processEvents();
                    QString newIP = autoGetIP(NetWire);
                    if (dlg) {
                        dlg->close();
                        delete dlg;
                        dlg = NULL;
                    }
                    if (newIP.isEmpty()) {
                        if (NMMessageDialog::confirm(this, tr("Fail to auto get IP address,manual set?"), tr("OK"), tr("Cannel"), 0, 0, -1, 220, 124)) {
                            DROP(attributeWidget)
                            attributeWidget = new AttributeWidget("");
                            wirelessWidget->connect(wirelessWidget, SIGNAL(linkHotOver(int )), this, SLOT(refreshIcon(int )));
                            attributeWidget->show();
                        }
                    } else {
                        NMMessageDialog::information(this, GB("获取IP成功!"), 2000, 220, 124);
                        QString mask = "";
                        if (newIP.find("\n") > 0) {
                            int len = newIP.length();
                            mask = getMask(newIP.left(len - 1));
                        } else {
                            mask = getMask(newIP);
                        }
                        QString newGateway = getGateway(NetWire);
                        Config cfg("IPAdressWire");
                        cfg.setGroup("IPAdressWire");
                        cfg.writeEntry("IP", newIP.stripWhiteSpace());
                        cfg.writeEntry("Mask", mask.stripWhiteSpace());
                        cfg.writeEntry("Gateway", newGateway.stripWhiteSpace());
                        cfg.writeEntry("GetIPMode", 1);
                        QString cmd = " ifconfig eth0 " + newIP;
                        cmd += "  netmask   " + mask + " ; ";
                        cmd += " route add default gw   " + newGateway;
                        cfg.write();
                        system("sync");
                        system(cmd);
                    }
                }
            }
        } else {
            NMMessageDialog::information(this, GB("网卡已关闭，请先开启网卡!"), 2000, 220, 124);
        }
    }
}

void NetworkWidget::procSelectChangedItem(QIconViewItem *item)
{
    if (item) {
        if (wire == item) {
            modeButton->setText(GB("属性"));
            if (getEquipmentState(NetWire)) {
                startButton->setText(tr("Stop"));
                modeButton->setDisabled(FALSE);
            } else {
                startButton->setText(tr("Start"));
                modeButton->setDisabled(TRUE);
            }
            cEquipment = NetWire;
        } else if (usbWireless == item) {
            modeButton->setText(GB("点对点"));
            if (getEquipmentState(NetUsbWireless)) {
                startButton->setText(tr("Stop"));
                modeButton->setDisabled(FALSE);
            } else {
                startButton->setText(tr("Start"));
                modeButton->setDisabled(TRUE);
            }
            cEquipment = NetUsbWireless;
        } else if (innerWireless == item) {
            modeButton->setText(GB("点对点"));
            if (getEquipmentState(NetInnerWireless)) {
                startButton->setText(tr("Stop"));
                modeButton->setDisabled(FALSE);
            } else {
                startButton->setText(tr("Start"));
                modeButton->setDisabled(TRUE);
            }
            cEquipment = NetInnerWireless;
        }
        view->setCurrentItem(item);
        item->setSelected(TRUE);
    }
}

void NetworkWidget::Ad_HocButtonClicked()
{
    if (cEquipment == NetWire) {
        DROP(attributeWidget)
        attributeflag = 1;
        attributeWidget = new AttributeWidget("");
        attributeWidget->show();
    } else {
        NMMessageDialog::information(this, GB("正在搜索网络，请稍候......"), 2000, 220, 124);
        DROP(adhocList)
        adhocList = new Ad_HocList("");
        adhocList->connect(adhocList, SIGNAL(linkHotOver(int )), this, SLOT(refreshIcon(int )));
        adhocList->show();
    }
}

bool NetworkWidget::getEquipmentState(int device)
{
    int ret = 1;

    if (device == NetInnerWireless)
        ret = system("ifconfig  spiwlan0     2>&1  | busybox grep UP > /dev/null && exit 2");
    else if (device == NetUsbWireless)
        ret = system("ifconfig  rausb0     2>&1  | busybox grep UP > /dev/null && exit 2");
    else if (device == NetWire)
        ret = system("ifconfig  eth0     2>&1  | busybox grep UP > /dev/null && exit 2");
    printf("\n\n\n\n----@@@@@@@@@@@@----%s-  %d-----%d------\n\n\n\n", __FUNCTION__, 716, ret);
    ret = ret / 256;
    if (ret == 2)
        return TRUE;
    else
        return FALSE;
}

bool NetworkWidget::isLinked(int device)
{
    if (device == NetWire) {
        int ret = noah_net_get_link_status(NetWire);
        if (ret == 1) {
            linked = TRUE;
            return TRUE;
        } else {
            linked = FALSE;
            return FALSE;
        }
    } else if (device == NetUsbWireless || device == NetInnerWireless) {
        Config cfg("WIFI");
        cfg.setGroup("WIFI");
        QString essid = "";
        if (device == NetUsbWireless)
            essid = cfg.readEntry("USBWIFI");
        else
            essid = cfg.readEntry("SDWIFI");
        printf("\n\n\n\n----%s-  %d------%s-----\n\n\n\n", __FUNCTION__, 1029, essid.ascii());
        if (essid.isEmpty())
            return FALSE;
        else
            return TRUE;
    }
    // Vendor bug: no value for another device
#ifndef __mips__
    return FALSE;
#endif
}

void NetworkWidget::getLinkESSID()
{
    const char *usb = NULL;
    const char *inner = NULL;
    QString usbName = "";
    QString innerName = "";

    usb = noah_net_connecting_essid(NetUsbWireless);
    if (usb)
        usbName = usb;
    inner = noah_net_connecting_essid(NetInnerWireless);
    if (inner)
        innerName = inner;
    Config cfg("WIFI");
    cfg.setGroup("WIFI");
    if (!usbName.isEmpty())
        cfg.writeEntry("USBWIFI", (const char *)GBK(usbName));
    else
        cfg.writeEntry("USBWIFI", "");
    if (!innerName.isEmpty())
        cfg.writeEntry("SDWIFI", (const char *)GBK(innerName));
    else
        cfg.writeEntry("SDWIFI", "");
    cfg.write();
    system("sync");
}

void NetworkWidget::procTimeOut()
{
    int ret = noah_net_get_link_status(NetWire);
    if (ret == 1) {
        if (!linked) {
            linked = TRUE;
            refreshIcon(NetWire);
        }
    } else {
        if (linked) {
            linked = FALSE;
            refreshIcon(NetWire);
        }
    }
}

void NetworkWidget::refreshIcon(int device)
{
    QString path = QPEApplication::qpeDir() + QString("pics/np1000/network/");
    QPixmap pix;

    if (device == NetWire) {
        if (linked) {
            pix.load(path + QString("local.png"));
            modeButton->setDisabled(FALSE);
        } else {
            pix.load(path + QString("local_disconnected.png"));
        }
        wire->setPixmap(pix);
    } else if (device == NetUsbWireless) {
        pix.load(path + QString("wireless.png"));
        usbWireless->setPixmap(pix);
    } else if (device == NetInnerWireless) {
        pix.load(path + QString("wireless.png"));
        innerWireless->setPixmap(pix);
    }
}

QString NetworkWidget::getIPAddress(int device)
{
    char line[100] = { 0 };
    FILE *f = NULL;
    QString s = "";
    if (device == NetInnerWireless)
        f = popen("ip addr show spiwlan0 | awk '/inet /{split($2,x,\"/\");print x[1]}'", "r");
    else if (device == NetUsbWireless)
        f = popen("ip addr show rausb0 | awk '/inet /{split($2,x,\"/\");print x[1]}'", "r");
    else if (device == NetWire)
        f = popen("ip addr show eth0 | awk '/inet /{split($2,x,\"/\");print x[1]}'", "r");
    if (f) {
        s = fgets(line, 100, f);
        pclose(f);
    }
    return s;
}

int NetworkWidget::checkIPAddress(QString ip)
{
    int ret;
    char text[20];
    in_addr addr;

    if (ip.isEmpty())
        return 0;
    memset(text, 0, 20);
    ret = 0;
    strcpy(text, QTextCodec::codecForName("gbk")->fromUnicode(ip.stripWhiteSpace()));
    ret = inet_pton(AF_INET, text, &addr);
    if (ret <= 0)
        return 0;
    return 1;
}

void NetworkWidget::refreshView(int device)
{
    setFocusPolicy(StrongFocus);
    if (view)
        view->setFocusPolicy(NoFocus);
    if (device == NetWire && wire) {
        wire->setSelected(TRUE);
        view->setCurrentItem(wire);
    } else if (device == NetUsbWireless && usbWireless) {
        usbWireless->setSelected(TRUE);
        view->setCurrentItem(usbWireless);
    } else if (device == NetInnerWireless && innerWireless) {
        innerWireless->setSelected(TRUE);
        view->setCurrentItem(innerWireless);
    } else {
        if (wire) {
            wire->setSelected(TRUE);
            view->setCurrentItem(wire);
            cEquipment = NetWire;
        } else if (usbWireless) {
            usbWireless->setSelected(TRUE);
            view->setCurrentItem(usbWireless);
            cEquipment = NetUsbWireless;
        } else if (innerWireless) {
            innerWireless->setSelected(TRUE);
            view->setCurrentItem(innerWireless);
            cEquipment = NetInnerWireless;
        }
    }
}
