#include "servicesetting.h"

#include <qbuttongroup.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlistview.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qstringlist.h>
#include <qtextbrowser.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include "nmmessagedialog.h"
#include "nmpushbutton.h"
#include "nmradiobutton.h"

#define SERVICE_MANAGER "/sbin/noah_net_service_manager.sh "

static QString gbk(const char *text)
{
    QString s(text);
    s = QTextCodec::codecForName("GBK")->toUnicode(text);
    return s;
}

static QString configFile("services.ini");     // not used

void BottomZone::slotProcConfirmClicked()
{
    emit clicked(0);
}

void BottomZone::slotProcCancelClicked()
{
    emit clicked(1);
}

ItemAttribute::ItemAttribute(QListViewItem *i, QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f)
{
    if (!i)
        return;
    setWFlags(WStyle_ContextHelp);
    item = i;
    setCaption(i->text(1) + gbk("属性"));

    QString path = QPEApplication::qpeDir() + QString("pics/np1000/servicesetting/");
    QPixmap bg;
    bg.load(path + QString("bg.png"));
    setBackgroundPixmap(bg);

    nameTitle = new QLabel(gbk("服务名称 : "), this, 0, 0);
    nameTitle->setBackgroundPixmap(bg);
    nameTitle->setBackgroundOrigin(ParentOrigin);
    nameLabel = new QLabel(item->text(1), this, 0, 0);
    nameLabel->setBackgroundPixmap(bg);
    nameLabel->setBackgroundOrigin(ParentOrigin);
    captionTitle = new QLabel(gbk("显示名称 : "), this, 0, 0);
    captionTitle->setBackgroundPixmap(bg);
    captionTitle->setBackgroundOrigin(ParentOrigin);
    captionLabel = new QLabel(item->text(1), this, 0, 0);
    captionLabel->setBackgroundPixmap(bg);
    captionLabel->setBackgroundOrigin(ParentOrigin);
    descriptionTitle = new QLabel(gbk("说明 : "), this, 0, 0);
    descriptionTitle->setBackgroundPixmap(bg);
    descriptionTitle->setBackgroundOrigin(ParentOrigin);
    descriptionTitle->setAlignment(AlignTop);
    descriptionText = new QTextBrowser(this, 0);
    descriptionText->setFrameStyle(QFrame::NoFrame);
    descriptionText->setText(item->text(2));
    descriptionText->setBackgroundPixmap(bg);
    descriptionText->setBackgroundOrigin(ParentOrigin);
    stateTitle = new QLabel(gbk("服务状态 : "), this, 0, 0);
    stateTitle->setBackgroundPixmap(bg);
    stateTitle->setBackgroundOrigin(ParentOrigin);
    stateLabel = new QLabel(item->text(3), this, 0, 0);
    stateLabel->setBackgroundPixmap(bg);
    stateLabel->setBackgroundOrigin(ParentOrigin);

    startButton = new NMRadioButton(gbk("启动"), this, 0);
    startButton->setFixedWidth(80);
    startButton->setBackgroundPixmap(bg);
    startButton->setBackgroundOrigin(ParentOrigin);
    QPalette pal = startButton->palette();
    pal.setColor(QColorGroup::Foreground, black);
    startButton->setPalette(pal);
    stopButton = new NMRadioButton(gbk("关闭"), this, 0);
    stopButton->setFixedWidth(80);
    stopButton->setBackgroundPixmap(bg);
    stopButton->setBackgroundOrigin(ParentOrigin);
    stopButton->setPalette(pal);

    group = new QButtonGroup(this, 0);
    group->hide();
    group->insert(startButton, 1);
    group->insert(stopButton, 0);
    state = item->text(4).toInt();
    group->setButton(state);
    connect(group, SIGNAL(clicked(int)), this, SLOT(SlotProcButtonGroup(int)));

    bottom = new BottomZone(this, 0, 0);
    connect(bottom, SIGNAL(clicked(int)), this, SLOT(SlotProcBottomClicked(int)));

    layout = new QVBoxLayout(this, 2, -1, 0);
    grid = new QGridLayout(this, 3, 2, 2, -1, 0);
    grid->addWidget(nameTitle, 0, 0);
    grid->addWidget(nameLabel, 0, 1);
    grid->addWidget(captionTitle, 1, 0);
    grid->addWidget(captionLabel, 1, 1);
    grid->addWidget(stateTitle, 2, 0);
    grid->addWidget(stateLabel, 2, 1);
    grid->setAlignment(AlignLeft);
    buttonLayout = new QHBoxLayout(this, 0, -1, 0);
    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(stopButton);
    descriptionLayout = new QHBoxLayout(this, 0, -1, 0);
    descriptionLayout->addWidget(descriptionTitle);
    descriptionLayout->addWidget(descriptionText);
    layout->addLayout(grid);
    layout->addLayout(buttonLayout);
    layout->addLayout(descriptionLayout);
    layout->addWidget(bottom);

    startButton->setFocus();
    bottom->okButton->installEventFilter(this);
    bottom->cancelButton->installEventFilter(this);
    startButton->installEventFilter(this);
    stopButton->installEventFilter(this);
}

