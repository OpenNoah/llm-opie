// Address, mask, gateway and name servers
#ifndef ATTRIBUTEWIDGET_H
#define ATTRIBUTEWIDGET_H

#include "nmqdialog.h"
#include <qstring.h>

class QIconView;
class QLabel;
class QLineEdit;

class AttributeWidget : public NMQDialog
{
    Q_OBJECT
public:
    AttributeWidget(QString name);
    ~AttributeWidget();

signals:
    void linkHotOver(int device);

private slots:
    void procOKBtnClick();

protected:
    void keyPressEvent(QKeyEvent *e);
    bool eventFilter(QObject *o, QEvent *e);

private:
    void initMenuList();
    int checkIPAddress(QString ip);
    QString getIPAddress(int device);

    QIconView *back;
    QLabel *ipLabel;
    QLabel *maskLabel;
    QLabel *gatewayLabel;
    QLabel *dns1Label;
    QLabel *dns2Label;
    QLineEdit *ipEdit;
    QLineEdit *maskEdit;
    QLineEdit *gatewayEdit;
    QLineEdit *dns1Edit;
    QLineEdit *dns2Edit;
    QString unused1;
    QString unused2;
    QString unused3;
};

#endif
