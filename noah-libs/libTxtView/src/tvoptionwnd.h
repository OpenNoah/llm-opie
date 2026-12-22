#ifndef TVOPTIONWND_H
#define TVOPTIONWND_H

// TVOptionWnd: the reader's options dialog (320x214): one "Font-Background" tab
// (TVFontSetWdt) above OK and Cancel. OK saves the options.

#include <nmqdialog.h>

class TVFontSetWdt;

class TVOptionWnd : public NMQDialog
{
    Q_OBJECT
public:
    TVOptionWnd(QWidget *parent = 0, const char *name = 0);
    ~TVOptionWnd();

    // Runs the dialog (modal, maximised); returns exec()'s result (1: OK).
    static int showWindow(QWidget *parent);

protected:
    void initUI();

public slots:
    void procOkClicked();
    void procCancelClicked();

private:
    TVFontSetWdt *m_fontSet;
};

#endif
