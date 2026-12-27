// WSFavContent: one favorite's entries, with the summary of the selected one beside them.
//
// Reconstructed from the WikipediaSearch binary. Function names are the vendor's (dynamic
// symbols); member and parameter names ours.

#ifndef WSFAVCONTENT_H
#define WSFAVCONTENT_H

#include <qstringlist.h>
#include "nk2window.h"
#include "wsglobal.h"

class QFrame;
class QListBox;
class QHBoxLayout;
class NK2SkinButton;
class WSTextBrowser;

class WSFavContent : public NK2Window
{
    Q_OBJECT
public:
    // list: the entries' offsets in the pack.
    WSFavContent(const QStringList &list, QWidget *parent = 0, const char *name = 0);
    ~WSFavContent();

    // Unreferenced in the vendor binary (name ours): the last entry read.
    ulong currentOffset();
    QStringList getLemmaList();
    void refresh(const QStringList &list);

private slots:
    void procTitleButtonClicked();
    void procSelectionChanged();
    void procDelete();
    void procClear();
    void procRead();

protected:
    virtual void closeEvent(QCloseEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    void loadData();

    NK2SkinButton *m_titleButtons[3];   // read, delete, clear
    QStringList m_lemmas;               // the entries' offsets
    QFrame *m_frame;
    QListBox *m_list;
    WSTextBrowser *m_view;
    QHBoxLayout *m_layout;
    ulong m_offset;
};

#endif
