/*
 * setupdialog.cpp: libDictSetup, the settings dialog (see dictsetup.h).
 * Reconstructed from the vendor library (NP1501); behaviour and layout follow
 * its code.
 */
#include <stdlib.h>
#include <string.h>
#include <qlabel.h>
#include <qcombobox.h>
#include <qgroupbox.h>
#include <qpushbutton.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qpe/config.h>
#include "dictsetup.h"
#include "nmcommonwidget.h"

#define PICS_DIR "/pics/np1000/dict/"

SetupDialog::SetupDialog(QWidget *parent, char *name, bool modal)
    : NMQDialog(parent, name, modal),
      m_soundIcon(0), m_soundLabel(0), m_soundCombo(0),
      m_repeatIcon(0), m_repeatLabel(0), m_repeatCombo(0),
      m_modeIcon(0), m_modeLabel(0), m_modeCombo(0),
      m_cartoonIcon(0), m_cartoonLabel(0), m_cartoonCombo(0),
      m_group(0), m_defaultButton(0), m_okButton(0), m_cancelButton(0),
      m_buttonGroup(0), m_config(0), m_unused(0)
{
    m_group = new QGroupBox(this, 0);
    m_group->setGeometry(5, 5, 310, 190);

    m_soundIcon = new QLabel(m_group, 0);
    m_soundIcon->setPixmap(QPixmap(Dict_qembed_findData(
        (QString(PICS_DIR) + "deco_set_soundmode.png").ascii())));
    m_soundIcon->setGeometry(5, 15, 30, 25);
    m_soundLabel = new QLabel(tr("\xb7\xa2\xd2\xf4\xc4\xa3\xca\xbd\x3a"), m_group);    /* 发音模式: */
    m_soundLabel->setGeometry(30, 15, 100, 25);
    m_soundCombo = new QComboBox(FALSE, m_group, 0);
    m_soundCombo->setGeometry(130, 15, 100, 25);
    m_soundCombo->insertItem(tr("\xd7\xd4\xb6\xaf\xc0\xca\xb6\xc1"));    /* 自动朗读 */
    m_soundCombo->insertItem(tr("\xca\xd6\xb6\xaf\xc0\xca\xb6\xc1"));    /* 手动朗读 */

    m_repeatIcon = new QLabel(m_group, 0);
    m_repeatIcon->setPixmap(QPixmap(Dict_qembed_findData(
        (QString(PICS_DIR) + "deco_set_repeattimes.png").ascii())));
    m_repeatIcon->setGeometry(5, 55, 30, 25);
    m_repeatLabel = new QLabel(tr("\xb8\xb4\xb6\xc1\xb4\xce\xca\xfd\x3a"), m_group);    /* 复读次数: */
    m_repeatLabel->setGeometry(30, 55, 100, 25);
    m_repeatCombo = new QComboBox(FALSE, m_group, 0);
    m_repeatCombo->setGeometry(130, 55, 100, 25);
    m_repeatCombo->insertItem(tr("\xce\xde\xcf\xde"));    /* 无限 */
    m_repeatCombo->insertItem(tr("1"));
    m_repeatCombo->insertItem(tr("2"));
    m_repeatCombo->insertItem(tr("3"));
    m_repeatCombo->insertItem(tr("4"));
    m_repeatCombo->insertItem(tr("5"));

    m_modeIcon = new QLabel(m_group, 0);
    /* Vendor quirk: the file name has a space before ".png". */
    m_modeIcon->setPixmap(QPixmap(Dict_qembed_findData(
        (QString(PICS_DIR) + "deco_set_repeatmode .png").ascii())));
    m_modeIcon->setGeometry(5, 95, 30, 25);
    m_modeLabel = new QLabel(tr("\xb8\xb4\xb6\xc1\xb7\xbd\xca\xbd\x3a"), m_group);    /* 复读方式: */
    m_modeLabel->setGeometry(30, 95, 100, 25);
    m_modeCombo = new QComboBox(FALSE, m_group, 0);
    m_modeCombo->setGeometry(130, 95, 100, 25);
    m_modeCombo->insertItem(tr("\xd6\xb1\xbd\xd3\xb8\xb4\xb6\xc1"));    /* 直接复读 */
    m_modeCombo->insertItem(tr("\xbc\xe4\xb8\xf4\xb8\xb4\xb6\xc1"));    /* 间隔复读 */

    m_cartoonIcon = new QLabel(m_group, 0);
    m_cartoonIcon->setPixmap(QPixmap(Dict_qembed_findData(
        (QString(PICS_DIR) + "deco_set_cartoon.png").ascii())));
    m_cartoonIcon->setGeometry(5, 135, 30, 25);
    m_cartoonLabel = new QLabel(tr("\xb6\xaf\xc2\xfe\xb4\xca\xb5\xe4\xc9\xf9\xd2\xf4\x3a"), m_group);    /* 动漫词典声音: */
    m_cartoonLabel->setGeometry(30, 135, 100, 25);
    m_cartoonCombo = new QComboBox(FALSE, m_group, 0);
    m_cartoonCombo->setGeometry(130, 135, 100, 25);
    m_cartoonCombo->insertItem(tr("\xbf\xaa\xc6\xf4"));    /* 开启 */
    m_cartoonCombo->insertItem(tr("\xb9\xd8\xb1\xd5"));    /* 关闭 */

    m_buttonGroup = new QGroupBox(m_group, 0);
    m_buttonGroup->setGeometry(230, 0, 80, 190);
    QFont font("Helvetica", 12, QFont::Normal);
    m_defaultButton = new QPushButton(tr("\xbb\xd6\xb8\xb4\xc4\xac\xc8\xcf\xd6\xb5"), m_buttonGroup);    /* 恢复默认值 */
    m_defaultButton->setFont(font);
    m_defaultButton->setGeometry(5, 50, 70, 20);
    connect(m_defaultButton, SIGNAL(released()), this, SLOT(DefaultConfig()));
    m_okButton = new QPushButton(tr("\xc8\xb7\xb6\xa8"), m_buttonGroup);    /* 确定 */
    m_okButton->setGeometry(5, 75, 70, 20);
    m_okButton->setFont(font);
    connect(m_okButton, SIGNAL(released()), this, SLOT(WriteInConfig()));
    m_cancelButton = new QPushButton(tr("\xc8\xa1\xcf\xfb"), m_buttonGroup);    /* 取消 */
    m_cancelButton->setGeometry(5, 100, 70, 20);
    m_cancelButton->setFont(font);
    connect(m_cancelButton, SIGNAL(released()), this, SLOT(close()));

    clearWFlags(WStyle_Minimize);
    setCaption(tr("\xb4\xca\xb5\xe4\xc9\xe8\xd6\xc3"));    /* 词典设置 */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 240);
    showMaximized();
    setFocusProxy(m_soundCombo);
    m_config = new Config(QString((QString(getenv("OPIEDIR")) + "/Settings/" + "dictSetup.conf").ascii()),
                          Config::File);
    m_config->setGroup("dictSetup");
    ReadOutConfig();
}