ItemAttribute::~ItemAttribute()
{
}

void ItemAttribute::SlotProcButtonGroup(int id)
{
    if (id != 0 && id != 1)
        return;
    state = id;
}

bool ItemAttribute::eventFilter(QObject *, QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        int key = ((QKeyEvent *)e)->key();
        if (key == Key_Escape) {
            SlotProcBottomClicked(1);
            return true;
        } else if (key == Key_Enter) {
            SlotProcBottomClicked(0);
            return true;
        }
    }
    return false;
}

void ItemAttribute::SlotProcBottomClicked(int id)
{
    if (id != 0 && id != 1)
        return;
    switch (id) {
    case 0:
        if (item->text(4).toInt() != state) {
            QString command;
            if (state)
                command = QString("%0 %1;%2 %3 1").arg(QString(SERVICE_MANAGER "start_service ")).arg(item->text(5))
                          .arg(QString(SERVICE_MANAGER "set_service_autorun_conf ")).arg(item->text(5));
            else
                command = QString("%0 %1;%2 %3 0").arg(QString(SERVICE_MANAGER "stop_service")).arg(item->text(5))
                          .arg(QString(SERVICE_MANAGER "set_service_autorun_conf ")).arg(item->text(5));
            printf("#%s#\n", command.ascii());
            system(command.ascii());
            if ("0" != item->text(6).stripWhiteSpace()) {
#line 213
                NMMessageDialog *dialog = new NMMessageDialog(0, true, 0, 0);
                CHECK_PTR(dialog);
                dialog->setText(gbk("要使设置生效必须复位，现在复位?"));
                dialog->setButton(NMMessageDialog::Button0, gbk("是"), 0, 0);
                dialog->setButton(NMMessageDialog::Button1, gbk("否"), 0, 0);
                dialog->setIcon(NMMessageDialog::IconInformation);
                if (dialog->exec()) {
                    delete dialog;
                    system("reboot");
#ifndef __mips__
                    dialog = 0;         // vendor bug: deleted twice
#endif
                }
                delete dialog;
            }
            emit StateChanged(state);
        }
    case 1:
        close();
    }
}

ServiceSetting::ServiceSetting(QWidget *parent, const char *name, WFlags f)
    : QFrame(parent, name, f)
{
    list = 0;
    attribute = 0;
    setCaption(gbk("服务设置"));
    setWFlags(WStyle_ContextHelp);
    list = new QListView(this, 0);
    list->setGeometry(0, 0, 320, 214);
    list->addColumn("id", 0);
    list->addColumn(gbk("名称"), 55);
    list->addColumn(gbk("描述"), 206);
    list->addColumn(gbk("状态"), 55);
    list->addColumn("status", 0);
    list->addColumn("name", 0);
    list->addColumn("autoflag", 0);
    list->setAllColumnsShowFocus(true);
    list->setShowSortIndicator(true);
    list->installEventFilter(this);
    connect(list, SIGNAL(clicked( QListViewItem* )), this, SLOT(slotProcItemSelected( QListViewItem* )));
    load();
    list->setCurrentItem(list->firstChild());
}

