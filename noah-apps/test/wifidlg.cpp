// The WiFi module (Marvell 8686 on SPI): power, driver, scan, throughput, sleep, ad-hoc. All with shell commands.
// RE: the names and keys of the networks of the factory are not here. They come from the firmware (vendorkeys.h).
#include "wifidlg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <qpushbutton.h>
#include <qbuttongroup.h>
#include <qlayout.h>
#include <qtextbrowser.h>
#include <qapplication.h>
#include <opie2/odebug.h>
#ifndef NOAH_HOST_PORT
#include "vendorkeys.h"
#endif
#include "deletepointer.h"
#include <qpe/noahfileops.h>   /* empty on the device */

using namespace Opie::Core;

#ifdef NOAH_HOST_PORT
// Ports: none of the shell commands, a message for each button.
void WiFiDlg::respondButton(int id)
{
    static const struct {
        const char *does;
        const char *why;
    } tests[14] = {
        { "接通无线模块的电源（写 /proc/jz/gpio）。",
          "电脑没有这种电源开关。" },
        { "卸载并重新加载 Marvell 8686 无线网卡的内核驱动（rmmod、insmod），设置地区代码。",
          "它会更换系统内核的模块，可能使电脑死机。" },
        { "搜索无线网络，检查工厂四个测试热点的信号强度。",
          "它需要原机的无线网卡，而且工厂的热点不在这里。" },
        { "让无线模块进入深度睡眠，再按一次唤醒。",
          "它会修改您电脑的网络设置，甚至中断网络连接。" },
        { "连接工厂的测试热点 1，取得地址，并启动测速程序 endpoint。",
          "它会修改您电脑的网络设置，甚至中断网络连接。" },
        { "连接工厂的测试热点 2，取得地址，并启动测速程序 endpoint。",
          "它会修改您电脑的网络设置，甚至中断网络连接。" },
        { "连接工厂的测试热点 3，取得地址，并启动测速程序 endpoint。",
          "它会修改您电脑的网络设置，甚至中断网络连接。" },
        { "连接工厂的测试热点 4，取得地址，并启动测速程序 endpoint。",
          "它会修改您电脑的网络设置，甚至中断网络连接。" },
        { "打开或关闭无线网卡的省电模式。",
          "它会修改您电脑的网络设置，甚至中断网络连接。" },
        { "把无线网卡改为 Ad-Hoc 模式，连接参考机，用 ping 和 iperf 测速。",
          "它会修改您电脑的网络设置，甚至中断网络连接。" },
        { "停用无线网卡，卸载驱动并切断电源。",
          "它会中断您电脑的网络连接。" },
        { "搜索第一组生产线热点，检查信号强度。",
          "它需要原机的无线网卡，而且工厂的热点不在这里。" },
        { "搜索第二组生产线热点，检查信号强度。",
          "它需要原机的无线网卡，而且工厂的热点不在这里。" },
        { "把本机设为 Ad-Hoc 参考机：固定地址，并启动 iperf 服务器。",
          "它会修改您电脑的网络设置，甚至中断网络连接。" },
    };

    if (id >= 0 && id < 14)
        noahLeftOut(this, tr(tests[id].does), tr(tests[id].why));
}
#else
#define APPEND(text) m_text = m_text + tr(text)

// One of the four access points for the throughput test
#define THROUGHPUT(ssid)                                                                   \
    if (m_endpoint == 1) {                                                                 \
        system("killall endpoint");                                                        \
        APPEND("吞吐量测试关闭\n");                                                        \
        m_browser->setText(m_text);                                                        \
        m_endpoint = 2;                                                                    \
    } else if (m_endpoint == 2) {                                                          \
        system("/opt/QtPalmtop/bin/throughput_test/endpoint &");                           \
        APPEND("吞吐量测试开启 \n");                                                       \
        m_browser->setText(m_text);                                                        \
        m_endpoint = 1;                                                                    \
    } else {                                                                               \
        m_browser->setText(tr("正在从" ssid "获取IP... \n"));                              \
        qApp->processEvents();                                                             \
        system("iwconfig spiwlan0 key s:\"" TEST_WIFI_KEY "\" key on essid \"" ssid "\""); \
        system("rm /tmp/tmp_info");                                                        \
        i = 3;                                                                             \
        while (i--) {                                                                      \
            system("udhcpc -n -q -i spiwlan0 -s /etc/udhcpc.script > /tmp/tmp_info");      \
            ret = read_Ip_Info();                                                          \
            if (!ret)                                                                      \
                break;                                                                     \
        }                                                                                  \
        if (ret)                                                                           \
            m_browser->setText(tr("连接到" ssid "失败"));                                  \
        else {                                                                             \
            m_text = tr("连接到" ssid "成功，动态获取IP: ") + m_text + tr("\n");           \
            m_browser->setText(m_text);                                                    \
            system("/opt/QtPalmtop/bin/throughput_test/endpoint &");                       \
            APPEND("吞吐量测试开启 \n");                                                   \
            m_browser->setText(m_text);                                                    \
            m_endpoint = 1;                                                                \
        }                                                                                  \
    }