QString SetupDialog::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    return QString();
}

SetupDialog::~SetupDialog()
{
    if (m_soundIcon) {
        delete m_soundIcon;
        m_soundIcon = 0;
    }
    if (m_soundLabel) {
        delete m_soundLabel;
        m_soundLabel = 0;
    }
    if (m_soundCombo) {
        delete m_soundCombo;
        m_soundCombo = 0;
    }
    if (m_repeatIcon) {
        delete m_repeatIcon;
        m_repeatIcon = 0;
    }
    if (m_repeatLabel) {
        delete m_repeatLabel;
        m_repeatLabel = 0;
    }
    if (m_repeatCombo) {
        delete m_repeatCombo;
        m_repeatCombo = 0;
    }
    if (m_modeIcon) {
        delete m_modeIcon;
        m_modeIcon = 0;
    }
    if (m_modeLabel) {
        delete m_modeLabel;
        m_modeLabel = 0;
    }
    if (m_modeCombo) {
        delete m_modeCombo;
        m_modeCombo = 0;
    }
    if (m_cartoonIcon) {
        delete m_cartoonIcon;
        m_cartoonIcon = 0;
    }
    if (m_cartoonLabel) {
        delete m_cartoonLabel;
        m_cartoonLabel = 0;
    }
    if (m_cartoonCombo) {
        delete m_cartoonCombo;
        m_cartoonCombo = 0;
    }
    if (m_defaultButton) {
        delete m_defaultButton;
        m_defaultButton = 0;
    }
    if (m_okButton) {
        delete m_okButton;
        m_okButton = 0;
    }
    if (m_cancelButton) {
        delete m_cancelButton;
        m_cancelButton = 0;
    }
    if (m_buttonGroup) {
        delete m_buttonGroup;
        m_buttonGroup = 0;
    }
    if (m_group) {
        delete m_group;
        m_group = 0;
    }
    if (m_config) {
        delete m_config;
        m_config = 0;
    }
}

void SetupDialog::ButtonClicked(WindowDecorationInterface::Button b)
{
    QString unused;                 /* Vendor quirk: an unused local, the only code */
}

bool SetupDialog::event(QEvent *e)
{
    if (e->type() == QEvent::Accel && ((QKeyEvent *)e)->key() == Key_Escape)
        close(FALSE);           /* close(), spelled out: the inline QWidget::close()
                                   call site changes gcc's function order */
    return NMQDialog::event(e);
}

void SetupDialog::WriteInConfig()
{
    m_config->writeEntry("SoundModel", m_soundCombo->currentItem());
    m_config->writeEntry("RereadNum", m_repeatCombo->currentItem());
    m_config->writeEntry("RereadModel", m_modeCombo->currentItem());
    m_config->writeEntry("FlashSound", m_cartoonCombo->currentItem());
    m_config->writeEntry("FontSize", 1);
    m_config->write();
    close();
}

void SetupDialog::ReadOutConfig()
{
    m_soundCombo->setCurrentItem(m_config->readNumEntry("SoundModel", 0));
    m_repeatCombo->setCurrentItem(m_config->readNumEntry("RereadNum", 5));
    m_modeCombo->setCurrentItem(m_config->readNumEntry("RereadModel", 0));
    m_cartoonCombo->setCurrentItem(m_config->readNumEntry("FlashSound", 0));
}

void SetupDialog::DefaultConfig()
{
    m_soundCombo->setCurrentItem(0);
    m_repeatCombo->setCurrentItem(5);
    m_modeCombo->setCurrentItem(0);
    m_cartoonCombo->setCurrentItem(0);
    m_config->writeEntry("SoundModel", 0);
    m_config->writeEntry("RereadNum", 5);
    m_config->writeEntry("RereadModel", 0);
    m_config->writeEntry("FlashSound", 0);
    m_config->writeEntry("FontSize", 1);
}
