// The channel for the network between two devices
#ifndef AD_HOCMODE_H
#define AD_HOCMODE_H

#include "nmqdialog.h"
#include <qstring.h>

#include "channels.h"

class QComboBox;
class QIconView;
class QPushButton;

class Ad_HocMode : public NMQDialog
{
    Q_OBJECT
public:
    Ad_HocMode(QString name);
    ~Ad_HocMode();

private slots:
    void procOKBtnClick();
    void slotHighlightedItem(int channel);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void loadChannelTable(int channel);

    QIconView *back;
    QPushButton *okButton;
    QPushButton *cancelButton;
    QComboBox *box;
    int channel;
    QString essid;
};

#endif
