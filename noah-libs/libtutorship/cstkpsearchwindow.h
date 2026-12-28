// Looks for a knowledge point by its name (libtutorship.so).
#ifndef CSTKPSEARCHWINDOW_H
#define CSTKPSEARCHWINDOW_H

#include <qframe.h>
#include <qlist.h>
#include <qlistbox.h>

#include "stkp.h"
#include "stqdialog.h"

class QLineEdit;

class CKpListBoxItem : public QListBoxText
{
public:
    CKpListBoxItem(QListBox *list, tagKp *k) : QListBoxText(list, k->name), kp(k) {}

    tagKp *kp;                  // 32
};

// A line for the name, and below it the points that begin with it
class CKpCombobox : public QFrame
{
    Q_OBJECT
public:
    CKpCombobox(QList<tagKp> *l, QWidget *parent = 0);

    tagKp *getSelected();

public slots:
    void delete_clk();

private slots:
    void filter(const QString &text);
    void selected(const QString &text);
    void selected(QListBoxItem *item);

private:
    QLineEdit *edit;            // 188
    QListBox *box;              // 192
    QList<tagKp> *kps;          // 196: sorted by the names
};

class CSTKpSearchWindow : public STQDialog
{
    Q_OBJECT
public:
    CSTKpSearchWindow(QList<tagKp> *l, QWidget *parent = 0, const char *name = 0);

public slots:
    void slot_ok();

protected:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

private:
    QList<tagKp> *kps;          // 200
    CKpCombobox *combo;         // 204

public:
    tagKp *kp;                  // 208: what was chosen, or 0
};

#endif