BottomZone::~BottomZone()
{
}

ServiceSetting::~ServiceSetting()
{
}

void ServiceSetting::slotProcItemSelected(QListViewItem *item)
{
    if (!item)
        return;
    // Vendor bug: the window is only closed, never deleted
    attribute = new ItemAttribute(item, 0, "ServiceAttribute", 0);
    attribute->showMaximized();
    connect(attribute, SIGNAL(StateChanged(int)), this, SLOT(slotProcStateChanged(int)));
}

void ServiceSetting::slotProcStateChanged(int)
{
    load();
}

/* Starts and stops the services as the list says. Not called */
void ServiceSetting::apply()
{
    if (!list->firstChild())
        return;
    for (QListViewItemIterator it(list); it.current(); ++it) {
        QString command;
        if (it.current()->text(4) != "0")
            command = QString("%0 %1").arg(QString(SERVICE_MANAGER "start_service ")).arg(it.current()->text(5));
        else
            command = QString("%0 %1").arg(QString(SERVICE_MANAGER "stop_service")).arg(it.current()->text(5));
        printf("#%s#\n", command.ascii());
        system(command.ascii());
    }
}

void ServiceSetting::load()
{
    list->clear();
    QString line;
    QString text;
    char buf[512];
    FILE *fp = popen(SERVICE_MANAGER "get_service_list", "r");
    if (!fp)
        qDebug("Could not execute :%s\n", SERVICE_MANAGER "get_service_list");
    else
        while (fgets(buf, 510, fp)) {
            QStringList words = QStringList::split(QString(" "), QTextCodec::codecForName("gbk")->toUnicode(buf));
            QListViewItem *item = new QListViewItem(list);
            QString s[6];
            int i = 0;
            for (QStringList::Iterator it = words.begin(); it != words.end() && i != 6; ++it)
                s[i++] = *it;
            item->setText(0, s[0]);
            item->setText(1, s[2].stripWhiteSpace());
            item->setText(2, s[3].stripWhiteSpace());
            if ("0" != s[4].stripWhiteSpace()) {
                item->setText(3, gbk("已启动"));
                item->setText(4, "1");
            } else {
                item->setText(3, gbk("未启动"));
                item->setText(4, "0");
            }
            item->setText(5, s[1]);
            item->setText(6, s[5]);
        }
#ifndef __mips__
    if (fp)                             // vendor bug: also without a pipe
#endif
    pclose(fp);
    if (list->firstChild())
        list->setSelected(list->firstChild(), true);
}

bool ServiceSetting::eventFilter(QObject *, QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        int key = ((QKeyEvent *)e)->key();
        if (key == Key_Escape) {
            close();
            return true;
        } else if (key == Key_Enter) {
            QListViewItem *item = list->currentItem();
            if (item)
                slotProcItemSelected(item);
            return true;
        }
    }
    return false;
}

BottomZone::BottomZone(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    setFixedHeight(32);
    setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "pics/np1000/servicesetting/bg.png"));
    setBackgroundOrigin(ParentOrigin);
    okButton = new NMPushButton(gbk("确定"), this, 0, 0);
    okButton->setGeometry(202, 4, 53, 22);
    connect(okButton, SIGNAL(clicked()), this, SLOT(slotProcConfirmClicked()));
    cancelButton = new NMPushButton(gbk("取消"), this, 0, 0);
    cancelButton->setGeometry(262, 4, 53, 22);
    connect(cancelButton, SIGNAL(clicked()), this, SLOT(slotProcCancelClicked()));
}
