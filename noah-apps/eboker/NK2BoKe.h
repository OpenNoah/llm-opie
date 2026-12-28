#ifndef NK2BOKE_H
#define NK2BOKE_H

#include <qpixmap.h>
#include <qtabwidget.h>
#include "NK2BKDefine.h"

class QLabel;
class QTabBar;
class NK2BKAboutMe;
class NK2BKDiary;
class NK2BKFirstPg;
class NKBButton;

// The window of 诺亚博客 with its three pages: 首页, 日志 and 关于我.
class NK2BoKe : public QTabWidget
{
    Q_OBJECT
public:
    NK2BoKe(QWidget *parent = 0, const char *name = 0, bool hasTaskBar = TRUE);
    ~NK2BoKe();

    bool dataBaseisOK();
    static QString getDBErrorMessage(long error);

protected:
    bool event(QEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private slots:
    void toFirstPg();
    void toDiaryPg();
    void toBoKeAboutMe();
    void toShowTabBar();

private:
    bool InitDataBase();
    int createDataBase();
    int createAMDataBase();
    void showDBErrorMessage(long error);
    void changeTabBarToMyPic();
    void creat_Connect();
    QPixmap combPixmap(const QString &first, const QString &body, const QString &end, long count);

    QWidget *m_blank;           // a page that cannot be chosen
    NK2BKFirstPg *m_firstPg;
    NK2BKDiary *m_diary;
    NK2BKAboutMe *m_aboutMe;
    QTabBar *m_tabBar;
    QLabel *m_tabBack;          // lies over the tab bar
    QLabel *m_reserved;
    NKBButton *m_firstBtn;
    NKBButton *m_diaryBtn;
    NKBButton *m_aboutBtn;
    int m_reserved2;
    QPixmap m_firstPix;
    QPixmap m_firstSelPix;
    QPixmap m_diaryPix;
    QPixmap m_diarySelPix;
    QPixmap m_aboutPix;
    QPixmap m_aboutSelPix;
    bool m_hasTaskBar;
    bool b_DataBase;
};

#endif
