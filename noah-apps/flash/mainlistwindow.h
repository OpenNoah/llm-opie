#ifndef MAINLISTWINDOW_H
#define MAINLISTWINDOW_H

#include <qmap.h>
#include "nmqwidget.h"

class NMFileBrowser;
class NMListBox;
class Player;
class QListBoxItem;

/* The list of films */
class MainListWindow : public NMQWidget
{
    Q_OBJECT
public:
    MainListWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = true);
    ~MainListWindow();

    void ButtonClicked(WindowDecorationInterface::Button);
    QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    QString GetButtonTip(WindowDecorationInterface::Button);

public slots:
    void AutoSearchFile();
    void removeItem();
    void ClearItems();
    void OpenFlash(QListBoxItem *);
    void endOpenFile();
    void OpenFlashClick(QListBoxItem *);
    void setListBoxBottomItem(QListBoxItem *);
    void setListBoxTopItem(QListBoxItem *);
    void SetPlayFlag();

protected:
    bool eventFilter(QObject *, QEvent *);

private:
    void Init();
    void LoadConfig();
    void SaveConfig();
    void AutoAddFile();
    void refreshFile();
    void openFile();
    void SearchingLesson(char *path);

    NMListBox *list;
    QListBoxItem *current;
    QString file;
    void (MainListWindow::*button[4])();
    NMFileBrowser *browser;
    QMap<int, QString> *files;          // number in the list: path
    Player *player;
    bool playing;
    bool leaving;                       // set by Escape and Menu, not read
};

#endif
