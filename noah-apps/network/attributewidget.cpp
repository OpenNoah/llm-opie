#include "attributewidget.h"
#include "netutil.h"

#include <qpe/config.h>
#include <qfile.h>
#include <qiconview.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include "nmmessagedialog.h"

AttributeWidget::AttributeWidget(QString)
    : NMQDialog(0, 0, FALSE, 0, TRUE)
{
    setCaption(tr("Attribute"));
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    setName("Attribute");
    ipLabel = NULL;
    maskLabel = NULL;
    gatewayLabel = NULL;
    dns1Label = NULL;
    dns2Label = NULL;
    ipEdit = NULL;
    maskEdit = NULL;
    gatewayEdit = NULL;
    dns1Edit = NULL;
    dns2Edit = NULL;
    back = NULL;
    initMenuList();
    setFocusPolicy(StrongFocus);
    setFixedSize(320, 240);
    move(-1, -1);
    showMaximized();
}

AttributeWidget::~AttributeWidget()
{
    if (back)
        delete back;
    if (ipLabel)
        delete ipLabel;
    if (maskLabel)
        delete maskLabel;
    if (gatewayLabel)
        delete gatewayLabel;
    if (dns1Label)
        delete dns1Label;
    if (dns2Label)
        delete dns2Label;
    if (ipEdit)
        delete ipEdit;
    if (maskEdit)
        delete maskEdit;
    if (gatewayEdit)
        delete gatewayEdit;
    if (dns1Edit)
        delete dns1Edit;
    if (dns2Edit)
        delete dns2Edit;
}

void AttributeWidget::initMenuList()
{
    back = new QIconView(this);
    back->setGeometry(0, 0, 320, 165);
    back->setFocusPolicy(NoFocus);
    ipLabel = new QLabel(tr("IP addresses:"), back);
    ipLabel->setGeometry(38, 6, 70, 22);
    maskLabel = new QLabel(tr("Mask"), back);
    maskLabel->setGeometry(38, 34, 70, 22);
    gatewayLabel = new QLabel(tr("Default Gateway:"), back);
    gatewayLabel->setGeometry(38, 62, 70, 22);
    dns1Label = new QLabel(tr("Preferred DNS:"), back);
    dns1Label->setGeometry(38, 90, 70, 22);
    dns2Label = new QLabel(tr("Backup DNS:"), back);
    dns2Label->setGeometry(38, 118, 70, 22);
    ipEdit = new QLineEdit(back);
    ipEdit->setMaxLength(15);
    ipEdit->setGeometry(124, 6, 120, 25);
    ipEdit->installEventFilter(this);
    maskEdit = new QLineEdit(back);
    maskEdit->setGeometry(124, 34, 120, 25);
    maskEdit->setMaxLength(15);
    gatewayEdit = new QLineEdit(back);
    gatewayEdit->setGeometry(124, 62, 120, 25);
    gatewayEdit->setMaxLength(15);
    dns1Edit = new QLineEdit(back);
    dns1Edit->setMaxLength(15);
    dns1Edit->setGeometry(124, 90, 120, 25);
    dns2Edit = new QLineEdit(back);
    dns2Edit->setMaxLength(15);
    dns2Edit->setGeometry(124, 118, 120, 25);
    if (attributeflag == 1) {
        attributeflag = 0;
        const char *p = NULL;
        QString ip = "";
        QString mask = "";
        QString gateway = "";
        ip = getIPAddress(cEquipment);
        if (checkIPAddress(ip) == 1) {
            p = noah_net_get_netmask_address(cEquipment);
            if (p)
                mask = p;
            ipEdit->setText(ip.stripWhiteSpace());
            maskEdit->setText(mask.stripWhiteSpace());
            if (!ip.isEmpty())
                gateway = getGateway(cEquipment);
            if (!gateway.isEmpty()) {
                gatewayEdit->setText(gateway.stripWhiteSpace());
                FILE *f = popen("busybox grep 'nameserver' /etc/resolv.conf  | tail -2 | sort -r  | awk -F'nameserver ' '{print $2}'", "r");
                QString dns = "";
                char line[256];
                memset(line, 0, 256);
                if (fgets(line, 256, f)) {
                    dns = QString(line);
                    int unused = dns.length();
                    if (dns.find("\n") > 0) {
                        int len = dns.length();
                        dns = dns.left(len - 1);
                    }
                    if (!dns.isEmpty())
                        dns1Edit->setText(dns.stripWhiteSpace());
                }
                if (fgets(line, 256, f)) {
                    dns = QString(line);
                    if (dns.find("\n") > 0) {
                        int len = dns.length();
                        dns = dns.left(len - 1);
                    }
                    if (!dns.isEmpty())
                        dns2Edit->setText(dns.stripWhiteSpace());
                }
                pclose(f);
            }
        }
    }
    QPushButton *ok = new QPushButton(tr("OK"), this);
    ok->setGeometry(100, 175, 60, 30);
    ok->connect(ok, SIGNAL(clicked()), this, SLOT(procOKBtnClick()));
    QPushButton *cancel = new QPushButton(tr("Cancel"), this);
    cancel->setGeometry(175, 175, 60, 30);
    cancel->connect(cancel, SIGNAL(clicked()), this, SLOT(close()));
}

