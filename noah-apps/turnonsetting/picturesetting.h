// Choice of the picture: a built-in one or one of the user's.
#ifndef PICTURESETTING_H
#define PICTURESETTING_H

#include <qstring.h>
#include <qwidget.h>
#include <nmqdialog.h>

class BottomZone;
class NMTapButton;
class QVBoxLayout;
class RightList;
class RightZone;

class PictureZone : public QWidget
{
    Q_OBJECT
public:
    PictureZone( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~PictureZone();
    QString currentPath();
    void selectNone();
    RightZone *rightZone() { return m_right; }
    RightList *rightList() { return m_list; }

public slots:
    void slotProcTapInlineClicked();
    void slotProcTapAlbumClicked();

private:
    NMTapButton *m_inlineTap;
    NMTapButton *m_albumTap;
    RightZone *m_right;
    RightList *m_list;
};

class PictureSetting : public NMQDialog
{
    Q_OBJECT
public:
    PictureSetting( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE );
    ~PictureSetting();

protected:
    bool eventFilter( QObject *o, QEvent *e );

public slots:
    void buttonClicked( int button );

private:
    void saveConfig();

    QVBoxLayout *m_layout;
    PictureZone *m_zone;
    BottomZone *m_bottom;
    QWidget *m_page;
};

#endif
