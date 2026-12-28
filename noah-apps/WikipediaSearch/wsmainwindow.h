// WSMainWindow: the open pack's search page: the keyword box with its history list, the
// buttons "Enter Lemma" (open the entry of that name) and "Search" (full text), the
// favorites in the title bar and the flash demo (help).
//
// Reconstructed from the WikipediaSearch binary. Function names are the vendor's (dynamic
// symbols); member and parameter names ours.

#ifndef WSMAINWINDOW_H
#define WSMAINWINDOW_H

#include <qstringlist.h>
#include "nk2window.h"
#include "wsglobal.h"

class QListBox;
class NK2LineEdit;
class NK2SkinButton;

class WSMainWindow : public NK2Window
{
    Q_OBJECT
public:
    WSMainWindow(const QString &title, QWidget *parent = 0, const char *name = 0);
    // Unreferenced in the vendor binary: the title is the last pack's name (wsdata.conf).
    WSMainWindow(QWidget *parent = 0, const char *name = 0);
    ~WSMainWindow();

signals:
    void stopFindPackage();

public slots:
    void doRead(const QString &name);
    void findAPackage(const QString &file);

private slots:
    void slotInputBoxFocusIn();
    void showFavorites();
    void procBtnEnterClicked();
    void procBtnSearchClicked();
    void procListClicked();
    void showLemmaList();
    void hideLemmaList();
    void loadDataPack();
    void procOpen();
    void procViewPackInfo();
    void lineEditKeyPressed(QKeyEvent *e);
    void procBtnDownClicked();
    void procHelp();

protected:
    virtual void mousePressEvent(QMouseEvent *e);
#ifdef NOAH_HOST_RESIZE
    virtual void resizeEvent(QResizeEvent *e);
#endif
    virtual void keyPressEvent(QKeyEvent *e);
    virtual void closeEvent(QCloseEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    void readConfig();
    void saveConfig();
    bool checkInput(bool strip);

    QWidget *m_unused1;             // RE: set to 0 and deleted, never created
    NK2SkinButton *m_btnFavorites;
    QWidget *m_unused2;             // RE: likewise
    QWidget *m_unused3;             // RE: likewise
    NK2LineEdit *m_input;
    NK2SkinButton *m_btnDown;       // opens the history list
    QListBox *m_list;               // the history list
    NK2SkinButton *m_btnEnter;
    NK2SkinButton *m_btnSearch;
    NK2SkinButton *m_btnHelp;
    QString m_title;                // the pack's name
    QString m_file;                 // wsdata.conf "DataName": the title, or a pack file
    QStringList m_history;          // the last keywords (at most 10), the newest first
    QWidget *m_unused4;             // RE: likewise
};

#endif
