#include "ad_hocmode.h"
#include "noah_net_manager.h"

#include <qpe/config.h>
#include <qcombobox.h>
#include <qiconview.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <stdlib.h>
#include "nmmessagedialog.h"

extern int cEquipment;

Ad_HocMode::Ad_HocMode(QString)
    : NMQDialog(0, 0, FALSE, 0, TRUE)
{
    setCaption(tr("High-Class"));
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    setName("Ad_HocMode");
    channel = 0;
    essid = "";
    back = NULL;
    back = new QIconView(this);
    back->setGeometry(0, 0, 320, 165);
    back->setFocusPolicy(NoFocus);
    QLabel *label = new QLabel(tr("Set the same channel to other 1500 main engine"), back);
    label->setGeometry(60, 2, 200, 60);
    box = new QComboBox(this);
    box->setGeometry(85, 66, 120, 24);
    box->setSizeLimit(13);
    int n = 0;
    const char *name = noah_net_connecting_essid(cEquipment);
    if (name)
        essid = name;
    if (!essid.isEmpty()) {
        Config cfg("wirelesslist");
        cfg.setGroup(essid);
        n = cfg.readNumEntry("Channel");
    }
    loadChannelTable(n);
    box->connect(box, SIGNAL(highlighted(int)), this, SLOT(slotHighlightedItem(int)));
    okButton = new QPushButton(tr("OK"), this);
    okButton->setGeometry(140, 175, 60, 30);
    okButton->connect(okButton, SIGNAL(clicked()), this, SLOT(procOKBtnClick()));
    cancelButton = new QPushButton(tr("Cancel"), this);
    cancelButton->setGeometry(220, 175, 60, 30);
    cancelButton->connect(cancelButton, SIGNAL(clicked()), this, SLOT(close()));
    setFocusPolicy(StrongFocus);
    setFixedSize(320, 240);
    move(-1, -1);
    showMaximized();
}

Ad_HocMode::~Ad_HocMode()
{
    if (cancelButton)
        delete cancelButton;
    if (okButton)
        delete okButton;
    if (box)
        delete box;
    if (back)
        delete back;
}

void Ad_HocMode::loadChannelTable(int channel)
{
    for (int i = 0; i < 14; i++) {
        if (i == 0)
            box->insertItem(tr("Auto"));
        else
            box->insertItem(channels[i]);
    }
    if (channel > 0)
        box->setCurrentItem(channel);
}

void Ad_HocMode::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        switch (e->key()) {
        case Key_Enter:
            procOKBtnClick();
            break;
        case Key_Escape:
            close();
            break;
        }
    }
}

void Ad_HocMode::procOKBtnClick()
{
    int ret = noah_net_set_channel(cEquipment, channel);
    if (ret == 1) {
        NMMessageDialog::information(this, tr("Save successfully!"), 2000, 220, 124);
        Config cfg("wirelesslist");
        cfg.setGroup(essid);
        cfg.writeEntry("Channel", channel);
        cfg.write();
        system("sync");
    } else {
        NMMessageDialog::information(this, tr("Save fail!"), 2000, 220, 124);
    }
    close();
}

void Ad_HocMode::slotHighlightedItem(int n)
{
    channel = n;
}
