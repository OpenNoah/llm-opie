// The window for one entry of the diary.
#ifndef TRAVELWINDOW_H
#define TRAVELWINDOW_H

#include <nmqdialog.h>
#include <sqlite3.h>
#include "mydate.h"

class NLineEdit;
class QComboBox;
class QFrame;
class QHBoxLayout;
class QLabel;
class QScrollView;
class QVBoxLayout;
class TextEdit;

class TravelWindow : public NMQDialog
{
    Q_OBJECT
public:
    // id: row of the entry, 0 for a new one
    TravelWindow( long id, bool edit, QString &caption, QWidget *parent = 0, const char *name = 0 );
    ~TravelWindow();
    // 3 or more: written
    int getChanged();
    // Removes the alarms and sets the next one; db: 0 opens the file. id is not used.
    static void nextAlarm( QDateTime &now, sqlite3 *db, int id );
    // Row of the entry with the next alarm, below 0: none.
    static int AlarmId( sqlite3 *db );
#ifdef NOAH_HOST_PORT
    static QString dueEntries( const QDateTime &from, const QDateTime &now );
#endif
    // The USB storage driver is loaded.
    static bool DEVICE_IN_MODULES();

public slots:
    void editRecord();
    void newRecord();
    void delRecord();
    void saveRecord();

protected:
    void keyPressEvent( QKeyEvent *e );
    void closeEvent( QCloseEvent *e );
#ifdef NOAH_HOST_RESIZE
    void resizeEvent( QResizeEvent *e );
#endif
    QImage GetButtonImage( WindowDecorationInterface::Button b, int state ) const;
    void ButtonClicked( WindowDecorationInterface::Button b );
    QString GetButtonTip( WindowDecorationInterface::Button b );

private slots:
    void setTravelChanged();
    void editTime();
    void editTypeNameTxt();
    void editTypeNameCmbox( int index );
    void typeNameReceiver( int type );
    void editReminder();

private:
    void createChildWidget();
    void layoutChild();
    void initialProperty();
    void initChildContent();
    void initialConnect();
    void initialRecord();
    void removeAllChild();
    void hideSomeWidget();
    void updateTypeName( long type );
    void updateTimeTxt();
    void updateReminder();
    int createDataBase();
    unsigned long GetDiskFreeSize( const char *path );

    MyDate m_date;
    MyTime m_start;
    MyTime m_end;
    MyTime m_reminder;
    long m_id;
    bool m_edit;
    int m_changed;
    sqlite3 *m_db;
    QLabel *m_typeLabel;
    QComboBox *m_type;
    NLineEdit *m_typeText;
    QLabel *m_nameLabel;
    QComboBox *m_name;
    NLineEdit *m_nameText;
    QLabel *m_timeLabel;
    NLineEdit *m_timeText;
    QLabel *m_reminderLabel;
    NLineEdit *m_reminderText;
    QLabel *m_contentLabel;
    TextEdit *m_content;
    QHBoxLayout *m_typeBox;
    QHBoxLayout *m_timeBox;
    QHBoxLayout *m_reminderBox;
    QVBoxLayout *m_labelBox;
    QHBoxLayout *m_contentBox;
    QVBoxLayout *m_frameLayout;
    QFrame *m_frame;
    QScrollView *m_view;
    QVBoxLayout *m_layout;
    bool m_busy;
};

#endif
