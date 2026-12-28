#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qapplication.h>
#include <qbuttongroup.h>
#include <qcombobox.h>
#include <qdatastream.h>
#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qlabel.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qpe/alarmserver.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <unistd.h>
#include "alarmsetting.h"
#include "nmcheckbox.h"
#include "nmfilebrowser.h"
#include "nmpushbutton.h"
#include "nmradiobutton.h"
#include "selectmusicdlg.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

static const QString alarmPath = "/Settings/alarm/";
static const QString alarmFile = "alarm.ini";
QString PICPATH = "/pics/np1000/alarmsetting/";
static const char alarmChannel[] = "QPE/Application/respondalarm";
static const char alarmMessage[] = "alarm(QDateTime,int)";
static const int weekday[] = { 1, 2, 4, 8, 16, 32, 64 };

static inline QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}
AlarmSetting::AlarmSetting( QWidget *parent, const char *name, WFlags f )
    : NMQWidget( parent, name, f ), m_index( 0 )
{
    setCaption( toUnicode( "闹铃设置" ) );
    setWFlags( WStyle_ContextHelp );
    QString path = QPEApplication::qpeDir() + QString( "pics/np1000/alarmsetting/" );
    QPixmap bg;
    bg.load( path + QString( "bg.png" ) );
    setBackgroundPixmap( bg );
    m_leftPressed = new QPixmap( path + QString( "leftarrow_p.png" ) );
    m_leftReleased = new QPixmap( path + QString( "leftarrow_r.png" ) );
    m_rightPressed = new QPixmap( path + QString( "rightarrow_p.png" ) );
    m_rightReleased = new QPixmap( path + QString( "rightarrow_r.png" ) );
    m_textBg = new QPixmap( path + QString( "text_bg.png" ) );
    QFont font;
    m_selectLabel = new QLabel( this );
    m_selectLabel->setGeometry( 18, 8, 70, 15 );
    m_selectLabel->setAlignment( AlignLeft | AlignTop );
    m_selectLabel->setText( toUnicode( "闹铃选择:" ) );
    m_selectLabel->setBackgroundPixmap( bg );
    m_selectLabel->setBackgroundOrigin( ParentOrigin );
    m_select = new QComboBox( this );
    m_select->setGeometry( 91, 8, 75, 21 );
    m_select->setBackgroundPixmap( bg );
    m_select->setBackgroundOrigin( ParentOrigin );
    m_select->insertItem( toUnicode( "闹铃一" ) );
    m_select->insertItem( toUnicode( "闹铃二" ) );
    m_select->insertItem( toUnicode( "闹铃三" ) );
    m_select->insertItem( toUnicode( "闹铃四" ) );
    m_select->insertItem( toUnicode( "闹铃五" ) );
    connect( m_select, SIGNAL(activated(int)), this, SLOT(slotProcSelectActivated(int)) );
    m_on = new NMCheckBox( toUnicode( "闹铃开启" ), this, 0 );
    m_on->setFocusPolicy( NoFocus );
    m_on->setGeometry( 211, 10, 88, 20 );
    m_on->setBackgroundPixmap( bg );
    m_on->setBackgroundOrigin( ParentOrigin );
    connect( m_on, SIGNAL(toggled(bool)), this, SLOT(slotProcOnOffToggled(bool)) );
    QPalette pal( m_on->palette() );
    pal.setColor( QColorGroup::Text, black );
    m_on->setPalette( pal );
    m_on->setAlignment( AlignLeft | AlignTop );
    m_timeLabel = new QLabel( this );
    m_timeLabel->setGeometry( 18, 38, 70, 15 );
    m_timeLabel->setAlignment( AlignLeft | AlignTop );
    m_timeLabel->setText( toUnicode( "闹铃时间:" ) );
    m_timeLabel->setBackgroundPixmap( bg );
    m_timeLabel->setBackgroundOrigin( ParentOrigin );
    m_hourLeft = new QPushButton( this );
    m_hourLeft->setFocusPolicy( ClickFocus );
    m_hourLeft->setGeometry( 89, 40, 25, 26 );
    m_hourLeft->setAutoDefault( FALSE );
    m_hourLeft->setPixmap( *m_leftReleased );
    connect( m_hourLeft, SIGNAL(pressed()), this, SLOT(slotProcHourLeftArrowPress()) );
    connect( m_hourLeft, SIGNAL(released()), this, SLOT(slotProcHourLeftArrowRelease()) );
    m_hour = new QLabel( this );
    m_hour->setGeometry( 116, 38, 28, 26 );
    m_hour->setBackgroundPixmap( *m_textBg );
    m_hour->setFont( QFont( font.family(), 16 ) );
    m_hour->setAlignment( AlignCenter );
    m_hourRight = new QPushButton( this );
    m_hourRight->setFocusPolicy( ClickFocus );
    m_hourRight->setGeometry( 147, 40, 25, 26 );
    m_hourRight->setAutoDefault( FALSE );
    m_hourRight->setPixmap( *m_rightReleased );
    connect( m_hourRight, SIGNAL(pressed()), this, SLOT(slotProcHourRightArrowPress()) );
    connect( m_hourRight, SIGNAL(released()), this, SLOT(slotProcHourRightArrowRelease()) );
    m_hourUnit = new QLabel( this );
    m_hourUnit->setGeometry( 176, 45, 16, 15 );
    m_hourUnit->setAlignment( AlignLeft | AlignTop );
    m_hourUnit->setText( toUnicode( "时" ) );
    m_hourUnit->setBackgroundPixmap( bg );
    m_hourUnit->setBackgroundOrigin( ParentOrigin );
    m_minLeft = new QPushButton( this );
    m_minLeft->setFocusPolicy( ClickFocus );
    m_minLeft->setGeometry( 198, 40, 25, 26 );
    m_minLeft->setAutoDefault( FALSE );
    m_minLeft->setPixmap( *m_leftReleased );
    connect( m_minLeft, SIGNAL(pressed()), this, SLOT(slotProcMinLeftArrowPress()) );
    connect( m_minLeft, SIGNAL(released()), this, SLOT(slotProcMinLeftArrowRelease()) );
    m_min = new QLabel( this );
    m_min->setGeometry( 225, 38, 28, 26 );
    m_min->setBackgroundPixmap( *m_textBg );
    m_min->setFont( QFont( font.family(), 16 ) );
    m_min->setAlignment( AlignCenter );
    m_minRight = new QPushButton( this );
    m_minRight->setFocusPolicy( ClickFocus );
    m_minRight->setGeometry( 256, 40, 25, 26 );
    m_minRight->setAutoDefault( FALSE );
    m_minRight->setPixmap( *m_rightReleased );
    connect( m_minRight, SIGNAL(pressed()), this, SLOT(slotProcMinRightArrowPress()) );
    connect( m_minRight, SIGNAL(released()), this, SLOT(slotProcMinRightArrowRelease()) );
    m_minUnit = new QLabel( this );
    m_minUnit->setGeometry( 285, 45, 16, 15 );
    m_minUnit->setAlignment( AlignLeft | AlignTop );
    m_minUnit->setText( toUnicode( "分" ) );
    m_minUnit->setBackgroundPixmap( bg );
    m_minUnit->setBackgroundOrigin( ParentOrigin );
    m_dateLabel = new QLabel( this );
    m_dateLabel->setGeometry( 18, 76, 70, 15 );
    m_dateLabel->setAlignment( AlignLeft | AlignTop );
    m_dateLabel->setText( toUnicode( "闹铃日期:" ) );
    m_dateLabel->setBackgroundPixmap( bg );
    m_dateLabel->setBackgroundOrigin( ParentOrigin );
    m_monday = new NMCheckBox( toUnicode( "周一" ), this, 0 );
    m_monday->setFocusPolicy( NoFocus );
    m_monday->setGeometry( 87, 76, 55, 20 );
    m_monday->setBackgroundPixmap( bg );
    m_monday->setBackgroundOrigin( ParentOrigin );
    m_monday->setPalette( pal );
    m_monday->setAlignment( AlignLeft | AlignTop );
    m_tuesday = new NMCheckBox( toUnicode( "周二" ), this, 0 );
    m_tuesday->setFocusPolicy( NoFocus );
    m_tuesday->setGeometry( 140, 76, 55, 20 );
    m_tuesday->setBackgroundPixmap( bg );
    m_tuesday->setBackgroundOrigin( ParentOrigin );
    m_tuesday->setPalette( pal );
    m_tuesday->setAlignment( AlignLeft | AlignTop );
    m_wednesday = new NMCheckBox( toUnicode( "周三" ), this, 0 );
    m_wednesday->setFocusPolicy( NoFocus );
    m_wednesday->setGeometry( 193, 76, 55, 20 );
    m_wednesday->setBackgroundPixmap( bg );
    m_wednesday->setBackgroundOrigin( ParentOrigin );
    m_wednesday->setPalette( pal );
    m_wednesday->setAlignment( AlignLeft | AlignTop );
    m_thursday = new NMCheckBox( toUnicode( "周四" ), this, 0 );
    m_thursday->setFocusPolicy( NoFocus );
    m_thursday->setGeometry( 250, 76, 55, 20 );
    m_thursday->setBackgroundPixmap( bg );
    m_thursday->setBackgroundOrigin( ParentOrigin );
    m_thursday->setPalette( pal );
    m_thursday->setAlignment( AlignLeft | AlignTop );
    m_friday = new NMCheckBox( toUnicode( "周五" ), this, 0 );
    m_friday->setFocusPolicy( NoFocus );
    m_friday->setGeometry( 87, 101, 55, 20 );
    m_friday->setBackgroundPixmap( bg );
    m_friday->setBackgroundOrigin( ParentOrigin );
    m_friday->setPalette( pal );
    m_friday->setAlignment( AlignLeft | AlignTop );
    m_saturday = new NMCheckBox( toUnicode( "周六" ), this, 0 );
    m_saturday->setFocusPolicy( NoFocus );
    m_saturday->setGeometry( 140, 101, 55, 20 );
    m_saturday->setBackgroundPixmap( bg );
    m_saturday->setBackgroundOrigin( ParentOrigin );
    m_saturday->setPalette( pal );
    m_saturday->setAlignment( AlignLeft | AlignTop );
    m_sunday = new NMCheckBox( toUnicode( "周日" ), this, 0 );
    m_sunday->setFocusPolicy( NoFocus );
    m_sunday->setGeometry( 193, 101, 55, 20 );
    m_sunday->setBackgroundPixmap( bg );
    m_sunday->setBackgroundOrigin( ParentOrigin );
    m_sunday->setPalette( pal );
    m_sunday->setAlignment( AlignLeft | AlignTop );
    m_dateGroup = new QButtonGroup( this );
    m_dateGroup->setFocusPolicy( NoFocus );
    m_dateGroup->hide();
    m_dateGroup->insert( m_monday, 0 );
    m_dateGroup->insert( m_tuesday, 1 );
    m_dateGroup->insert( m_wednesday, 2 );
    m_dateGroup->insert( m_thursday, 3 );
    m_dateGroup->insert( m_friday, 4 );
    m_dateGroup->insert( m_saturday, 5 );
    m_dateGroup->insert( m_sunday, 6 );
    connect( m_dateGroup, SIGNAL(clicked (int)), this, SLOT(slotProcDateButtonGroup(int)) );
    m_musicLabel = new QLabel( this );
    m_musicLabel->setGeometry( 18, 130, 70, 15 );
    m_musicLabel->setAlignment( AlignLeft | AlignTop );
    m_musicLabel->setText( toUnicode( "闹铃音乐:" ) );
    m_musicLabel->setBackgroundPixmap( bg );
    m_musicLabel->setBackgroundOrigin( ParentOrigin );
    m_music = new QLabel( this );
    m_music->setGeometry( 92, 130, 214, 15 );
    m_music->setAlignment( AlignLeft | AlignTop );
    m_music->setBackgroundPixmap( bg );
    m_music->setBackgroundOrigin( ParentOrigin );
    QPalette blue;
    blue = m_music->palette();
    QColor color( 0, 0, 255 );
    blue.setColor( QColorGroup::Foreground, color );
    m_music->setPalette( blue );
    m_default = new NMRadioButton( toUnicode( "内置音效" ), this, 0 );
    m_default->setFocusPolicy( NoFocus );
    m_default->setGeometry( 25, 155, 77, 20 );
    m_default->setBackgroundPixmap( bg );
    m_default->setBackgroundOrigin( ParentOrigin );
    QPalette musicPal( m_default->palette() );
    musicPal.setColor( QColorGroup::Foreground, black );
    m_default->setPalette( musicPal );
    m_default->setAlignment( AlignLeft | AlignTop );
    m_mp3 = new NMRadioButton( toUnicode( "MP3文件" ), this, 0 );
    m_mp3->setFocusPolicy( NoFocus );
    m_mp3->setGeometry( 99, 155, 79, 20 );
    m_mp3->setBackgroundPixmap( bg );
    m_mp3->setBackgroundOrigin( ParentOrigin );
    m_mp3->setPalette( musicPal );
    m_mp3->setAlignment( AlignLeft | AlignTop );
    m_record = new NMRadioButton( toUnicode( "内置文件" ), this, 0 );
    m_record->setFocusPolicy( NoFocus );
    m_record->setGeometry( 173, 155, 77, 20 );
    m_record->setBackgroundPixmap( bg );
    m_record->setBackgroundOrigin( ParentOrigin );
    m_record->setPalette( musicPal );
    m_record->setAlignment( AlignLeft | AlignTop );
    m_musicGroup = new QButtonGroup( this );
    m_musicGroup->setFocusPolicy( NoFocus );
    m_musicGroup->hide();
    m_musicGroup->insert( m_default, 0 );
    m_musicGroup->insert( m_mp3, 1 );
    m_musicGroup->insert( m_record, 2 );
    connect( m_musicGroup, SIGNAL(clicked (int)), this, SLOT(SlotProcMusicButtonGroup(int)) );
    m_setting = new NMPushButton( toUnicode( "设置" ), this, 0, 1 );
    m_setting->setFocusPolicy( NoFocus );
    m_setting->setGeometry( 251, 146, 51, 28 );
    connect( m_setting, SIGNAL(clicked()), this, SLOT(SlotProcSettingClicked()) );
    m_ok = new NMPushButton( toUnicode( "确定" ), this, 0, 0 );
    m_ok->setFocusPolicy( NoFocus );
    m_ok->setGeometry( 202, 189, 53, 22 );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(SlotProcConfirmClicked()) );
    m_cancel = new NMPushButton( toUnicode( "取消" ), this, 0, 0 );
    m_cancel->setFocusPolicy( NoFocus );
    m_cancel->setGeometry( 262, 189, 53, 22 );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(SlotProcCancelClicked()) );
    initAlarmRecord();
    SettingAllControl();
    qApp->installEventFilter( this );
    showMaximized();
}

