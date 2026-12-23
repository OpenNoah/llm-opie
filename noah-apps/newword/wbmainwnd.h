/*
 * wbmainwnd.h: WBMainWnd, the groups of the chosen word book. Title bar
 * buttons: add, rename and delete a group, make it the default one (new words
 * go there) and cancel that.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef WBMAINWND_H
#define WBMAINWND_H

#include <qlistbox.h>
#include <nmqwidget.h>

class WBMainWnd : public NMQWidget
{
    Q_OBJECT
public:
    WBMainWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~WBMainWnd();
    QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button button);
    int GetButtonWidth(WindowDecorationInterface::Button button);
    QString GetButtonTip(WindowDecorationInterface::Button button);
    void initTitleList();

    QListBox *m_list;               /* +0xc8 the groups; WBAddWnd changes it */
    int m_unused[6];                /* +0xcc not used */
    unsigned short m_groups;        /* +0xe4 number of groups */

protected:
    bool event(QEvent *e);

protected slots:
    void addButtonClicked();
    void changeButtonClicked();
    void deleteButtonClicked();
    void defaultButtonClicked();
    void cancelButtonClicked();
    void procTitleListClicked(QListBoxItem *item);
    void procselectionChanged();
};

#endif
