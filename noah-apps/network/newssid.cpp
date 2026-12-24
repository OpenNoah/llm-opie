#include "newssid.h"
#include "netutil.h"

#include <qpe/config.h>
#include <qmessagebox.h>
#include "nmmessagedialog.h"

NewSSID::NewSSID(QString)
    : NMQDialog(0, 0, FALSE, 0, TRUE)
{
    setCaption(tr("New"));
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    setName("NewSSID");
    initMenuList();
    setFocusPolicy(StrongFocus);
    setFixedSize(320, 240);
    move(-1, -1);
    showMaximized();
}

NewSSID::~NewSSID()
{
    if (ssidLabel)
        delete ssidLabel;
    if (ssidEdit)
        delete ssidEdit;
    if (ipLabel)
        delete ipLabel;
#ifndef __mips__
    // Vendor bug: the group deletes its buttons and field, they are deleted again below
    delete autoButton;
    delete manualButton;
    delete ipEdit;
    delete noneButton;
    delete wepButton;
    delete keyEdit;
    autoButton = manualButton = noneButton = wepButton = NULL;
    ipEdit = keyEdit = NULL;
#endif
    if (ipGroup)
        delete ipGroup;
    if (autoButton)
        delete autoButton;
    if (manualButton)
        delete manualButton;
    if (ipEdit)
        delete ipEdit;
    if (safetyLabel)
        delete safetyLabel;
    if (safetyGroup)
        delete safetyGroup;
    if (noneButton)
        delete noneButton;
    if (wepButton)
        delete wepButton;
    if (keyEdit)
        delete keyEdit;
    if (okButton)
        delete okButton;
    if (cancelButton)
        delete cancelButton;
    if (back)
        delete back;
}

void NewSSID::initMenuList()
{
    back = new QIconView(this);
    back->setGeometry(0, 0, 320, 165);
    back->setFocusPolicy(NoFocus);
    ssidLabel = new QLabel(tr("SSID"), back);
    ssidLabel->setGeometry(8, 6, 60, 22);
    ssidEdit = new QLineEdit(back);
    ssidEdit->setGeometry(80, 6, 138, 24);
    ipLabel = new QLabel(tr("IP Adress"), back);
    ipLabel->setGeometry(8, 38, 66, 22);
    ipGroup = new QButtonGroup(back);
    ipGroup->setGeometry(78, 36, 220, 60);
    ipGroup->setExclusive(TRUE);
    ipGroup->setFrameStyle(QFrame::NoFrame);
    autoButton = new QRadioButton(tr("Auto"), ipGroup);
    autoButton->setGeometry(2, 2, 80, 24);
    autoButton->setChecked(TRUE);
    autoButton->connect(autoButton, SIGNAL(clicked()), this, SLOT(activateIPEdit()));
    ipEdit = new QLineEdit(ipGroup);
    ipEdit->setGeometry(84, 32, 120, 24);
    ipEdit->setEnabled(FALSE);
    manualButton = new QRadioButton(tr("Manual"), ipGroup);
    manualButton->setGeometry(2, 32, 80, 24);
    manualButton->connect(manualButton, SIGNAL(clicked()), this, SLOT(activateIPEdit()));
    safetyLabel = new QLabel(tr("Safety"), back);
    safetyLabel->setGeometry(8, 98, 66, 22);
    safetyGroup = new QButtonGroup(back);
    safetyGroup->setGeometry(78, 96, 220, 60);
    safetyGroup->setExclusive(TRUE);
    safetyGroup->setFrameStyle(QFrame::NoFrame);
    noneButton = new QRadioButton(tr("nothing"), safetyGroup);
    noneButton->setGeometry(2, 2, 80, 24);
    noneButton->setChecked(TRUE);
    noneButton->connect(noneButton, SIGNAL(clicked()), this, SLOT(activateWEPEdit()));
    wepButton = new QRadioButton(tr("WEP"), safetyGroup);
    wepButton->setGeometry(2, 32, 80, 24);
    keyEdit = new QLineEdit(safetyGroup);
    keyEdit->setGeometry(84, 32, 120, 24);
    keyEdit->setEnabled(FALSE);
    keyEdit->setEchoMode(QLineEdit::Password);
    wepButton->connect(wepButton, SIGNAL(clicked()), this, SLOT(activateWEPEdit()));
    okButton = new QPushButton(tr("OK"), this);
    okButton->setGeometry(150, 175, 60, 30);
    okButton->connect(okButton, SIGNAL(clicked()), this, SLOT(procOKBtnClick()));
    cancelButton = new QPushButton(tr("Cannel"), this);
    cancelButton->setGeometry(220, 175, 60, 30);
    cancelButton->connect(cancelButton, SIGNAL(clicked()), this, SLOT(close()));
}

void NewSSID::keyPressEvent(QKeyEvent *e)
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

