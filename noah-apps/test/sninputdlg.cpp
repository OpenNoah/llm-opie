// The serial number of the device: 10 digits and 2 digits that follow from them (CRC32 of the 10, mod 100).
// It can be typed as long as there is none of 12 digits. After that only a key file changes it.
#include "sninputdlg.h"
#include <stdio.h>
#include <stdlib.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qlayout.h>
#include <qfile.h>
#include <qregexp.h>
#include <qmessagebox.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include "sninput.h"
#include "deletepointer.h"
#include <qpe/noahfileops.h>   /* empty on the device */

#ifndef NOAH_HOST_PORT
// libserialnum.so
extern "C" {
int getserialnum(char *serial);
int setserialnum(const char *serial);
}
#endif

static const unsigned int s_crcTable[256] = {
    0x00000000, 0x77073096, 0xee0e612c, 0x990951ba, 0x076dc419, 0x706af48f,
    0xe963a535, 0x9e6495a3, 0x0edb8832, 0x79dcb8a4, 0xe0d5e91e, 0x97d2d988,
    0x09b64c2b, 0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
    0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7,
    0x136c9856, 0x646ba8c0, 0xfd62f97a, 0x8a65c9ec, 0x14015c4f, 0x63066cd9,
    0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
    0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c,
    0xdbbbc9d6, 0xacbcf940, 0x32d86ce3, 0x45df5c75, 0xdcd60dcf, 0xabd13d59,
    0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
    0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924,
    0x2f6f7c87, 0x58684c11, 0xc1611dab, 0xb6662d3d, 0x76dc4190, 0x01db7106,
    0x98d220bc, 0xefd5102a, 0x71b18589, 0x06b6b51f, 0x9fbfe4a5, 0xe8b8d433,
    0x7807c9a2, 0x0f00f934, 0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x086d3d2d,
    0x91646c97, 0xe6635c01, 0x6b6b51f4, 0x1c6c6162, 0x856530d8, 0xf262004e,
    0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
    0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65,
    0x4db26158, 0x3ab551ce, 0xa3bc0074, 0xd4bb30e2, 0x4adfa541, 0x3dd895d7,
    0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
    0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa,
    0xbe0b1010, 0xc90c2086, 0x5768b525, 0x206f85b3, 0xb966d409, 0xce61e49f,
    0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
    0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x03b6e20c, 0x74b1d29a,
    0xead54739, 0x9dd277af, 0x04db2615, 0x73dc1683, 0xe3630b12, 0x94643b84,
    0x0d6d6a3e, 0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0x0a00ae27, 0x7d079eb1,
    0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb,
    0x196c3671, 0x6e6b06e7, 0xfed41b76, 0x89d32be0, 0x10da7a5a, 0x67dd4acc,
    0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
    0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b,
    0xd80d2bda, 0xaf0a1b4c, 0x36034af6, 0x41047a60, 0xdf60efc3, 0xa867df55,
    0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
    0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28,
    0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7, 0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d,
    0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x026d930a, 0x9c0906a9, 0xeb0e363f,
    0x72076785, 0x05005713, 0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0x0cb61b38,
    0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7, 0x0bdbdf21, 0x86d3d2d4, 0xf1d4e242,
    0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
    0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69,
    0x616bffd3, 0x166ccf45, 0xa00ae278, 0xd70dd2ee, 0x4e048354, 0x3903b3c2,
    0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
    0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9,
    0xbdbdf21c, 0xcabac28a, 0x53b39330, 0x24b4a3a6, 0xbad03605, 0xcdd70693,
    0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
    0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d,
};

const char *keyFile = "/mnt/UsrDisk/extsn.bin";             // RE: not used
static const QString s_path("/Settings/serialnumber/");     // RE: not used
static const QString s_default("162");
static int s_length = LENGTH1 + LENGTH2 + LENGTH3;          // vendor: works only because sninput.cpp sets them without code

SnInputDlg::SnInputDlg(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    setBackgroundMode(PaletteBase);
    setCaption(tr("系列号输入"));
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);
    Global::setInputMethods(2);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    m_editing = true;
    initSn();

    m_name = new QLabel(tr("输入序列号:"), this);
    m_input = new SnInput(this);
    m_input->setText(m_serial);

    m_save = new QPushButton(tr("保存"), this);
    m_save->setFixedWidth(60);
    m_save->setAutoDefault(TRUE);
    m_save->setFocusPolicy(NoFocus);
    if (m_serial.length() == s_length)
        changeState();

    m_row = new QHBoxLayout();
    m_row->addWidget(m_name);
    m_row->addWidget(m_input);
    m_row->setAlignment(AlignLeft);

    m_buttons = new QHBoxLayout();
    m_buttons->addWidget(m_save);
    m_buttons->setAlignment(AlignRight);

    m_layout = new QVBoxLayout(this, 5);
    m_layout->addLayout(m_row);
    m_layout->addLayout(m_buttons);
    m_layout->setAlignment(AlignCenter);

    connect(m_save, SIGNAL(clicked()), this, SLOT(saveSn()));
    showMaximized();
}