void AlarmSetting::slotProcSelectActivated( int index )
{
    if ( index < AlarmCount ) {
        m_index = index;
        SettingAllControl();
    }
}

void AlarmSetting::SettingAllControl()
{
    m_select->setCurrentItem( m_index );
    m_on->setChecked( m_alarms[m_index].days >> 7 );
    char text[10] = { 0 };
    sprintf( text, "%02d", m_alarms[m_index].time.hour() );
    m_hour->setText( QString( text ).ascii() );
    sprintf( text, "%02d", m_alarms[m_index].time.minute() );
    m_min->setText( QString( text ).ascii() );
    m_monday->setChecked( m_alarms[m_index].days & 1 );
    m_tuesday->setChecked( m_alarms[m_index].days & 2 );
    m_wednesday->setChecked( m_alarms[m_index].days & 4 );
    m_thursday->setChecked( m_alarms[m_index].days & 8 );
    m_friday->setChecked( m_alarms[m_index].days & 0x10 );
    m_saturday->setChecked( m_alarms[m_index].days & 0x20 );
    m_sunday->setChecked( m_alarms[m_index].days & 0x40 );
    QFileInfo info( m_alarms[m_index].path );
    QString name = info.fileName();
    m_music->setText( name );
    if ( m_alarms[m_index].type == MusicDefault ) {
        if ( SelectMusicDlg::getDefMusicPath() == QString::null )
            m_music->setText( toUnicode( "无音乐" ) );
        else
            // RE: past the end of the names if the file is missing
#ifdef NOAH_HOST_PORT
        {
            int num = SelectMusicDlg::getMusicNum( m_alarms[m_index].path );
            m_music->setText( toUnicode( num < MusicCount ? musicName[num] : "无音乐" ) );
        }
#else
            m_music->setText( toUnicode( musicName[SelectMusicDlg::getMusicNum( m_alarms[m_index].path )] ) );
#endif
    }
    m_musicGroup->setButton( m_alarms[m_index].type );
}