// Up to five scans; "pass" means four networks of the set, each better than -75 dBm.
#define SCAN(mode, searching, failed, good, bad)                        \
    i = 5;                                                              \
    while (i--) {                                                       \
        m_browser->setText(tr(searching));                              \
        qApp->processEvents();                                          \
        system("iwlist spiwlan0 scan > /tmp/tmp_info");                 \
        system("cat /tmp/tmp_info");                                    \
        m_scans++;                                                      \
        memset(&pass, 0, sizeof(pass));                                 \
        flag = readInfo(&pass, mode);                                   \
        if (pass == 1)                                                  \
            break;                                                      \
        if (flag == 1)                                                  \
            break;                                                      \
        sleep(1);                                                       \
    }                                                                   \
    if (flag)                                                           \
        APPEND(failed);                                                 \
    else if (pass == 1)                                                 \
        APPEND(good);                                                   \
    else                                                                \
        APPEND(bad);                                                    \
    m_browser->setText(m_text);                                         \
    printf("flag=%d  pass=%d \n ", flag, pass);

// RE: the numbers are the order in which the buttons were made.
void WiFiDlg::respondButton(int id)
{
    int i;
    int ret;
    int flag;
    int pass;

    switch (id) {
    case 0:
        if (m_hasPower)
            m_browser->setText(tr("模块电源已开启 \n"));
        else {
            system("echo \"C11_H\">/proc/jz/gpio");
            system(" usleep 200000 ");
            m_browser->setText(tr("模块电源开启 \n "));
            m_hasPower = true;
        }
        break;
    case 1:
        if (!m_hasPower)
            m_browser->setText(tr("模块电源为关闭状态不能加载 \n"));
        else {
            m_browser->setText(tr("模块加载中...\n"));
            system("iwpriv spiwlan0 deauth");
            system("ifconfig spiwlan0 down");
            system("rmmod /lib/modules/gspi8686.ko");
            system(" usleep 200000 ");
            system("rmmod /lib/modules/gspi.ko");
            system(" usleep 200000 ");
            system("sleep 1");
            system("insmod /lib/modules/gspi.ko clkdiv=4 chipselect=0 gspi_irq_pin=80 gspi_reset_pin=79");
            system("insmod /lib/modules/gspi8686.ko helper_name=/lib/FwImage/helper_gspi.bin fw_name=/lib/FwImage/gspi8686.bin");
            system("ifconfig spiwlan0 up");
            system("iwconfig spiwlan0 mode managed");
            system("iwpriv spiwlan0 setregioncode 0x30");
            m_browser->setText(tr("加载模块驱动完成 \n"));
        }
        break;
    case 2: {
        SCAN(0, "正在搜索无线网络...\n", "搜索网络失败FAIL\n", "搜索网络测试OK\n", "搜索网络测试FAIL\n")
        break;
    }
    case 3:
        if (m_isSleeping) {
            system("iwpriv spiwlan0 deepsleep 0");
            m_browser->setText(tr("深度睡眠唤醒\n "));
            m_isSleeping = false;
        } else {
            system("iwpriv spiwlan0 deepsleep 1");
            m_browser->setText(tr("进入深度睡眠 \n "));
            m_isSleeping = true;
        }
        break;
    case 4: {
        THROUGHPUT(TEST_WIFI_AP1)
        break;
    }
    case 5: {
        THROUGHPUT(TEST_WIFI_AP2)
        break;
    }
    case 6: {
        THROUGHPUT(TEST_WIFI_AP3)
        break;
    }
    case 7: {
        THROUGHPUT(TEST_WIFI_AP4)
        break;
    }
    case 8:
        if (m_isPowerSave) {
            system("iwconfig spiwlan0 power off");
            m_browser->setText(tr("关闭 power saving \n"));
            m_isPowerSave = false;
        } else {
            system("iwconfig spiwlan0 power on");
            m_browser->setText(tr("开启 power saving \n"));
            m_isPowerSave = true;
        }
        break;
    case 9:
        m_text = tr("搜索AD-HOC设备\n");
        m_browser->setText(m_text);
        qApp->processEvents();
        system("iwpriv spiwlan0 setregioncode 0x30");
        system("iwconfig spiwlan0 mode ad-hoc");
        system("iwconfig spiwlan0 channel 9");
        system("iwconfig spiwlan0 key s:\"" TEST_ADHOC_KEY "\" key on essid \"" TEST_ADHOC_NAME "\"");
        system("rm /tmp/tmp_info");
        system("/sbin/noah_net_manager.sh  noah_net_scan_site 3 > /tmp/tmp_info");
        if (read_Adhoc_Info() > 0) {
            APPEND("没有找到AD-HOC设备 \n");
            m_browser->setText(m_text);
        } else {
            qApp->processEvents();
            APPEND("正在连接到192.168.8.123 ...  ");
            m_browser->setText(m_text);
            qApp->processEvents();
            system("ping 192.168.8.123 -c 4 > /tmp/tmp_info");
            system("cat /tmp/tmp_info");
            if (read_ping_Info()) {
                APPEND("成功 \n");
                m_browser->setText(m_text);
            } else {
                APPEND("失败 \n");
                m_browser->setText(m_text);
                break;
            }
            qApp->processEvents();
            APPEND("AD-HOC流量测试: \n");
            qApp->processEvents();
            m_browser->setText(m_text);
            system("/opt/QtPalmtop/bin/throughput_test/iperf -c 192.168.8.123 > /tmp/tmp_info");
            pass = 0;
            if (read_Adhoc_throughput(&pass))
                APPEND("流量测试失败 \n");
            else if (pass == 1)
                APPEND("流量测试OK \n");
            else
                APPEND("流量测试FAIL \n");
            m_browser->setText(m_text);
            system("iwconfig spiwlan0 mode managed");
        }
        break;
    case 10:
        system("iwpriv spiwlan0 deauth");
        system("ifconfig spiwlan0 down");
        system("rmmod /lib/modules/gspi8686.ko");
        system(" usleep 200000 ");
        system("rmmod /lib/modules/gspi.ko");
        system(" usleep 200000 ");
        m_text = tr("WiFi模块卸载\n");
        m_browser->setText(m_text);
        qApp->processEvents();
        system("echo \"C11_L\">/proc/jz/gpio");
        APPEND("模块电源关闭 \n ");
        m_browser->setText(m_text);
        qApp->processEvents();
        m_hasPower = false;
        break;
    case 11: {
        SCAN(1, "正在搜索无线网络1...\n", "搜索网络1失败FAIL\n", "成品搜索网络1测试OK\n", "成品搜索网络1测试FAIL\n")
        break;
    }
    case 12: {
        SCAN(2, "正在搜索无线网络2...\n", "搜索网络2失败FAIL\n", "成品搜索网络2测试OK\n", "成品搜索网络2测试FAIL\n")
        break;
    }
    case 13:
        m_browser->setText(tr("设置AD-HOC测试参考机模式\n "));
        qApp->processEvents();
        if (!m_isReference) {
            m_powerOn->setEnabled(FALSE);
            m_load->setEnabled(FALSE);
            m_scan->setEnabled(FALSE);
            m_sleep->setEnabled(FALSE);
            m_powerSave->setEnabled(FALSE);
            m_throughput1->setEnabled(FALSE);
            m_throughput2->setEnabled(FALSE);
            m_throughput3->setEnabled(FALSE);
            m_throughput4->setEnabled(FALSE);
            m_adhoc->setEnabled(FALSE);
            m_powerOff->setEnabled(FALSE);
            m_scan1->setEnabled(FALSE);
            m_scan1->setEnabled(FALSE);         // vendor: m_scan2 is meant, it stays enabled
            system("iwpriv spiwlan0 setregioncode 0x30");
            system("iwconfig spiwlan0 mode ad-hoc");
            system("iwconfig spiwlan0 channel 9");
            system("iwconfig spiwlan0 key s:\"" TEST_ADHOC_KEY "\" key on essid \"" TEST_ADHOC_NAME "\"");
            system("ifconfig spiwlan0 192.168.8.123");
            system("/opt/QtPalmtop/bin/throughput_test/iperf -s &");
            m_browser->setText(tr("本机已被设置成AD-HOC测试参考机 \n "));
            m_isReference = true;
        } else {
            m_browser->setText(tr("AD-HOC测试参考机模式正在解除... \n "));
            qApp->processEvents();
            system("iwconfig spiwlan0 mode managed");
            system("ifconfig spiwlan0 192.168.8.124");
            system("killall iperf");
            m_powerOn->setEnabled(TRUE);
            m_load->setEnabled(TRUE);
            m_scan->setEnabled(TRUE);
            m_sleep->setEnabled(TRUE);
            m_powerSave->setEnabled(TRUE);
            m_throughput1->setEnabled(TRUE);
            m_throughput2->setEnabled(TRUE);
            m_throughput3->setEnabled(TRUE);
            m_throughput4->setEnabled(TRUE);
            m_adhoc->setEnabled(TRUE);
            m_powerOff->setEnabled(TRUE);
            m_scan1->setEnabled(TRUE);
            m_scan2->setEnabled(TRUE);
            m_browser->setText(tr("AD-HOC测试参考机模式已解除\n "));
            m_isReference = false;
        }
        break;
    default:
        printf("No id %d \n", id);
#line 675 "wifidlg.cpp"
        onp1000debug << "the noah mobile debug string" << oendl;
        break;
    }
}

