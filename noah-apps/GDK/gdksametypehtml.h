// GDKSameTypeHtml: the kinds of points of knowledge a theme shares with others; a click lists the other themes
// (HBResult).
//
// Reconstructed from the GDK binary. Function names are the vendor's (dynamic symbols); member and parameter names ours.

#ifndef GDKSAMETYPEHTML_H
#define GDKSAMETYPEHTML_H

#include "nk2window.h"
#include "nk2noh.h"
#include "gdkpublic.h"

class QListBox;
class NK2SkinButton;

class GDKSameTypeHtml : public NK2Window
{
    Q_OBJECT
public:
    // no: the theme's number.
    GDKSameTypeHtml(tagFileItemStruct item, const QString &no, QWidget *parent = 0, const char *name = 0);
    ~GDKSameTypeHtml();

    static void showTypeWindow(tagFileItemStruct item, QString no, QWidget *parent);
    static int hasSameTypeTheme(ulong no, T_NOH_KP kp);

private slots:
    void procListBoxClicked();

private:
    void initUI();
    void ComputeSameType(T_NOH_KP kp);

    NK2SkinButton *m_button;            // without a picture
    int m_unused[7];
    QString m_no;
    QListBox *m_list;
    QString m_unusedNames[3];
    tagFileItemStruct m_item;

    static GDKSameTypeHtml *s_pWindow;
    static int s_bSelfIsTopWindow;
};

#endif
