// nflash.h: NFlash, the list of the texts of one kind; related to NEStudy's class of the same name
#ifndef NFLASH_H
#define NFLASH_H

#include <nmqwidget.h>
#include <qmap.h>

class CrazyWidget;
class DialogWidget;
class ListenWidget;
class NMFileBrowser;
class NMListBox;
class NMWaiter;
class QListBoxItem;

// the program's name: tshow, seehear, conversation
enum ShowType { SHOW_CRAZY, SHOW_LISTEN, SHOW_DIALOG };

class NFlash : public NMQWidget
{
    Q_OBJECT
public:
    NFlash( QWidget *parent = 0, int type = 0, const char *name = 0,
            WFlags f = WType_TopLevel, bool hasTaskBar = FALSE );
    ~NFlash();

    void Init();
    void SetAppType( int language );
    void AutoAddFile();
    void SetSearchPath( char *path );
    void SetSdSearchPath( char *path );
    void SearchingLesson( const char *path );
    void SearchFile();

    virtual void ButtonClicked( WindowDecorationInterface::Button );
    virtual QString GetButtonImageSrc( WindowDecorationInterface::Button, int state ) const;
    virtual QString GetButtonTip( WindowDecorationInterface::Button );
    virtual QImage GetButtonImage( WindowDecorationInterface::Button, int state ) const;

    void openFile();

public slots:
    void AutoSearchFile();
    void removeItem();
    void ClearItems();
    void endOpenFile();
    void destroy();
    void setListBoxBottomItem( QListBoxItem * );
    void setListBoxTopItem( QListBoxItem * );
    void Play( QListBoxItem * );

protected:
    void keyPressEvent( QKeyEvent * );
    void keyReleaseEvent( QKeyEvent * );

private:
    QListBoxItem *m_current;
    NMListBox *m_list;
    void ( NFlash::*m_button[4] )();
    char m_path[256];
    QMap<int, QString> *m_files;        // number in m_list: path
    int m_type;
    int m_language;                     // SHOW_DIALOG: one of six
    NMFileBrowser *m_browser;
    NMWaiter *m_waiter;
    CrazyWidget *m_crazy;
    ListenWidget *m_listen;
    DialogWidget *m_dialog;

    static int iKey;
};

#endif