// The output of "iwlist scan": the known networks (mode 0: the four access points, 1 and 2: two sets of the
// production line) and their levels.
int WiFiDlg::readInfo(int *found, int mode)
{
    char names[30][48];                 // vendor: no check, the 31st network is written behind it
    char line[128];
    char text[32];
    int levels[4] = { 0, 0, 0, 0 };
    char level[16];

    FILE *fp = fopen("/tmp/tmp_info", "r");
    if (!fp) {
        printf("Cannot open tmp_info \n");
        return 1;
    }
    int i = 0;
    int number = 0;
#ifdef __mips__
    while (!feof(fp)) {
#else
    while (i < 30 && !feof(fp)) {
#endif
        fgets(line, 127, fp);
        if (strstr(line, "ESSID:\"")) {
            char *start = strchr(line, '"') + 1;
            char *end = strchr(start, '"');
            *end = 0;
            sprintf(names[i], "%-16s", start);
            while (!feof(fp)) {
                fgets(line, 127, fp);
                if (strstr(line, "Signal level=")) {
                    start = strchr(line, '=') + 1;
                    end = strchr(start, 'm');
                    *(end + 1) = 0;
                    if (mode == 1) {
                        if (!strncmp(names[i], TEST_WIFI_SET1_1, 12) || !strncmp(names[i], TEST_WIFI_SET1_2, 12) ||
                                !strncmp(names[i], TEST_WIFI_SET1_3, 12) || !strncmp(names[i], TEST_WIFI_SET1_4, 12)) {
                            strcpy(level, start + 1);
                            for (int j = 0; j < 16; j++)
                                if (level[j] == ' ')
                                    level[j] = 0;
                            if (number < 4)
                                levels[number++] = atoi(level);
                        }
                        if (i % 2)
                            sprintf(text, "%-10s\n", start);
                        else
                            sprintf(text, "%-16s", start);
                        strcat(names[i], text);
                    } else if (mode == 2) {
                        if (!strncmp(names[i], TEST_WIFI_SET2_1, 12) || !strncmp(names[i], TEST_WIFI_SET2_2, 12) ||
                                !strncmp(names[i], TEST_WIFI_SET2_3, 12) || !strncmp(names[i], TEST_WIFI_SET2_4, 12)) {
                            strcpy(level, start + 1);
                            for (int j = 0; j < 16; j++)
                                if (level[j] == ' ')
                                    level[j] = 0;
                            if (number < 4)
                                levels[number++] = atoi(level);
                        }
                        if (i % 2)
                            sprintf(text, "%-10s\n", start);
                        else
                            sprintf(text, "%-16s", start);
                        strcat(names[i], text);
                    } else {
                        if (!strncmp(names[i], TEST_WIFI_AP1, 5) || !strncmp(names[i], TEST_WIFI_AP2, 5) ||
                                !strncmp(names[i], TEST_WIFI_AP3, 5) || !strncmp(names[i], TEST_WIFI_AP4, 5)) {
                            strcpy(level, start + 1);
                            for (int j = 0; j < 16; j++)
                                if (level[j] == ' ')
                                    level[j] = 0;
                            if (number < 4)
                                levels[number++] = atoi(level);
                        }
                        if (i % 2)
                            sprintf(text, "%-10s\n", start);
                        else
                            sprintf(text, "%-16s", start);
                        strcat(names[i], text);
                    }
                    break;
                }
            }
            i++;
        }
    }
    if (number >= 4) {
        if (levels[0] < 75 && levels[1] < 75 && levels[2] < 75 && levels[3] < 75 &&
                levels[0] > 0 && levels[1] > 0 && levels[2] > 0 && levels[3] > 0)
            *found = 1;
    }
    printf("NUM:%d A:-%d B:-%d C:-%d D:-%d \n", number, levels[0], levels[1], levels[2], levels[3]);

    sprintf(line, "%d", i);
    sprintf(text, "%ld", m_scans);
    m_text = tr("搜索无线AP个数:") + line + tr("               搜索次数: ") + text + tr("\n");
    for (int j = 0; j < i; j++)
        m_text = m_text + names[j];
    fclose(fp);
    return 0;
}

// 0: there is an ad-hoc network
int WiFiDlg::read_Adhoc_Info()
{
    char line[128];

    FILE *fp = fopen("/tmp/tmp_info", "r");
    if (!fp) {
        printf("Cannot open tmp_info \n");
        return 1;
    }
    while (!feof(fp)) {
        fgets(line, 127, fp);
        if (strstr(line, "Adhoc")) {
            m_text = m_text + line;
            m_browser->setText(m_text);
            fclose(fp);
            return 0;
        }
    }
    fclose(fp);
    return 2;
}

#endif

WiFiDlg::WiFiDlg(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    setCaption(tr("WIFI模块检测"));
    setBackgroundMode(PaletteBase);
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);

    m_hasPower = false;
    m_isSleeping = false;
    m_isPowerSave = false;
    m_isReference = false;
    m_endpoint = 0;
    m_scans = 0;

    m_browser = new QTextBrowser(this);
    m_browser->setFont(QFont("HF_Song", 11));

    m_group = new QButtonGroup(tr(""), this);
    m_group->setBackgroundMode(PaletteBase);
    m_powerOn = new QPushButton(tr("1.WIFI电源开启"), m_group);
    m_load = new QPushButton(tr("2.WIFI模块加载"), m_group);
    m_scan = new QPushButton(tr("3.搜索无线网络"), m_group);
    m_sleep = new QPushButton(tr("4.Sleep测试"), m_group);
    m_throughput1 = new QPushButton(tr("吞吐1"), m_group);
    m_throughput2 = new QPushButton(tr("吞吐2"), m_group);
    m_throughput3 = new QPushButton(tr("吞吐3"), m_group);
    m_throughput4 = new QPushButton(tr("吞吐4"), m_group);
    m_powerSave = new QPushButton(tr("6.Power Save"), m_group);
    m_adhoc = new QPushButton(tr("7.Ad-Hoc测试"), m_group);
    m_powerOff = new QPushButton(tr("8.WIFI电源关闭"), m_group);
    m_scan1 = new QPushButton(tr("成品搜索网络1"), m_group);
    m_scan2 = new QPushButton(tr("成品搜索网络2"), m_group);
    m_reference = new QPushButton(tr("Ad-Hoc参考机"), m_group);

    m_powerOn->setFont(QFont("noah", 12));
    m_load->setFont(QFont("noah", 12));
    m_scan->setFont(QFont("noah", 12));
    m_sleep->setFont(QFont("noah", 12));
    m_powerSave->setFont(QFont("noah", 12));
    m_throughput1->setFont(QFont("noah", 12));
    m_throughput2->setFont(QFont("noah", 12));
    m_throughput3->setFont(QFont("noah", 12));
    m_throughput4->setFont(QFont("noah", 12));
    m_adhoc->setFont(QFont("noah", 12));
    m_powerOff->setFont(QFont("noah", 12));
    m_scan1->setFont(QFont("noah", 12));
    m_scan2->setFont(QFont("noah", 12));
    m_reference->setFont(QFont("noah", 12));

    m_powerOn->setMinimumWidth(40);
    m_load->setMinimumWidth(40);
    m_scan->setMinimumWidth(40);
    m_sleep->setMinimumWidth(40);
    m_powerSave->setMinimumWidth(40);
    m_throughput1->setMinimumWidth(40);
    m_throughput2->setMinimumWidth(40);
    m_throughput3->setMinimumWidth(40);
    m_throughput4->setMinimumWidth(40);
    m_adhoc->setMinimumWidth(40);
    m_powerOff->setMinimumWidth(40);
    m_scan1->setMinimumWidth(40);
    m_scan2->setMinimumWidth(40);
    m_reference->setMinimumWidth(40);

    m_row1 = new QHBoxLayout(5);
    m_row1->addWidget(m_throughput1);
    m_row1->addWidget(m_throughput2);
    m_row2 = new QHBoxLayout(5);
    m_row2->addWidget(m_throughput3);
    m_row2->addWidget(m_throughput4);

    m_grid = new QGridLayout(m_group, 4, 3, 1, 1);
    m_grid->addWidget(m_powerOn, 0, 0);
    m_grid->addWidget(m_load, 1, 0);
    m_grid->addWidget(m_scan, 2, 0);
    m_grid->addWidget(m_sleep, 3, 0);
    m_grid->addLayout(m_row1, 0, 1);
    m_grid->addLayout(m_row2, 1, 1);
    m_grid->addWidget(m_powerSave, 2, 1);
    m_grid->addWidget(m_adhoc, 3, 1);
    m_grid->addWidget(m_powerOff, 0, 2);
    m_grid->addWidget(m_scan1, 1, 2);
    m_grid->addWidget(m_scan2, 2, 2);
    m_grid->addWidget(m_reference, 3, 2);
    m_grid->setAlignment(AlignLeft);

    m_layout = new QVBoxLayout(this, 1, 1);
    m_layout->addWidget(m_group);
    m_layout->addWidget(m_browser);

    showMaximized();
    connect(m_group, SIGNAL(clicked(int)), this, SLOT(respondButton(int)));
}

