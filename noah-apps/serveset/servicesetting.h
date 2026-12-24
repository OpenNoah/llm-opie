#ifndef SERVICESETTING_H
#define SERVICESETTING_H

#include <qframe.h>
#include <qwidget.h>
#include "nmqwidget.h"

class QButtonGroup;
class QGridLayout;
class QHBoxLayout;
class QLabel;
class QListView;
class QListViewItem;
class QTextBrowser;
class QVBoxLayout;
class NMPushButton;
class NMRadioButton;

/* The bar with the two buttons; clicked(): 0 OK, 1 cancel */
class BottomZone : public QWidget
{
    Q_OBJECT
    friend class ItemAttribute;
public:
    BottomZone(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~BottomZone();

signals:
    void clicked(int);

public slots:
    void slotProcConfirmClicked();
    void slotProcCancelClicked();

private:
    NMPushButton *okButton;
    NMPushButton *cancelButton;
};

/* The properties of one service */
class ItemAttribute : public NMQWidget
{
    Q_OBJECT
public:
    ItemAttribute(QListViewItem *item, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~ItemAttribute();

signals:
    void StateChanged(int);

public slots:
    void SlotProcBottomClicked(int);
    void SlotProcButtonGroup(int);

protected:
    bool eventFilter(QObject *, QEvent *);

private:
    QLabel *nameTitle;
    QLabel *nameLabel;
    QLabel *captionTitle;
    QLabel *captionLabel;
    QLabel *descriptionTitle;
    QTextBrowser *descriptionText;
    QLabel *stateTitle;
    QLabel *stateLabel;
    NMRadioButton *startButton;
    NMRadioButton *stopButton;
    QButtonGroup *group;
    BottomZone *bottom;
    QGridLayout *grid;
    QHBoxLayout *buttonLayout;
    QHBoxLayout *descriptionLayout;
    QVBoxLayout *layout;
    QListViewItem *item;
    int state;                  // 1: started
};

/* The list of the services */
class ServiceSetting : public QFrame
{
    Q_OBJECT
public:
    ServiceSetting(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~ServiceSetting();

    void load();
    void apply();

public slots:
    void slotProcItemSelected(QListViewItem *);
    void slotProcStateChanged(int);

protected:
    bool eventFilter(QObject *, QEvent *);

private:
    QListView *list;            // columns: id, caption, description, state, 1/0, name, needs a reboot
    ItemAttribute *attribute;
};

#endif
