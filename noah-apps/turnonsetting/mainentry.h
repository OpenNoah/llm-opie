// The page of the settings: music, picture, greeting, demo or nothing.
#ifndef MAINENTRY_H
#define MAINENTRY_H

#include <nmqwidget.h>
#include "settingtype.h"

class NMCheckBox;
class NMPushButton;
class NMRadioButton;
class QButtonGroup;

class MainEntry : public NMQWidget
{
    Q_OBJECT
public:
    MainEntry( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~MainEntry();

protected:
    bool eventFilter( QObject *o, QEvent *e );

public slots:
    void SlotProcButtonGroup( int id );
    void slotProcMusicClicked();
    void slotProcPictureClicked();
    void slotProcGreetingClicked();
    void slotProcConfirmClicked();
    void slotProcCancelClicked();

private:
    SettingType getCurrentSetting();
    void setCurrentSetting( SettingType type );
    void setButtonGroup( SettingType type );

    NMRadioButton *m_music;
    NMRadioButton *m_picture;
    NMRadioButton *m_greeting;
    NMRadioButton *m_demo;
    QButtonGroup *m_group;
    NMCheckBox *m_none;
    NMPushButton *m_setMusic;
    NMPushButton *m_setPicture;
    NMPushButton *m_setGreeting;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
};

#endif