WiFiDlg::~WiFiDlg()
{
    DELETE(m_row1);
    DELETE(m_row2);
    DELETE(m_grid);
    DELETE(m_powerOn);
    DELETE(m_load);
    DELETE(m_scan);
    DELETE(m_sleep);
    DELETE(m_powerSave);
    DELETE(m_throughput1);
    DELETE(m_throughput2);
    DELETE(m_throughput3);
    DELETE(m_throughput4);
    DELETE(m_adhoc);
    DELETE(m_powerOff);
    DELETE(m_scan1);
    DELETE(m_scan2);
    DELETE(m_reference);
    DELETE(m_group);
    DELETE(m_browser);
    DELETE(m_layout);
}

#ifndef NOAH_HOST_PORT
// The result of iperf: 3 Mbits/sec and more is good. vendor: looks at the digit before the point only.
int WiFiDlg::read_Adhoc_throughput(int *found)
{
    char line[128];

    FILE *fp = fopen("/tmp/tmp_info", "r");
    if (!fp) {
        printf("Cannot open tmp_info \n");
        return 1;
    }
    while (!feof(fp)) {
        fgets(line, 127, fp);
        char *p = strstr(line, "bits/sec");
        if (p) {
            m_text = m_text + line;
            m_browser->setText(m_text);
            p--;
            if (*p == 'M') {
                for (int i = 0; i < 5; i++) {
                    p--;
                    if (*p == '.') {
                        p--;
                        if (*p >= '3')
                            *found = 1;
                    }
                    if (*found == 1)
                        break;
                }
            } else
                *found = 0;
            fclose(fp);
            return 0;
        }
    }
    fclose(fp);
    return 2;
}

