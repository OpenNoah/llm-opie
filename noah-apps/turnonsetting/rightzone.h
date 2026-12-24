// The built-in pictures or music, in two columns; one can be checked.
#ifndef RIGHTZONE_H
#define RIGHTZONE_H

#include <qimage.h>
#include <qlist.h>
#include <qstring.h>
#include <qwidget.h>
#include "settingtype.h"

class RightZone : public QWidget
{
    Q_OBJECT
public:
    RightZone( SettingType type, QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~RightZone();
    QString currentPath();
    void selectNone();
    void setNames( const QList<QString> &names );   // RE: name made up, never called

signals:
    void clicked( int index );

protected:
    void paintEvent( QPaintEvent *e );
    void mousePressEvent( QMouseEvent *e );
    void mouseReleaseEvent( QMouseEvent *e );
    void keyPressEvent( QKeyEvent *e );
    void keyReleaseEvent( QKeyEvent *e );

private:
    void drawBackground( QPainter &p );
    void loadConfig();
    void loadList();

    QList<QString> m_names;
    QList<QString> m_paths;
    QImage m_checkedImage;
    QImage m_uncheckedImage;
    int m_index;                // -1: none
    SettingType m_type;
    QString m_current;
    QString m_dir;
    QString m_filter;
};

#endif
