#ifndef NMGAMES_H
#define NMGAMES_H

#include <qmap.h>
#include "nmqwidget.h"

class NMFileBrowser;
class NMListBox;
class NMWaiter;
class QListBoxItem;

// The two programs differ in the folder, in the kinds of files and in the player only.
#ifdef ARCADE_GAMES                     // host builds only: in place of the vendor's mame
#define GAMES_NAME "街机大全"
#define GAMES_FILES "*.zip;*.7z"
#define u_home arcade_u_home
#define sd_home arcade_sd_home
#elif defined(SFC_GAMES)
#define GAMES_NAME "模拟天堂16"
#define GAMES_FILES "*.zip;*.smc;*.058"
#define u_home sfc_u_home
#define sd_home sfc_sd_home
#else
#define GAMES_NAME "模拟天堂8"
#define GAMES_FILES "*.gbc;*.nes;*.gb"
#define u_home zsnes_u_home
#define sd_home zsnes_sd_home
#endif
#define GAMES_DIR "娱乐/游戏世界/" GAMES_NAME

extern const char *u_home;              // the disk, with a slash at the end
extern const char *sd_home;             // the card

// The list of games; the second click on one, or Enter, starts its player.
class NMGames : public NMQWidget
{
    Q_OBJECT
public:
    NMGames(QWidget *parent = 0, int unused = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = true);
    ~NMGames();

    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    QString GetButtonTip(WindowDecorationInterface::Button b);
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;

public slots:
    void AutoSearchFile();
    void UpdateFile();
    void removeItem();
    void insertItem(QString &);
    void ClearItems();
    void endOpenFile();
    void setListBoxBottomItem(QListBoxItem *);
    void setListBoxTopItem(QListBoxItem *);
    void Play(QListBoxItem *item);

protected:
    void keyPressEvent(QKeyEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
    bool event(QEvent *e);
    void timerEvent(QTimerEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif

private:
    void Init();
    void AutoAddFile();
    void RefreshFile();
    void openFile();
    void SearchFile();
    bool IsNMGamesFile(unsigned char *path, char *name, int *type);
    void SearchingLesson(const char *path);

    static int iKey;                    // number of the last game in the list

    int reserved;                       // set, never read
    QListBoxItem *current;
    NMListBox *list;
    void (NMGames::*button[4])();
    QMap<int, QString> *files;          // number: path, the bytes of the file name as Latin-1
    NMFileBrowser *browser;
    NMWaiter *waiter;
};

#endif
