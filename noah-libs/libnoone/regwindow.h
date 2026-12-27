/* Asks for the activation code of a pack. */
#ifndef REGWINDOW_H
#define REGWINDOW_H

#include "nmqwidget.h"

class CReadZip;
class CRegInputEdit;

class CRegWindow : public NMQWidget
{
    Q_OBJECT

public:
    /* must: the pack cannot be used without the code, there is no "later" button */
    CRegWindow(CReadZip *zip, const char *id, bool must, QWidget *parent = 0, const char *name = 0);

    void exec();

protected:
    void closeEvent(QCloseEvent *e);
    bool event(QEvent *e);

public slots:
    void slot_ok();
    void help();

private:
    bool m_must;
    const char *m_id;
    CReadZip *m_zip;
    CRegInputEdit *m_edit1;
    CRegInputEdit *m_edit2;
    CRegInputEdit *m_edit3;
    CRegInputEdit *m_edit4;
    bool m_loop;                /* exec() runs */
    bool m_ok;
};

#endif
