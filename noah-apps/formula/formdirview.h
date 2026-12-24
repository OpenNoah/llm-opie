#ifndef FORMDIRVIEW_H
#define FORMDIRVIEW_H

#include <iostream>
#include <vector>
#include <qstring.h>
#include <nmqdialog.h>

class NK2Dir;
class NK2Driver;
class QListView;
class QListViewItem;

// A directory.
class NK2FormDirView : public NMQDialog
{
    Q_OBJECT
public:
    NK2FormDirView(NK2Driver *driver, NK2Dir *dir, QWidget *parent = 0, const char *name = 0, bool modal = false, WFlags f = 0,
                   bool hasTaskBar = false);
    ~NK2FormDirView();

    void ButtonClicked(WindowDecorationInterface::Button b);

public slots:
    void loadDir();
    void dealFormulaDir(int index);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void initUI();

    NK2Driver *m_driver;
    NK2Dir *m_dir;
    std::vector<QString> *m_data;
    QListView *m_list;
    QListViewItem *m_item;
    bool m_open;                // a formula, picture or text is on the screen
};

#endif