// 0: no answer
int WiFiDlg::read_ping_Info()
{
    char line[128];

    FILE *fp = fopen("/tmp/tmp_info", "r");
    if (!fp) {
        printf("Cannot open tmp_info \n");
        return 1;
    }
    while (!feof(fp)) {
        fgets(line, 127, fp);
        if (strstr(line, "100% packet loss")) {
            fclose(fp);
            return 0;
        }
    }
    fclose(fp);
    return 2;
}

// The address from the output of udhcpc. 0: found
int WiFiDlg::read_Ip_Info()
{
    char line[128];
    char text[32];

    FILE *fp = fopen("/tmp/tmp_info", "r");
    if (!fp) {
        printf("Cannot open tmp_info \n");
        return 1;
    }
    while (!feof(fp)) {
        fgets(line, 127, fp);
        if (strstr(line, "Sending select for")) {
            char *start = strchr(line, 'r') + 2;
            char *end = strstr(start, "...");
            *end = 0;
            strcpy(m_ip, start);
            sprintf(text, "%-16s", start);
            m_text = text;
            fclose(fp);
            return 0;
        }
    }
    fclose(fp);
    return 2;
}

#endif

// RE: nothing calls it, the name is not known.
void WiFiDlg::unused()
{
}

void WiFiDlg::timerEvent(QTimerEvent *)
{
}
