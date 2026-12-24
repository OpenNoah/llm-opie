// Choice of one of the eight built-in alarm sounds, played when selected.
#ifndef SELECTMUSICDLG_H
#define SELECTMUSICDLG_H

#include <qstring.h>
#include <nmqdialog.h>

class NMPushButton;
class NMRadioButton;
class QButtonGroup;
class QGridLayout;
class QLabel;

enum { MusicCount = 8 };
extern const char *musicName[MusicCount];

class SelectMusicDlg : public NMQDialog
{
    Q_OBJECT
public:
    SelectMusicDlg( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE );
    ~SelectMusicDlg();
    QString getMusicName() const;
    QString getMusicPath() const;
    void setSelect( int index );
    static QString getDefMusicPath();
    static int getMusicNum( const QString &path );      // MusicCount: none of them

protected:
    bool event( QEvent *e );
    void closeEvent( QCloseEvent *e );
    bool eventFilter( QObject *o, QEvent *e );

protected slots:
    void selectChanged( int index );
    void closeMusic();

private:
    void structButtonItems();
    void playMusic();

    bool m_ready;           // the player is open
    int m_index;
    char *m_path;           // RE: never freed
    QString m_unused;
    QLabel *m_label;
    QButtonGroup *m_group;
    QString m_paths[MusicCount];
    NMRadioButton *m_buttons[MusicCount];
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    QGridLayout *m_grid;
};

#endif