void AlarmSetting::slotProcHourLeftArrowRelease()
{
    m_hourLeft->setPixmap( *m_leftReleased );
    m_alarms[m_index].time = m_alarms[m_index].time.addSecs( -3600 );
    char text[10] = { 0 };
    sprintf( text, "%02d", m_alarms[m_index].time.hour() );
    m_hour->setText( QString( text ).ascii() );
}

void AlarmSetting::slotProcHourRightArrowRelease()
{
    m_hourRight->setPixmap( *m_rightReleased );
    m_alarms[m_index].time = m_alarms[m_index].time.addSecs( 3600 );
    char text[10] = { 0 };
    sprintf( text, "%02d", m_alarms[m_index].time.hour() );
    m_hour->setText( QString( text ).ascii() );
}

void AlarmSetting::slotProcMinLeftArrowRelease()
{
    m_minLeft->setPixmap( *m_leftReleased );
    // The hour stays
    int hour = m_alarms[m_index].time.hour();
    m_alarms[m_index].time = m_alarms[m_index].time.addSecs( -60 );
    if ( m_alarms[m_index].time.hour() != hour )
        m_alarms[m_index].time = m_alarms[m_index].time.addSecs( 3600 );
    char text[10] = { 0 };
    sprintf( text, "%02d", m_alarms[m_index].time.minute() );
    m_min->setText( QString( text ).ascii() );
}

