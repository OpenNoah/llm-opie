// The main window: one line for each of the three passwords.
#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <nmqwidget.h>

class itemWidget;

class MainWidget : public NMQWidget
{
    Q_OBJECT
public:
    MainWidget( QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool bar = FALSE );
    ~MainWidget();

protected:
    bool eventFilter( QObject *o, QEvent *e );
    void keyPressEvent( QKeyEvent *e );

protected slots:
    // kind: 0 user, 1 games, 2 parents. password2 "delete": removes the password
    void judgetEdit( int kind, QString old, QString password, QString password2 );

private:
    void initPassword();
    bool savePassword();
    void codePassword( QString &password );
    void decodePassword( QString &password );

    bool m_done;            // the program ends after the message
    int m_userTries;
    int m_gameTries;
    int m_parentTries;
    int m_unused;           // ?
    QString m_user;
    QString m_game;
    QString m_parent;
    itemWidget *m_userItem;
    itemWidget *m_gameItem;
    itemWidget *m_parentItem;
};

#endif
