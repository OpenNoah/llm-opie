// Choice of the music: a built-in one or one of the user's.
#ifndef MUSICSETTING_H
#define MUSICSETTING_H

#include <qstring.h>
#include <qwidget.h>
#include <nmqdialog.h>

class BottomZone;
class NMTapButton;
class QVBoxLayout;
class RightList;
class RightZone;

class MusicZone : public QWidget
{
    Q_OBJECT
public:
    MusicZone( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~MusicZone();
    QString currentPath();
    void selectNone();
    RightZone *rightZone() { return m_right; }
    RightList *rightList() { return m_list; }

public slots:
    void slotProcTapInlineClicked();
    void slotProcTapMusicClicked();

private:
    NMTapButton *m_inlineTap;
    NMTapButton *m_musicTap;
    RightZone *m_right;
    RightList *m_list;
};

class MusicSetting : public NMQDialog
{
    Q_OBJECT
public:
    MusicSetting( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE );
    ~MusicSetting();

protected:
    bool eventFilter( QObject *o, QEvent *e );

public slots:
    void buttonClicked( int button );

private:
    void saveConfig();

    QVBoxLayout *m_layout;
    MusicZone *m_zone;
    BottomZone *m_bottom;
    QWidget *m_page;
};

#endif