void AlarmSetting::slotProcMinRightArrowRelease()
{
    m_minRight->setPixmap( *m_rightReleased );
    // The hour stays
    int hour = m_alarms[m_index].time.hour();
    m_alarms[m_index].time = m_alarms[m_index].time.addSecs( 60 );
    if ( m_alarms[m_index].time.hour() != hour )
        m_alarms[m_index].time = m_alarms[m_index].time.addSecs( -3600 );
    char text[10] = { 0 };
    sprintf( text, "%02d", m_alarms[m_index].time.minute() );
    m_min->setText( QString( text ).ascii() );
}

void AlarmSetting::SlotProcSettingClicked()
{
    switch ( m_musicGroup->id( m_musicGroup->selected() ) ) {
    case MusicDefault: {
        qApp->removeEventFilter( this );
        SelectMusicDlg *dlg = new SelectMusicDlg( this, 0, TRUE );
        if ( m_alarms[m_index].type == MusicDefault ) {
            int num = SelectMusicDlg::getMusicNum( m_alarms[m_index].path );
            printf( "num is %d, %s\n", num, (const char *)QTextCodec::codecForName( "gb2312" )->fromUnicode( m_alarms[m_index].path ) );
            dlg->setSelect( num );
        }
        if ( dlg->exec( FALSE ) == QDialog::Accepted ) {
            m_music->setText( dlg->getMusicName() );
            m_alarms[m_index].type = MusicDefault;
            m_alarms[m_index].path = dlg->getMusicPath();
            printf( "path is %s\n", (const char *)QTextCodec::codecForName( "gb2312" )->fromUnicode( m_alarms[m_index].path ) );
            qDebug( "select file complete" );
        }
        delete dlg;
        qApp->installEventFilter( this );
        break;
    }
    case MusicMp3: {
        QApplication::setFont( QFont( QApplication::font().family(), 16 ) );
        qApp->removeEventFilter( this );
        NMFileBrowser browser( this, "", TRUE );
        browser.changeCaption( tr( "选择mp3" ) );
#ifdef NOAH_HOST_PORT           // Vendor bug: the name of another model's folder
        browser.setDir( tr( "/mnt/UsrDisk/娱乐/诺亚音乐/" ) );
#else
        browser.setDir( tr( "/mnt/UsrDisk/娱乐/我的音乐/" ) );
#endif
        browser.setMultiSelection( FALSE );
        browser.setNameFilter( "*.mp3" );
        browser.showMaximized();
        if ( browser.exec( FALSE ) == QDialog::Accepted ) {
            if ( browser.selectedItem() ) {
                m_alarms[m_index].type = MusicMp3;
                m_alarms[m_index].path = browser.selectedItem()->getFilePath();
                m_music->setText( browser.selectedItem()->getFileName() );
                printf( "path is %s\n", (const char *)QTextCodec::codecForName( "gb2312" )->fromUnicode( m_alarms[m_index].path ) );
            } else {
                qDebug( "click ok" );
            }
        }
        QApplication::setFont( QFont( QApplication::font().family(), 12 ) );
        qApp->installEventFilter( this );
        break;
    }
    case MusicWav: {
        QApplication::setFont( QFont( QApplication::font().family(), 16 ) );
        qApp->removeEventFilter( this );
        NMFileBrowser browser( this, "", TRUE );
        browser.changeCaption( tr( "选择录音文件" ) );
        browser.setDir( tr( "/mnt/UsrDisk/娱乐/数码录音/" ) );
        browser.setMultiSelection( FALSE );
        browser.setNameFilter( "*.wav" );
        browser.showMaximized();
        if ( browser.exec( FALSE ) == QDialog::Accepted ) {
            if ( browser.selectedItem() ) {
                m_alarms[m_index].type = MusicWav;
                m_alarms[m_index].path = browser.selectedItem()->getFilePath();
                m_music->setText( browser.selectedItem()->getFileName() );
                qDebug( "path is %s", m_alarms[m_index].path.latin1() );
            } else {
                qDebug( "click ok" );
            }
        }
        QApplication::setFont( QFont( QApplication::font().family(), 12 ) );
        qApp->installEventFilter( this );
        break;
    }
    default:
        qDebug( "have no relative music type" );
    }
}

