// GDKMainWindow: the packs (*.ssl of type NOH_DATA_GDK) as icons, and the search in all of them: for text, or for points
// of knowledge of the themes, questions or solutions.
//
// Reconstructed from the GDK binary. Function names are the vendor's (dynamic symbols); member and parameter names ours.

#ifndef GDKMAINWINDOW_H
#define GDKMAINWINDOW_H

#include <qstringlist.h>
#include "nk2window.h"
#include "nk2config.h"
#include "gdkpublic.h"

class QIconView;
class QIconViewItem;
class QListBox;
class QCheckBox;
class QRadioButton;
class QPushButton;
class QToolButton;
class NK2LineEdit;
class NK2SkinButton;

class GDKMainWindow : public NK2Window
{
    Q_OBJECT
public:
    GDKMainWindow(QWidget *parent = 0, const char *name = 0);
    // file: a pack to open at once (it is read, but the start shows the list all the same).
    GDKMainWindow(const char *file, QWidget *parent = 0, const char *name = 0);
    ~GDKMainWindow();

    // The file of the pack with this name; null if there is none.
    QString getFileNameByPackName(const QString &name);

signals:
    void stopFindPackage();     // never emitted

public slots:
    void procIconViewItemClicked(QIconViewItem *item);
    void addOnePackage(const QString &file);

private slots:
    void procDirectPackage();
    void loadData();
    void refreshPackages();
    void delPackage();
    void showFavorites();
    void slotInputBoxFocusIn();
    void showLemmaList();
    void hideLemmaList();
    void lineEditKeyPressed(QKeyEvent *e);
    void procBtnDownClicked();
    void procListClicked();
    void procBtnSearchClicked();
    void contentChkBoxClicked();
    void kpChkBoxClicked1();
    void kpChkBoxClicked2();

protected:
    virtual void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    void initIconView();
    void readConfig();
    void saveConfig();
    bool checkInput();
    bool initEngine(const QString &file);
    bool addPackageToView(const QString &file);
    void showViewWindow(const QString &file);

    NK2SkinButton *m_btnFavorites;
    NK2SkinButton *m_btnRefresh;
    NK2SkinButton *m_btnDelete;
    QIconView *m_packs;                 // an item's key is the pack's file
    QPushButton *m_btnSearch;
    NK2LineEdit *m_input;
    QToolButton *m_btnDown;             // opens the history list
    QListBox *m_list;                   // the history list
    QCheckBox *m_kpBoxes[3];            // knowledge points of: theme, question, solution
    int m_unused[4];
    QRadioButton *m_btnContent;         // text search
    QRadioButton *m_btnKp;              // knowledge points
    QString m_file;
    QStringList m_history;              // the last keywords (at most 10), the newest first
    NK2Config m_config;                 // gdkdata.conf: the packs' files, PACK0..
};

#endif