// Esc looks for the key file, if up, up, down, down came before it.
void SnInputDlg::keyPressEvent(QKeyEvent *e)
{
    static const int keys[4] = { Key_Up, Key_Up, Key_Down, Key_Down };

    if (!e)
        return;
    int key = e->key();
    if (m_editing) {
        if (key != Key_Return && key != Key_Enter)
            QDialog::keyPressEvent(e);
        else
            saveSn();
    } else if (key == Key_Escape) {
        int i;
        for (i = 0; i < 4; i++)
            if (m_keys[i] != keys[i])
                break;
        if (i != 4) {
            accept();
            return;
        }
#ifndef NOAH_HOST_PORT                  // never here: only a saved number ends the editing
        int result = CheckKeyFile();
        QString text;
        switch (result) {
        case 0:
            accept();
            return;
        case 1:
            text = tr("密钥文件损坏");
            break;
        case 2:
            text = tr("无效密钥文件");
            break;
        case 3:
            text = tr("修改序列号成功");
            break;
        default:
            printf("error return;\n");
            break;
        }
        QMessageBox box(tr("提示"), text, QMessageBox::Information, 0, 0, 0, this, 0, TRUE, WStyle_DialogBorder);
        QTimer::singleShot(1500, &box, SLOT(reject()));
        box.exec();
        accept();
#endif
    } else {
        m_keys[0] = m_keys[1];
        m_keys[1] = m_keys[2];
        m_keys[2] = m_keys[3];
        m_keys[3] = key;
    }
}

void SnInputDlg::saveSn()
{
    if (!(m_serial == m_input->text())) {
        unsigned int length = m_input->text().length();
        if (length < s_length) {
            QString text = tr("需要12位数据");
            QMessageBox box(tr("提示"), text, QMessageBox::Information, 0, 0, 0, this, 0, TRUE, WStyle_DialogBorder);
            QTimer::singleShot(1500, &box, SLOT(reject()));
            box.exec();
            return;
        }
        if (!CheckSN(m_input->text())) {
            QString text = tr("校验失败，请检查输入");
            QMessageBox box(tr("提示"), text, QMessageBox::Information, 0, 0, 0, this, 0, TRUE, WStyle_DialogBorder);
            QTimer::singleShot(1500, &box, SLOT(reject()));
            box.exec();
            return;
        }
        m_serial = m_input->text();
        const char *serial = m_serial.latin1();
        printf("save serialNum is %s\n", serial);
#ifdef NOAH_HOST_PORT
        noahLeftOut(this, tr("把序列号写入原机的闪存。"),
                    tr("它会直接写入存储设备，而且这个版本没有序列号。输入的号码校验正确，但没有保存。"));
#else
        setserialnum(serial);
        changeState();
#endif
    }
    accept();
}

SnInputDlg::~SnInputDlg()
{
    DELETE(m_row);
    DELETE(m_buttons);
    DELETE(m_layout);
    DELETE(m_name);
    DELETE(m_input);
    DELETE(m_save);
}

void SnInputDlg::initSn()
{
#ifndef NOAH_HOST_PORT                  // ports have none: the default is shown
    char *serial = new char[20];
    getserialnum(serial);
    m_serial = serial;
#endif

    int length = 0;
    QRegExp digits(QString::fromLatin1("[0-9]*"));
    digits.match(m_serial, 0, &length);
    printf("num length is %d\n", length);
    if (length != s_length || !CheckSN(m_serial))
        m_serial = s_default + "1";
#ifndef NOAH_HOST_PORT
    delete serial;                                          // vendor: delete [] is missing
#endif
}