bool AlarmSetting::eventFilter( QObject *, QEvent *e )
{
#ifdef NOAH_HOST_PORT           // the keys are the list's while it is open
    if ( QApplication::activePopupWidget() )
        return FALSE;
#endif
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            SlotProcConfirmClicked();
            return TRUE;
        }
    }
    return FALSE;
}

void AlarmSetting::SlotProcConfirmClicked()
{
    saveAlarmRecord();
    loadNewAlarm();
    close();
}

void AlarmSetting::loadNewAlarm()
{
#ifdef NOAH_HOST_PORT           // kept, but nothing rings: respondalarm is not here
    readNextAlarm();
    if ( m_nextId < AlarmCount ) {
        qApp->removeEventFilter( this );
        noahLeftOut( this, toUnicode( "到了设定的时间，原机会响铃，关机时也会自动开机。" ),
                     toUnicode( "电脑上不会响铃，这里只保存设置。请使用电脑或手机的闹钟。" ) );
    }
#else
    for ( int i = 0; i < AlarmCount; i++ )
        AlarmServer::deleteAlarm( QDateTime(), alarmChannel, alarmMessage, i );
    readNextAlarm();
    bool visible = FALSE;
    if ( m_nextId >= 0 && m_nextId < AlarmCount ) {
        printf( "loadNewAlarm id, time is %d, %s\n", m_nextId, m_next.toString().latin1() );
        AlarmServer::addAlarm( m_next, alarmChannel, alarmMessage, m_nextId );
        visible = TRUE;
    }
    Config cfg( "qpe" );
    cfg.setGroup( "AlarmClock" );
    cfg.writeEntry( "Visible", visible );
    cfg.write();
    sync();
    QCopEnvelope( "QPE/AlarmClockApplet", "checkAlarmClock()" );
#endif
}

