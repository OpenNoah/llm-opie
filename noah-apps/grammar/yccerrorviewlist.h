// YccErrorViewList: the list of the questions answered wrongly.

#ifndef YCCERRORVIEWLIST_H
#define YCCERRORVIEWLIST_H

#include <qstring.h>
#include <nmqdialog.h>

class MYListView;
class QListViewItem;
class QVBoxLayout;

class YccErrorViewList : public NMQDialog
{
    Q_OBJECT
public:
    YccErrorViewList(QWidget *parent = 0, char *title = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccErrorViewList();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);

public slots:
    void clickListViewItem(QListViewItem *lvi);
    void deleteOne();
    void deleteAll();

private:
    void initListView();

    MYListView *m_view;             // +212
    QVBoxLayout *m_layout;          // +216
};

#endif
