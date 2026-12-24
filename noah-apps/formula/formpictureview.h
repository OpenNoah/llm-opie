#ifndef FORMPICTUREVIEW_H
#define FORMPICTUREVIEW_H

#include <nmqdialog.h>

class NK2Dir;
class NK2Driver;
class QLabel;
class QScrollView;

// A picture.
class NK2FormPictureView : public NMQDialog
{
    Q_OBJECT
public:
    NK2FormPictureView(NK2Driver *driver, NK2Dir *dir, QWidget *parent = 0, const char *name = 0, bool modal = false, WFlags f = 0,
                       bool hasTaskBar = false);
    ~NK2FormPictureView();

protected:
    bool eventFilter(QObject *o, QEvent *e);

private:
    void initUI();

    NK2Driver *m_driver;
    NK2Dir *m_dir;
    QScrollView *m_scroll;
    QLabel *m_label;
};

#endif
