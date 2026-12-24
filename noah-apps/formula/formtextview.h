#ifndef FORMTEXTVIEW_H
#define FORMTEXTVIEW_H

#include <nmqdialog.h>

class NK2Dir;
class NK2Driver;
class QTextBrowser;

// A text.
class NK2FormTextView : public NMQDialog
{
    Q_OBJECT
public:
    NK2FormTextView(NK2Driver *driver, NK2Dir *dir, QWidget *parent = 0, const char *name = 0, bool modal = false, WFlags f = 0,
                    bool hasTaskBar = false);
    ~NK2FormTextView();

private:
    void initUI();

    QTextBrowser *m_browser;
    NK2Driver *m_driver;
    NK2Dir *m_dir;
};

#endif
