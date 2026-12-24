#ifndef SEARCHRESULT_H
#define SEARCHRESULT_H

#include <qlistview.h>
#include "nmqwidget.h"

/* The files that were found; the marked ones go to the list of the main window */
class searchResult : public NMQWidget
{
    Q_OBJECT
public:
    searchResult(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~searchResult();

    bool searchFile(const char *dir, const char *word);

protected:
    int GetButtonWidth(WindowDecorationInterface::Button);
    QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button);
    void closeEvent(QCloseEvent *);
    void keyReleaseEvent(QKeyEvent *);

private:
    QListView list;             // columns: path, name, size, sort
};

#endif
