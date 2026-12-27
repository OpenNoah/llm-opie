// WSFavorites: the favorites. bookmark.conf holds up to 12 of them, FAVORITE0..: the
// favorite's name and the offsets of its entries (at most 50) in the pack, tab-separated.
// The window lists the names; a click opens one (WSFavContent), or picks it (selectName()).
//
// Reconstructed from the WikipediaSearch binary. Function names are the vendor's (dynamic
// symbols); member and parameter names ours.

#ifndef WSFAVORITES_H
#define WSFAVORITES_H

#include <qstringlist.h>
#include "nk2window.h"
#include "nk2config.h"
#include "wsglobal.h"

class QListBox;
class NK2SkinButton;
class WSFavContent;

class WSFavorites : public NK2Window
{
    Q_OBJECT
public:
    WSFavorites(bool selectMode, QWidget *parent, const char *name = 0);
    WSFavorites(QWidget *parent = 0, const char *name = 0);
    ~WSFavorites();

    // Shows the favorites (modal, maximized).
    static void showWindow(QWidget *parent);
    // Adds the entry at offset to the favorite called name. false: it is full.
    static bool addLemma(const QString &name, ulong offset);
    // Lets the user pick a favorite; returns its name, or an empty string.
    static QString selectName(QWidget *parent);

    QString getSelectName();
    void refresh();

public slots:
    void setLemmaList(const QStringList &list);
    void updateListBox(int);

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

    WSFavContent *m_content;            // the opened favorite
    NK2SkinButton *m_titleButtons[3];   // new, delete, rename
    NK2Config m_config;                 // bookmark.conf
    QListBox *m_list;
    QStringList m_lemmas;               // each favorite's offsets, tab-separated
    bool m_selectMode;
    QString m_selectName;

    static WSFavorites *s_pWindow;
};

#endif
