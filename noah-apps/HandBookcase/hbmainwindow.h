// HBMainWindow: the open pack's search page: the keyword box with its history list, the
// search button, and the links to the advanced search, the pack's menu, the bookmarks and
// the flash demo (help).
//
// Reconstructed from the HandBookcase binary. Function names are the vendor's (dynamic
// symbols); member and parameter names ours.

#ifndef HBMAINWINDOW_H
#define HBMAINWINDOW_H

#include <qstringlist.h>
#include "nk2window.h"
#include "hbpublic.h"

class QListBox;
class NK2LineEdit;
class NK2SkinButton;

// The message when the keyword is empty (translated with tr()).
extern QString PLEASE_INPUT_KEYWORD;

class HBMainWindow : public NK2Window
{
    Q_OBJECT
public:
    HBMainWindow(const QString &title, QWidget *parent = 0, const char *name = 0);
    ~HBMainWindow();

private slots:
    void slotInputBoxFocusIn();
    void procBtnSearchClicked();
    void procListClicked();
    void showLemmaList();
    void hideLemmaList();
    void procAdvancedSearch();
    void procViewByMenu();
    void procMyBookmark();
    void procViewPackInfo();
    void lineEditKeyPressed(QKeyEvent *e);
    void procBtnDownClicked();
    void procHelp();

protected:
    virtual void mousePressEvent(QMouseEvent *e);
    virtual void keyPressEvent(QKeyEvent *e);
    virtual void resizeEvent(QResizeEvent *e);

private:
    void initUI();
    void readConfig();
    void saveConfig();
    bool checkInput();

    QWidget *m_unused1;             // RE: +0xe8, set to 0 and deleted, never created
    QWidget *m_unused2;             // RE: +0xec, likewise
    NK2LineEdit *m_input;
    NK2SkinButton *m_btnDown;       // opens the history list
    QListBox *m_list;               // the history list
    QStringList m_history;          // the last keywords (at most 10), the newest first
    QString m_title;                // the pack's name
    NK2SkinButton *m_btnSearch;
    NK2SkinButton *m_btnAdvanced;
    NK2SkinButton *m_btnViewMenu;
    NK2SkinButton *m_btnBookmark;
    NK2SkinButton *m_btnHelp;
};

#endif
