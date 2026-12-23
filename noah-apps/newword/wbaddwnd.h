/*
 * wbaddwnd.h: WBAddWnd, the window that asks for the name of a new group or
 * for the new name of a group.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef WBADDWND_H
#define WBADDWND_H

#include <nmqwidget.h>

class QLineEdit;
class QPushButton;

class WBAddWnd : public NMQWidget
{
    Q_OBJECT
public:
    WBAddWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~WBAddWnd();
    /* Rename the group oldName; defaultId is its list index if it is the
       default group, else 0. */
    void initLineEdit(char *oldName, int defaultId);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);

protected slots:
    void yesButtonClicked();

private:
    QLineEdit *m_edit;              /* +0xc8 */
    QPushButton *m_yes;             /* +0xcc */
    int m_defaultId;                /* +0xd0 */
    char *m_oldName;                /* +0xd4 */
    unsigned short m_groups;        /* +0xd8 number of groups */
};

#endif
