#ifndef NSSYUANWENDLG_H
#define NSSYUANWENDLG_H

#include <qstring.h>
#include "NSSQDialog.h"

class QTimer;
class MyNMQTextView;
class NSSPLayMp3;
class NSSPushButton;

// The text of a recording.
class NSSYuanwenDlg : public NSSQDialog
{
    Q_OBJECT
public:
    NSSYuanwenDlg( QString text, QString file, NSSPLayMp3 *player, QWidget *parent = 0, const char *name = 0, bool modal = false,
                   uint flags = 0 );
    ~NSSYuanwenDlg();

    virtual int exec();
    void setState( int state );

signals:
    void playStateChanged( int );

private slots:
    void closeWin();
    void playmp3();
    void testplay();

private:
    void initUI();
    void changePlayBt();

    QString        m_file;
    QString        m_text;
    NSSPushButton *m_pPlay;
    MyNMQTextView *m_pView;
    QTimer        *m_pTimer;
    int            m_playState;     // NSSPLayMp3::PlayState
    NSSPLayMp3    *m_pPlayer;
};

#endif
