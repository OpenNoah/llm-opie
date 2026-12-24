// The data of the user: a page for the pupil, a page for the parents.
#ifndef USERINFO_H
#define USERINFO_H

#include <qframe.h>

class MyParentInfoView;
class MyUserInfoView;
class NMTapButton;
class QWidgetStack;

class UserInfo : public QFrame
{
    Q_OBJECT
public:
    UserInfo( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~UserInfo();

protected:
    void closeEvent( QCloseEvent *e );
    void keyPressEvent( QKeyEvent *e );

public slots:
    void slotProcTapUserInfoClicked();
    void slotProcTapParentInfoClicked();

private:
    bool checkDataSave();

    NMTapButton *m_userTab;
    NMTapButton *m_parentTab;
    QWidgetStack *m_stack;
    MyUserInfoView *m_user;
    MyParentInfoView *m_parent;
};

#endif