void AttributeWidget::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        switch (e->key()) {
        case Key_Enter:
            procOKBtnClick();
            break;
        case Key_Escape:
            close();
            break;
        }
    }
}

void AttributeWidget::procOKBtnClick()
{
    QString ip = "";
    QString mask = "";
    QString gateway = "";
    QString dns1 = "";
    QString dns2 = "";
    int ret = 0;
    in_addr addr;
    char ipText[20];
    char maskText[20];
    char gatewayText[20];
    char dns1Text[20];
    char dns2Text[20];

    memset(ipText, 0, 20);
    memset(maskText, 0, 20);
    memset(gatewayText, 0, 20);
    memset(dns1Text, 0, 20);
    memset(dns2Text, 0, 20);
    if (ipEdit->text().isEmpty()) {
        NMMessageDialog::information(this, tr("Please enter the IP address!"), 2000, 220, 124);
        return;
    }
    strcpy(ipText, QTextCodec::codecForName("gbk")->fromUnicode(ipEdit->text()));
    ret = inet_pton(AF_INET, ipText, &addr);
    if (ret <= 0) {
        NMMessageDialog::information(this, tr("IP address is not legitimate!"), 2000, 220, 124);
        return;
    }
    ip = ipEdit->text();
    if (maskEdit->text().isEmpty()) {
        NMMessageDialog::information(this, tr("Please enter the mask!"), 2000, 220, 124);
        return;
    }
    strcpy(maskText, QTextCodec::codecForName("gbk")->fromUnicode(maskEdit->text()));
    ret = inet_pton(AF_INET, maskText, &addr);
    if (ret <= 0) {
        NMMessageDialog::information(this, tr("Mask is not legitimate!"), 2000, 220, 124);
        return;
    }
    mask = maskEdit->text();
    if (!gatewayEdit->text().isEmpty()) {
        strcpy(gatewayText, QTextCodec::codecForName("gbk")->fromUnicode(gatewayEdit->text()));
        ret = inet_pton(AF_INET, gatewayText, &addr);
        if (ret <= 0) {
            NMMessageDialog::information(this, tr("Default gateway is not legitimate!"), 2000, 220, 124);
            return;
        }
        gateway = gatewayEdit->text();
    }
    if (!dns1Edit->text().isEmpty()) {
        strcpy(dns1Text, QTextCodec::codecForName("gbk")->fromUnicode(dns1Edit->text()));
        ret = inet_pton(AF_INET, dns1Text, &addr);
        if (ret <= 0) {
            NMMessageDialog::information(this, tr("Preferred not legitimate DNS"), 2000, 220, 124);
            return;
        }
        dns1 = dns1Edit->text();
    }
    if (!dns2Edit->text().isEmpty()) {
        strcpy(dns2Text, QTextCodec::codecForName("gbk")->fromUnicode(dns2Edit->text()));
        ret = inet_pton(AF_INET, dns2Text, &addr);
        if (ret <= 0) {
            NMMessageDialog::information(this, tr("Backup not legitimate DNS"), 2000, 220, 124);
            return;
        }
        dns2 = dns2Edit->text();
    }
    NMMessageDialog::information(this, GB("正在连接网络，请稍候......"), 2500, 220, 124);
    QString file = "";
    QString cmd = "";
    if (cEquipment == NetWire) {
        file = "IPAdressWire";
        cmd = " ifconfig eth0 " + ip;
    } else if (cEquipment == NetUsbWireless) {
        file = "WIFI";
        cmd = " ifconfig rausb0 " + ip;
    } else if (cEquipment == NetInnerWireless) {
        file = "WIFI";
        cmd = " ifconfig spiwlan0 " + ip;
    }
    cmd += "  netmask   " + mask + " ; ";
    cmd += " route add default gw   " + gateway;
    QString servers = "";
    if (!dns2.isEmpty() && !dns1.isEmpty())
        servers = "nameserver " + dns1 + "\n" + "nameserver " + dns2 + "\n";
    else if (dns2.isEmpty() && !dns1.isEmpty())
        servers = "nameserver " + dns1 + "\n";
    system("echo ' ' >/etc/resolv.conf");
    QFile resolv("/etc/resolv.conf");
    if (resolv.open(IO_ReadWrite)) {
        resolv.writeBlock(servers, servers.length());
        resolv.close();
    }
    system(cmd);
    if (!gatewayEdit->text().isEmpty()) {
        char address[32];
        memset(address, 0, 32);
        strcpy(address, gatewayEdit->text());
        ret = noah_net_check_connected(cEquipment, address);
        if (ret == 1) {
            NMMessageDialog::information(this, GB("网络连接成功!"), 2000, 220, 124);
        } else {
            NMMessageDialog::information(this, GB("网络连接失败!密码错误或网络不稳定."), 2000, 220, 124);
            return;
        }
    }
    Config cfg(file);
    if (cEquipment == NetUsbWireless || cEquipment == NetInnerWireless) {
        cfg.setGroup(GBK(currentItem));
        cfg.writeEntry("IP", ip);
        cfg.writeEntry("Mask", mask);
        cfg.writeEntry("Gateway", gateway);
        cfg.writeEntry("ESSID", GBK(currentItem));
        Config list("wirelesslist");
        list.setGroup(currentItem.stripWhiteSpace());
        QString key = list.readEntry("Key");
        if (!key.isEmpty())
            cfg.writeEntry("Key", key);
        cfg.writeEntry("Type", list.readEntry("Type"));
        cfg.writeEntry("Auth", list.readEntry("Auth"));
        cfg.writeEntry("Channel", list.readEntry("Channel"));
        cfg.writeEntry("Enc", list.readEntry("Enc"));
        cfg.writeEntry("Mac", list.readEntry("Mac"));
        cfg.writeEntry("GetIPMode", 0);
        cfg.setGroup("WIFI");
        if (cEquipment == NetUsbWireless)
            cfg.writeEntry("USBWIFI", GBK(currentItem));
        else if (cEquipment == NetInnerWireless)
            cfg.writeEntry("SDWIFI", GBK(currentItem));
        cfg.writeEntry("CurrentESSID", GBK(currentItem));
        int num = cfg.readNumEntry("Num");
        if (num > 0)
            cfg.writeEntry("Num", num + 1);
        else
            cfg.writeEntry("Num", 1);
    } else if (cEquipment == NetWire) {
        cfg.setGroup(file);
        cfg.writeEntry("IP", ip);
        cfg.writeEntry("Mask", mask);
        cfg.writeEntry("Gateway", gateway);
        cfg.writeEntry("GetIPMode", 0);
    }
    cfg.write();
    system("sync");
    emit linkHotOver(cEquipment);
    close();
}

bool AttributeWidget::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::FocusOut) {
        QString ip = ipEdit->text();
        QString mask = getMask(ip);
        maskEdit->setText(mask);
        return TRUE;
    }
    return QObject::eventFilter(o, e);
}

int AttributeWidget::checkIPAddress(QString ip)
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

QString AttributeWidget::getIPAddress(int device)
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