void NewSSID::procOKBtnClick()
{
    Config cfg("wirelesslist");
    cfg.setGroup(ssidEdit->text());
    cfg.writeEntry("ESSID", ssidEdit->text());
    char enc[20];
    char key[128];
    memset(enc, 0, 20);
    memset(key, 0, 128);
    if (ssidEdit->text().isEmpty()) {
        NMMessageDialog::information(this, GB("SSID不能为空!"), GB("确定"), QString::null, QString::null);
        return;
    }
    if (autoButton->isChecked()) {
        cfg.writeEntry("GetIPMode", 1);
    } else if (manualButton->isChecked()) {
        if (ipEdit->text().isEmpty()) {
            NMMessageDialog::information(this, tr("Please enter the IP address!"), 2000, 220, 124);
            return;
        }
        QString ip = ipEdit->text();
        ip.truncate(8);
        if (ip.compare("169.254.") == 0) {
            in_addr addr;
            char text[20];
            memset(text, 0, 20);
            strcpy(text, QTextCodec::codecForName("gbk")->fromUnicode(ipEdit->text()));
            int ret = inet_pton(AF_INET, text, &addr);
            if (ret <= 0) {
                NMMessageDialog::information(this, tr("IP address is not legitimate!"), 2000, 220, 124);
                return;
            }
            cfg.writeEntry("GetIPMode", 0);
            cfg.writeEntry("IP", ipEdit->text());
        } else {
            NMMessageDialog::information(this, GB("IP地址必须在 169.254. 段内!"), GB("确定"), QString::null, QString::null);
            return;
        }
    } else {
        NMMessageDialog::information(this, GB("请选择获取IP地址方式!"), 2000, 220, 124);
        return;
    }
    if (noneButton->isChecked()) {
        cfg.writeEntry("Enc", "NONE");
        strcpy(enc, "NONE");
    } else if (wepButton->isChecked()) {
        QString text = keyEdit->text();
        if (text.isEmpty()) {
            NMMessageDialog::confirm(this, GB("请输入网络密码!"), tr("OK"), QString::null, 0, 0, -1, 220, 124);
            return;
        }
        if (text.length() != 5 && text.length() != 13 && text.length() != 10 && text.length() != 26) {
            QMessageBox::information(this, tr(""), GB("网络密码必须是40位或104位，取决\n于您的网络配置。可以输入5或13 \nASCII字符或10 or 26十六进制字符"), QString::null);
            return;
        } else if (text.length() == 10 || text.length() == 26) {
            char s[32];
            memset(s, 0, 32);
            strcpy(s, text);
            bool wrong = FALSE;
            for (int i = 0; i < strlen(s); i++) {
                if (!((s[i] >= '0' && s[i] <= '9') || (s[i] >= 'a' && s[i] <= 'f') || (s[i] >= 'A' && s[i] <= 'F'))) {
                    QMessageBox::information(this, tr(""), GB("网络密码必须是40位或104位，取决\n于您的网络配置。可以输入5或13 \nASCII字符或10 or 26十六进制字符"), QString::null);
                    wrong = TRUE;
                    break;
                }
            }
            if (wrong)
                return;
        }
        cfg.writeEntry("Enc", "WEP");
        cfg.writeEntry("key", keyEdit->text());
        strcpy(key, QTextCodec::codecForName("gbk")->fromUnicode(keyEdit->text()));
        strcpy(enc, "WEP");
    } else {
        NMMessageDialog::information(this, GB("请选择安全类型!"), 3000, 220, 124);
        return;
    }
    char essid[100];
    memset(essid, 0, 100);
    strcpy(essid, QTextCodec::codecForName("gbk")->fromUnicode(ssidEdit->text()));
    int ret = noah_net_set_param(cEquipment, essid, "", enc, "Adhoc", 0, key);
    if (ret == 0)
        NMMessageDialog::information(this, GB("新建失败!"), 2000, 220, 124);
    QString ip = "";
    if (autoButton->isChecked()) {
        NMMessageDialog::information(this, GB("正在获取IP，请稍候......"), 2000, 220, 124);
        ip = autoGetIP(cEquipment);
        if (ip.isEmpty())
            ip = noah_net_calc_ip(cEquipment);
        if (ip.isEmpty()) {
            NMMessageDialog::information(this, tr("Fail to get IP address!"), 2000, 220, 124);
            return;
        }
    } else {
        ip = ipEdit->text();
    }
    QString mask = getMask(ip);
    NMMessageDialog::information(this, GB("正在新建中,请稍候......"), 2000, 220, 124);
    cfg.writeEntry("IP", ip);
    cfg.write();
    system("sync");
    {
        QString cmd = "";
        if (cEquipment == NetUsbWireless)
            cmd = " ifconfig rausb0 " + ip;
        else if (cEquipment == NetInnerWireless)
            cmd = " ifconfig spiwlan0 " + ip;
        system(cmd);
        Config wifi("WIFI");
        wifi.setGroup(ssidEdit->text());
        wifi.writeEntry("ESSID", ssidEdit->text());
        wifi.writeEntry("Key", key);
        wifi.writeEntry("IP", ip.stripWhiteSpace());
        wifi.writeEntry("Mask", mask);
        wifi.writeEntry("Gateway", "");
        wifi.writeEntry("Type", "Adhoc");
        wifi.writeEntry("Auth", "");
        wifi.writeEntry("Channel", 0);
        wifi.writeEntry("Enc", QString(enc));
        wifi.writeEntry("Mac", "");
        if (autoButton->isChecked())
            wifi.writeEntry("GetIPMode", 1);
        else
            wifi.writeEntry("GetIPMode", 0);
        wifi.setGroup("WIFI");
        if (cEquipment == NetUsbWireless)
            wifi.writeEntry("USBWIFI", ssidEdit->text());
        else if (cEquipment == NetInnerWireless)
            wifi.writeEntry("SDWIFI", ssidEdit->text());
        wifi.writeEntry("CurrentESSID", ssidEdit->text());
        wifi.write();
        system("sync");
    }
    emit newSSIDOver();
    close();
}

void NewSSID::activateIPEdit()
{
    if (manualButton->isChecked()) {
        ipEdit->setEnabled(TRUE);
        ipEdit->setText("169.254.");
    } else {
        ipEdit->setText("");
        ipEdit->setEnabled(FALSE);
    }
}

void NewSSID::activateWEPEdit()
{
    if (wepButton->isChecked())
        keyEdit->setEnabled(TRUE);
    else
        keyEdit->setEnabled(FALSE);
}
