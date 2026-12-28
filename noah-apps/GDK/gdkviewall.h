// GDKViewAll: all themes of the open pack in one list, with the text of the selected one beside them. For tests: the
// folder search of GDKViewMenu opens it for the name "test".
//
// Reconstructed from the GDK binary. Function names are the vendor's (dynamic symbols); member and parameter names ours.

#ifndef GDKVIEWALL_H
#define GDKVIEWALL_H

#include "nk2window.h"
#include "nk2noh.h"
#include "gdkpublic.h"

class QFrame;
class QListBox;
class QListBoxItem;
class QTextBrowser;
class QHBoxLayout;
class NK2SkinButton;

#define GDK_MAX_THEMES 5000

class GDKViewAll : public NK2Window
{
    Q_OBJECT
public:
    GDKViewAll(QWidget *parent = 0, const char *name = 0);
    ~GDKViewAll();

private slots:
    void procTitleButtonClicked();
    void procSelectionChanged();
    void procUp();
    void procRead(QListBoxItem *);

private:
    void initUI();
    void initTitleWidgets();
    void loadData();

protected:
    virtual void closeEvent(QCloseEvent *e);

private:
    NK2SkinButton *m_titleButtons[2];   // view, up
    QFrame *m_frame;
    QListBox *m_list;
    bool m_ready;                       // a click opens the theme
    QTextBrowser *m_view;
    QHBoxLayout *m_layout;
    int m_unused;
    QString m_text;                     // never used
    tagFileItemStruct m_item;           // the selected theme
    QString m_names[GDK_MAX_THEMES];    // the numbers
    nk2_ulong32 m_offsets[GDK_MAX_THEMES];
    nk2_ulong32 m_sizes[GDK_MAX_THEMES];
};

#endif
