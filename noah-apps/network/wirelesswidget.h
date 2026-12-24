// The wireless networks in reach
#ifndef WIRELESSWIDGET_H
#define WIRELESSWIDGET_H

#include "nmqdialog.h"
#include <qcopchannel_qws.h>
#include <qlistview.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qstring.h>

#include "attributewidget.h"
#include "keyinputdialog.h"

class WirelessWidget : public NMQDialog
{
    Q_OBJECT
public:
    WirelessWidget(QString name);
    ~WirelessWidget();

signals:
    void linkHotOver(int device);

public slots:
    void NetMessage(const QCString &msg, const QByteArray &data);

private slots:
    void clickedItem(QListViewItem *item);
    void procSelectMenuItem(QListViewItem *item);
    void linkHotspot(const QString &key);
    void Refresh();
    void attributeButtonSet();
    void refreshIcon(int device);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void initMenuList();

    QCopChannel *channel;
    QListView *list;
    AttributeWidget *attributeWidget;
    keyInputDialog *keyDialog;
    QString unused1;
    QString unused2;
    QString unused3;
    QPushButton *refreshButton;
    QPushButton *cancelButton;
    QPushButton *attributeButton;
    QListViewItem *linkedItem;
    bool linked;
    QPixmap mark;
};

#endif
