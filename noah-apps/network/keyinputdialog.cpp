#include "keyinputdialog.h"
#include "netutil.h"

#include <qpe/config.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include "nmmessagedialog.h"

static void toHex(const char *in, char *out);

keyInputDialog::keyInputDialog(QString)
    : NMQDialog(0, 0, FALSE, 0, TRUE)
{
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    setName("KeyInputDialog");
    setGeometry(20, 70, 280, 100);
    label = new QLabel(tr("key:"), this);
    label->setGeometry(12, 6, 60, 22);
    edit = new QLineEdit(this);
    edit->setMaxLength(64);
    edit->setGeometry(8, 32, 266, 24);
    edit->setEchoMode(QLineEdit::Password);
    Config cfg("WIFI");
    cfg.setGroup(GBK(currentItem));
    QString key = cfg.readEntry("Key");
    if (!key.isEmpty())
        edit->setText(key);
    okButton = new QPushButton(tr("OK"), this);
    okButton->setGeometry(130, 70, 60, 26);
    okButton->connect(okButton, SIGNAL(clicked()), this, SLOT(procOKBtnClick()));
    cancelButton = new QPushButton(tr("Cancel"), this);
    cancelButton->setGeometry(210, 70, 60, 26);
    cancelButton->connect(cancelButton, SIGNAL(clicked()), this, SLOT(close()));
}

keyInputDialog::~keyInputDialog()
{
    if (cancelButton)
        delete cancelButton;
    if (okButton)
        delete okButton;
    if (edit)
        delete edit;
    if (label)
        delete label;
}

void keyInputDialog::keyPressEvent(QKeyEvent *e)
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

void keyInputDialog::procOKBtnClick()
{
    if (edit->text().isEmpty()) {
        NMMessageDialog::confirm(this, tr("Please enter a password !"), tr("OK"), QString::null, 0, 0, -1, 220, 124);
        return;
    }
    Config cfg("wirelesslist");
    cfg.setGroup(GBK(currentItem));
    QString enc = cfg.readEntry("Enc");
    QString wpa = "WPA-PSK";
    QString wpa2 = "WPA2-PSK";
    QString aes = "AES";
    QString tkip = "TKIP";
    QString text = edit->text();
    char in[128];
    char out[128];
    memset(in, 0, 128);
    memset(out, 0, 128);
    if (strcmp(enc, wpa) == 0 || strcmp(enc, wpa2) == 0 || strcmp(enc, aes) == 0 || strcmp(enc, tkip) == 0) {
        if (text.length() < 8 || text.length() > 64) {
            QMessageBox::information(this, tr(""), GB("网络密码必须是128位或256位，取决\n于您的网络配置。可以输入8到63 个\nASCII字符或64个十六进制字符"), QString::null);
            return;
        } else if (text.length() == 64) {
            char s[128];
            memset(s, 0, 128);
            strcpy(s, text);
            bool wrong = FALSE;
            for (int i = 0; i < strlen(s); i++) {
                if (!((s[i] >= '0' && s[i] <= '9') || (s[i] >= 'a' && s[i] <= 'f') || (s[i] >= 'A' && s[i] <= 'F'))) {
                    QMessageBox::information(this, tr(""), GB("网络密码必须是128位或256位，取决\n于您的网络配置。可以输入8到63 个\nASCII字符或64个十六进制字符"), QString::null);
                    wrong = TRUE;
                    break;
                }
            }
            if (wrong)
                return;
        }
    } else {
        if (text.length() != 5 && text.length() != 13 && text.length() != 10 && text.length() != 26 && text.length() != 16 && text.length() != 32) {
            QMessageBox::information(this, tr(""), GB("网络密码必须是64位或128位，取决\n于您的网络配置。可以输入5或13 \nASCII字符或10 or 26十六进制字符"), QString::null);
            return;
        } else if (text.length() == 10 || text.length() == 26 || text.length() == 32) {
            char s[128];
            memset(s, 0, 128);
            strcpy(s, text);
            bool wrong = FALSE;
            for (int i = 0; i < strlen(s); i++) {
                if (!((s[i] >= '0' && s[i] <= '9') || (s[i] >= 'a' && s[i] <= 'f') || (s[i] >= 'A' && s[i] <= 'F'))) {
                    QMessageBox::information(this, tr(""), GB("网络密码必须是64位或128位，取决\n于您的网络配置。可以输入5或13 \nASCII字符或10 or 26十六进制字符"), QString::null);
                    wrong = TRUE;
                    break;
                }
            }
            if (wrong)
                return;
        }
    }
    if (!text.isEmpty()) {
        if ((text.length() == 5 || text.length() == 13 || text.length() == 16) && cfg.readEntry("Enc") == "WEP") {
            strcpy(in, text);
            toHex(in, out);
        } else {
            strcpy(out, text);
        }
    }
    QString key = out;
    cfg.writeEntry("Key", key);
    cfg.write();
    system("sync");
    emit setKeyOver(key);
    close();
}

static void toHex(const char *in, char *out)
{
    unsigned char c = 0;

    if (in == NULL || out == NULL)
        return;
    while (*in || *out) {       // out is empty here
        c = *in;
        sprintf(out, "%02X", c);
        in++;
        out += 2;
    }
}
