// GDKFavorites: the favorites. gdkfavorite.conf holds up to 12 of them, FAVORITE0..: the favorite's name and
// its entries (at most 50) as "pack/number of the theme", tab-separated.
// The window lists the names; a click opens one (GDKFavContent), or picks it (selectName()).
//
// Reconstructed from the GDK binary. Function names are the vendor's (dynamic
// symbols); member and parameter names ours.

#ifndef GDKFAVORITES_H
#define GDKFAVORITES_H

#include <qstringlist.h>
#include "nk2window.h"
#include "nk2config.h"
#include "nk2noh.h"
#include "gdkpublic.h"

class QListBox;
class NK2SkinButton;
class GDKFavContent;

class GDKFavorites : public NK2Window
{
    Q_OBJECT
public:
    GDKFavorites(bool selectMode, QWidget *parent, const char *name = 0);
    GDKFavorites(QWidget *parent = 0, const char *name = 0);
    ~GDKFavorites();

    // Shows the favorites (modal, maximized).
    static void showWindow(QWidget *parent);
    // Adds theme number no of the pack info to the favorite called name. false: it is full.
    static bool addLemma(const QString &name, ulong no, const tagDataPackInfo &info);
    // Lets the user pick a favorite; returns its name, or an empty string.
    static QString selectName(QWidget *parent);

    QString getSelectName();
    void refresh();

public slots:
    void updateListBox(int);
    void setLemmaList(const QStringList &list);

private slots:
    void procTitleButtonClicked();
    void procSelectionChanged();
    void procListBoxClicked();

protected:
    virtual void closeEvent(QCloseEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    void loadFavorites();
    void saveFavorites();
    void procNew();
    void procDelete();
    void procRename();
    void procClear();

    GDKFavContent *m_content;            // the opened favorite
    NK2SkinButton *m_titleButtons[5];   // new, delete, rename, clear, up (disabled)
    NK2Config m_config;                 // gdkfavorite.conf
    QListBox *m_list;
    QStringList m_lemmas;               // each favorite's entries, tab-separated
    bool m_selectMode;
    QString m_selectName;

    static GDKFavorites *s_pWindow;
};

#endif