#ifndef NOAH_HOST_PORT
// extsn.bin has 512 bytes: 16 not looked at, the old number, 4 not looked at, the new number, 36 not looked at,
// two sums, 24 bytes that follow from the two numbers and the sums.
// 0: no file, 1: cannot be read, 2: not valid for this device, 3: the new number is set
int SnInputDlg::CheckKeyFile()
{
    QString name = searchFile();
    if (name == "")
        return 0;
    FILE *fp = fopen(qstrdup(name.latin1()), "rb");         // vendor: the copy is never freed
    if (!fp)
        return 0;
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);
    if (size != 512) {
        fclose(fp);
        return 2;
    }

    unsigned char head[80];
    if (fread(head, 1, 80, fp) != 80) {
        fclose(fp);
        return 1;
    }
    int i;
    for (i = 0; i < 12; i++) {
        if ((unsigned char)(head[16 + i] - '0') > 9 || (unsigned char)(head[32 + i] - '0') > 9) {
            fclose(fp);
            return 2;
        }
    }
    QString serial;
    for (i = 0; i < 12; i++)
        serial += (char)head[32 + i];
    if (!CheckSN(serial)) {
        fclose(fp);
        return 2;
    }
    QString old;
    for (i = 0; i < 12; i++)
        old += (char)head[16 + i];
    if (old != m_serial) {
        fclose(fp);
        return 2;
    }

    unsigned int sums[2];
    if (fread(sums, 4, 2, fp) != 2) {
        fclose(fp);
        return 1;
    }
    unsigned int sum1 = 0;
    for (i = 0; i < 48; i++)
        sum1 += head[i];
    if (sums[0] != sum1) {
        fclose(fp);
        return 2;
    }
    unsigned int sum2 = 0;
    for (i = 0; i < 12; i += 2) {
        sum2 += head[17 + i];
        sum2 += head[32 + i];
    }
    sum2 += 0x1d921;
    if (sum2 != sums[1]) {
        fclose(fp);
        return 2;
    }

    unsigned char key[24];
    for (i = 0; i < 24; i += 2) {
        key[i] = head[16 + i / 2];
        key[i + 1] = head[32 + i / 2];
    }
    unsigned char s14 = (sum1 >> 24) & 0xff;
    unsigned char s13 = (sum1 >> 16) & 0xff;
    unsigned char s12 = (sum1 >> 8) & 0xff;
    unsigned char s11 = sum1 & 0xff;
    unsigned char s24 = (sum2 >> 24) & 0xff;
    unsigned char s23 = (sum2 >> 16) & 0xff;
    unsigned char s22 = (sum2 >> 8) & 0xff;
    unsigned char s21 = sum2 & 0xff;
    for (i = 0; i < 24; i += 8) {                           // vendor: only byte 0 of each 8 goes into the result
        key[i] = s11 ^ key[i];
        key[i + 1] = s12 ^ key[i];
        key[i + 2] = s13 ^ key[i + 1];
        key[i + 3] = s14 ^ key[i + 2];
        key[i + 4] = s21 ^ key[i + 3];
        key[i + 5] = s22 ^ key[i + 4];
        key[i + 6] = s23 ^ key[i + 5];
        key[i + 7] = s24 ^ key[i + 6];
    }
    unsigned char right[24];
    if (fread(right, 1, 24, fp) != 24) {
        fclose(fp);
        return 1;
    }
    fclose(fp);
    for (i = 0; i < 24; i++) {
        if (key[i] != right[i])
            return 2;
    }
    m_input->setText(serial);
    m_serial = serial;
    setserialnum(m_serial.latin1());
    return 3;
}

#endif

bool SnInputDlg::CheckSN(QString serial)
{
    QString check = serial.left(10);
    check = CrcString(check);
    int number = check.toLong(0, 16) % 100;
    if (number < 0)
        number = -number;
    check = QString::number((long)number);
    if (number < 10)
        check = "0" + check;
    printf("serial num is %s\n", (serial.left(10) + check).latin1());
    if (check != serial.right(2))
        return false;
    return true;
}

#ifndef NOAH_HOST_PORT
// The first line of a list of all files with this name.
QString SnInputDlg::searchFile()
{
    QString command("find /mnt/UsrDisk/ -name extsn.bin -print > /tmp/testsnextsn.lst");
    system(command.latin1());
    QString command2("find /mnt/mmc/ -name extsn.bin -print >> /tmp/testsnextsn.lst");
    system(command2.latin1());

    QFile list("/tmp/testsnextsn.lst");
    QString line;
    if (list.open(IO_ReadOnly)) {
        if (list.readLine(line, 1024) != -1)
            line = line.replace(QRegExp("\n"), QString::null);
        else
            line = "";
        list.close();
        list.remove();
    } else
        line = "";
    return line;
}

#endif

void SnInputDlg::changeState()
{
    if (m_editing) {
        m_editing = false;
        m_input->setReadOnly(true);
        m_save->setEnabled(FALSE);
        QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
        m_keys[0] = 0;
        m_keys[1] = 0;
        m_keys[2] = 0;
        m_keys[3] = 0;
    } else {
        m_editing = true;
        m_input->setReadOnly(false);
        m_save->setEnabled(TRUE);
        QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
        Global::showInputMethod();
        m_keys[0] = 0;
        m_keys[1] = 0;
        m_keys[2] = 0;
        m_keys[3] = 0;
    }
}

QString SnInputDlg::CrcString(QString text)
{
    int crc = 0;
    int length = text.length();
    for (int i = 0; i < length; i++)
        crc = s_crcTable[(unsigned char)(crc ^ text.at(i).latin1())] ^ ((crc >> 8) & 0x00ffffff);
    return QString::number((long)crc, 16);
}

// RE: nothing calls it, the name is not known.
QString SnInputDlg::serial()
{
    return m_serial;
}