void AlarmSetting::initAlarmRecord()
{
    QFile file( alarmPath + alarmFile );
    if ( !file.exists() ) {
        for ( int i = 0; i < AlarmCount; i++ ) {
            m_alarms[i].id = i;
            m_alarms[i].time = QTime( 0, 0, 0 );
            m_alarms[i].type = MusicDefault;
            m_alarms[i].path = SelectMusicDlg::getDefMusicPath();
            m_alarms[i].days = 0x7f;
            qDebug( "alarmIdentity is %d", m_alarms[i].id );
        }
        saveAlarmRecord();
        return;
    }
    if ( file.open( IO_ReadOnly ) ) {
        qDebug( "file exist" );
        QDataStream stream( &file );
        for ( int i = 0; i < AlarmCount; i++ ) {
            stream >> m_alarms[i].id;
            stream >> m_alarms[i].time;
            stream >> m_alarms[i].type;
            stream >> m_alarms[i].path;
            stream >> m_alarms[i].days;
            qDebug( "alarmIdentity is %d", m_alarms[i].id );
        }
        file.close();
    } else {
        for ( int i = 0; i < AlarmCount; i++ ) {
            m_alarms[i].id = i;
            m_alarms[i].time = QTime( 0, 0, 0 );
            m_alarms[i].type = MusicDefault;
            m_alarms[i].path = SelectMusicDlg::getDefMusicPath();
            m_alarms[i].days = 0x7f;
        }
        saveAlarmRecord();
        qDebug( "read file fail" );
        return;
    }
    for ( int i = 0; i < AlarmCount; i++ ) {
        QFileInfo info( m_alarms[i].path );
        if ( m_alarms[i].type == MusicDefault ) {
            if ( info.exists() ) {
                int num = SelectMusicDlg::getMusicNum( m_alarms[i].path );
                if ( num < 0 || num >= MusicCount ) {
                    m_alarms[i].path = SelectMusicDlg::getDefMusicPath();
                    saveAlarmRecord();
                }
            } else {
                m_alarms[i].path = SelectMusicDlg::getDefMusicPath();
                saveAlarmRecord();
            }
        } else if ( !info.exists() ) {
            m_alarms[i].path = SelectMusicDlg::getDefMusicPath();
            m_alarms[i].type = MusicDefault;
            saveAlarmRecord();
        }
    }
}

