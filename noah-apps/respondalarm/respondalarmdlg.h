// The ringing alarm: a moving picture, the time, music and the light.
#ifndef RESPONDALARMDLG_H
#define RESPONDALARMDLG_H

#include <qpixmap.h>
#include <qstring.h>
#include <nmqdialog.h>

class QHBoxLayout;
class QLCDNumber;
class QLabel;
class QTimer;
class QVBoxLayout;

enum MusicType { MusicDefault, MusicMp3, MusicWav, MusicNone };

class RespondAlarmDlg : public NMQDialog
{
    Q_OBJECT
public:
    RespondAlarmDlg( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE );
    ~RespondAlarmDlg();
    void setMusic( QString path, MusicType type );
    void setText( QString text );
    bool isAlone() { return m_alone; }

protected:
    bool event( QEvent *e );
    void closeEvent( QCloseEvent *e );
    void keyPressEvent( QKeyEvent *e );

protected slots:
    void drawPic();
    void closeMusic();

private:
    void loadPix();
    void playMusic();

    int m_index;
    bool m_alone;           // ended by itself, not by a key
    bool m_running;
    bool m_ready;           // the player is open
    MusicType m_type;
    char *m_path;
    QTimer *m_drawTimer;
    QTimer *m_closeTimer;
    QPixmap m_pics[3];
    QLabel *m_pic;
    QLCDNumber *m_lcd;
    QLabel *m_text;
    QVBoxLayout *m_vbox;
    QHBoxLayout *m_hbox;
};

#endif
