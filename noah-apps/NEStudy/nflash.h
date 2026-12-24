// nflash.h: NFlash, the list of lessons (files of the learning centre) and its buttons
#ifndef NFLASH_H
#define NFLASH_H

#include <nmqwidget.h>
#include <qmap.h>

class NFlashPlay;
class NMFileBrowser;
class NMListBox;
class NMWaiter;
class QListBoxItem;

// what is studied; the subjects are different for STUDY_SYNC and the others
enum StudyType { STUDY_SYNC, STUDY_EXAM, STUDY_VIDEO, STUDY_TEST, STUDY_CLASSICAL };

class NFlash : public NMQWidget
{
    Q_OBJECT
public:
    NFlash( QWidget *parent = 0, int type = 0, int subject = 0, const char *name = 0,
            WFlags f = WType_TopLevel, bool hasTaskBar = FALSE );
    ~NFlash();

    void Init();
    void SetAppType( int type, int subject );
    void AutoAddFile();
    void SetSearchPath( char *path );
    void SetSdSearchPath( char *path );
    void SearchingLesson( const char *path );
    int updateList( int skip );

    virtual void ButtonClicked( WindowDecorationInterface::Button );
    virtual QString GetButtonImageSrc( WindowDecorationInterface::Button, int state ) const;
    virtual QString GetButtonTip( WindowDecorationInterface::Button );
    virtual QImage GetButtonImage( WindowDecorationInterface::Button, int state ) const;

    void openFile();

public slots:
    void AutoAddAllLesson();
    void SearchAllLesson();
    void AutoSearchFile();
    void removeItem();
    void deleteItem();
    void ClearItems();
    void endOpenFile();
    void setListBoxBottomItem( QListBoxItem * );
    void setListBoxTopItem( QListBoxItem * );
    void Play( QListBoxItem * );

protected:
    void keyPressEvent( QKeyEvent * );
    void keyReleaseEvent( QKeyEvent * );
    void closeEvent( QCloseEvent * );

private:
    bool isLesson( const char *name, int unused, int *kind );

    int m_reserved;                     // ? set to 0, never read
    QListBoxItem *m_current;
    NMListBox *m_list;
    NFlashPlay *m_player;
    char m_path[256];
    void ( NFlash::*m_button[4] )();
    QMap<int, QString> *m_files;        // number in m_list: path
    int m_type;
    int m_subject;
    NMFileBrowser *m_browser;
    NMWaiter *m_waiter;
    char m_config[128];                 // the file with the list: a line with the last place, then a path a line

    static int iKey;
};

#endif
