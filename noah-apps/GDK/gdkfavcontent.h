// GDKFavContent: the entries of a favorite ("pack/number of the theme"), with the text of the selected one beside them.
//
// Reconstructed from the GDK binary. Function names are the vendor's (dynamic symbols); member and parameter names ours.

#ifndef GDKFAVCONTENT_H
#define GDKFAVCONTENT_H

#include <qstringlist.h>
#include "nk2window.h"
#include "gdkpublic.h"
#include "nk2noh.h"

class QFrame;
class QListBox;
class QListBoxItem;
class QHBoxLayout;
class QTextBrowser;
class NK2SkinButton;

class GDKFavContent : public NK2Window
{
    Q_OBJECT
public:
    GDKFavContent(const QStringList &list, QWidget *parent = 0, const char *name = 0);
    ~GDKFavContent();

    // Unreferenced in the vendor binary (name ours).
    ulong current();
    QStringList getLemmaList();
    void refresh(const QStringList &list);

private slots:
    void procTitleButtonClicked();
    void procSelectionChanged();
    void procDelete();
    void procClear();
    void procUp();
    void procRead(QListBoxItem *);
    void procEnterRead(QListBoxItem *);

protected:
    virtual void closeEvent(QCloseEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    void loadData();
    bool initEngine(const QString &file);

    NK2SkinButton *m_titleButtons[3];   // delete, clear, up
    QStringList m_lemmas;
    QFrame *m_frame;
    QListBox *m_list;
    QTextBrowser *m_view;
    QHBoxLayout *m_layout;
    ulong m_current;                    // never set
    tagFileItemStruct m_item;           // the selected theme
    int m_ready;                        // the selected theme has been shown: a click opens it
};

#endif
