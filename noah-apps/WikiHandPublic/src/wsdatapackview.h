// WSDataPackView: the "Data Packages Information" dialog (the open pack's file, name,
// version and creation time, and the search engine's version).
//
// Reconstructed from the HandBookcase binary. Function names are the vendor's (dynamic
// symbols); member and parameter names ours.

#ifndef WSDATAPACKVIEW_H
#define WSDATAPACKVIEW_H

#include "nk2dialog.h"

class QTextBrowser;

class WSDataPackView : public NK2Dialog
{
    Q_OBJECT
public:
    WSDataPackView(QWidget *parent = 0, const char *name = 0);
    ~WSDataPackView();

    // Shows the dialog (modal, maximized).
    static void showInfo(QWidget *parent = 0, const char *name = 0);

private:
    void initUI();

    QTextBrowser *m_view;
};

#endif
