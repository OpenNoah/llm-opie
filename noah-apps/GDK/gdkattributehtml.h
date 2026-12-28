// GDKAttributeHtml: a theme's place in the pack and its points of knowledge, as a table.
//
// Reconstructed from the GDK binary. Function names are the vendor's (dynamic symbols); member and parameter names ours.

#ifndef GDKATTRIBUTEHTML_H
#define GDKATTRIBUTEHTML_H

#include "nk2window.h"
#include "gdkpublic.h"

class QTextBrowser;
class NK2SkinButton;

class GDKAttributeHtml : public NK2Window
{
    Q_OBJECT
public:
    // path: the theme's path in the pack: folders and number, separated by "\\".
    GDKAttributeHtml(const QString &path, QWidget *parent = 0, const char *name = 0);
    ~GDKAttributeHtml();

    static void showWindow(QString path, QWidget *parent);

private:
    void initUI();

    NK2SkinButton *m_button;    // without a picture
    QTextBrowser *m_view;
    QString m_path;

    static GDKAttributeHtml *s_pWindow;
};

#endif
