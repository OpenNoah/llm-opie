// GDKProPreview: the themes of a folder (by number), with the text of the selected one beside them.
//
// Reconstructed from the GDK binary. Function names are the vendor's (dynamic symbols); member and parameter names ours.

#ifndef GDKPROPREVIEW_H
#define GDKPROPREVIEW_H

#include "nk2window.h"
#include "nk2noh.h"
#include "gdkpublic.h"

class QFrame;
class QListBox;
class QListBoxItem;
class QTextView;
class QHBoxLayout;
class NK2SkinButton;

class GDKProPreview : public NK2Window
{
    Q_OBJECT
public:
    // dir: has to live as long as the window.
    GDKProPreview(tagDirContentStruct *dir, QString title, QWidget *parent = 0, const char *name = 0);
    ~GDKProPreview();

    static void showWindow(tagDirContentStruct *dir, QString title, QWidget *parent = 0, const char *name = 0);

private slots:
    void procTitleButtonClicked();
    void procSelectionChanged();
    void procUp();
    void procRead(QListBoxItem *);
    void procEnterRead(QListBoxItem *);
    void initListBox();

protected:
    virtual void closeEvent(QCloseEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    void loadData();

    NK2SkinButton *m_titleButtons[2];   // view, up
    QFrame *m_frame;
    QListBox *m_list;
    bool m_ready;                       // the selected theme has been shown: a click opens it
    QTextView *m_view;
    QHBoxLayout *m_layout;
    int m_unused;
    QString m_text;                     // never used
    QString m_title;
    tagDirContentStruct *m_dir;
    int m_unused2[2];
    tagFileItemStruct m_item;           // the selected theme

    static GDKProPreview *s_pWindow;
};

#endif