bool AlarmSetting::saveAlarmRecord()
{
    QDir dir( alarmPath );
    if ( !dir.exists() )
        dir.mkdir( alarmPath );
    QFile file( alarmPath + alarmFile );
    if ( file.open( IO_WriteOnly ) ) {
        QDataStream stream( &file );
        for ( int i = 0; i < AlarmCount; i++ ) {
            stream << m_alarms[i].id;
            stream << m_alarms[i].time;
            stream << m_alarms[i].type;
            stream << m_alarms[i].path;
            stream << m_alarms[i].days;
        }
        file.close();
        sync();
        return TRUE;
    } else {
        qDebug( "write file fail" );
        return FALSE;
    }
}

void AlarmSetting::SlotProcCancelClicked()
{
    close();
}

AlarmSetting::~AlarmSetting()
{
}

void AlarmSetting::slotProcDateButtonGroup( int id )
{
    if ( m_dateGroup->find( id )->isOn() )
        m_alarms[m_index].days |= weekday[id];
    else
        m_alarms[m_index].days &= ~weekday[id];
}

void AlarmSetting::readNextAlarm()
{
    m_nextId = AlarmCount;
    QDateTime now = QDateTime::currentDateTime();
    for ( int i = 0; i < AlarmCount; i++ ) {
        uchar days = m_alarms[i].days;
        if ( ( days >> 7 ) == 0 )
            continue;
        QDateTime when( now.date(), m_alarms[i].time );
        for ( int j = 0; j < 8; j++ ) {
            if ( ( days & (uchar)( 1 << ( when.date().dayOfWeek() - 1 ) ) ) && when > now ) {
                if ( m_nextId == AlarmCount ) {
                    m_nextId = i;
                    m_next = when;
                } else if ( m_next > when ) {
                    m_nextId = i;
                    m_next = when;
                }
                break;
            }
            when = when.addDays( 1 );
        }
    }
}

void AlarmSetting::SlotProcMusicButtonGroup( int )
{
}

void AlarmSetting::slotProcMinRightArrowPress()
{
    m_minRight->setPixmap( *m_rightPressed );
}

void AlarmSetting::slotProcMinLeftArrowPress()
{
    m_minLeft->setPixmap( *m_leftPressed );
}

void AlarmSetting::slotProcHourRightArrowPress()
{
    m_hourRight->setPixmap( *m_rightPressed );
}

void AlarmSetting::slotProcHourLeftArrowPress()
{
    m_hourLeft->setPixmap( *m_leftPressed );
}

void AlarmSetting::slotProcOnOffToggled( bool on )
{
    if ( on )
        m_alarms[m_index].days |= 0x80;
    else
        m_alarms[m_index].days &= 0x7f;
}
