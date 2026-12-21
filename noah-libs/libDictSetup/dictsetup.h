/*
 * dictsetup.h: libDictSetup, the shared dictionary settings
 * ($OPIEDIR/Settings/dictSetup.conf, group dictSetup) and their dialog. The
 * library ships without a header: the classes follow the library's own
 * symbols, code and metaobject (sizes from its stack frames and operator new
 * calls); the names of members, parameters and enumerators are ours.
 */
#ifndef DICTSETUP_H
#define DICTSETUP_H

#include <nmqdialog.h>

class QLabel;
class QComboBox;
class QGroupBox;
class QPushButton;
class Config;

enum E_DICTSETUP_FONTSIZE { FONTSIZE_SMALL, FONTSIZE_MEDIUM, FONTSIZE_LARGE };  /* names ours */

/* The settings file (4 bytes). */
class CDictSetup
{
public:
    CDictSetup();
    ~CDictSetup();
    /* The settings, read by GetOptions into a malloc'ed block (20 bytes) the
       caller owns. The field names are the apps' (newecdic, gradedic, newtech);
       the comments give the keys and defaults. */
    struct Options {
        int i0;                     /* +0  SoundModel (0): 0 自动朗读, 1 手动朗读 */
        unsigned int soundMode;     /* +4  RereadNum (5): 0 无限, 1..5 repeats */
        int repeat;                 /* +8  RereadModel (0): 0 直接复读, 1 间隔复读 */
        int fontSize;               /* +12 FontSize (1) */
        int flashSound;             /* +16 FlashSound (0): 0 开启, 1 关闭 */
    };
    E_DICTSETUP_FONTSIZE GetFontSize();
    void SetFontSize(E_DICTSETUP_FONTSIZE size);
    void DefaultConfig();
    Options *GetOptions();
private:
    Config *m_config;
};

/* The settings dialog (288 bytes). */
class SetupDialog : public NMQDialog
{
    Q_OBJECT
public:
    SetupDialog(QWidget *parent, char *name, bool modal);
    ~SetupDialog();
    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
public slots:
    void WriteInConfig();
    void ReadOutConfig();
    void DefaultConfig();
protected:
    virtual bool event(QEvent *e);
private:
    QLabel *m_soundIcon;            /* +0xd4 发音模式 (SoundModel) */
    QLabel *m_soundLabel;           /* +0xd8 */
    QComboBox *m_soundCombo;        /* +0xdc */
    QLabel *m_repeatIcon;           /* +0xe0 复读次数 (RereadNum) */
    QLabel *m_repeatLabel;          /* +0xe4 */
    QComboBox *m_repeatCombo;       /* +0xe8 */
    QLabel *m_modeIcon;             /* +0xec 复读方式 (RereadModel) */
    QLabel *m_modeLabel;            /* +0xf0 */
    QComboBox *m_modeCombo;         /* +0xf4 */
    QLabel *m_cartoonIcon;          /* +0xf8 动漫词典声音 (FlashSound) */
    QLabel *m_cartoonLabel;         /* +0xfc */
    QComboBox *m_cartoonCombo;      /* +0x100 */
    QGroupBox *m_group;             /* +0x104 */
    QPushButton *m_defaultButton;   /* +0x108 */
    QPushButton *m_okButton;        /* +0x10c */
    QPushButton *m_cancelButton;    /* +0x110 */
    QGroupBox *m_buttonGroup;       /* +0x114 */
    Config *m_config;               /* +0x118 */
    void *m_unused;                 /* +0x11c zeroed, never used */
};

#endif
