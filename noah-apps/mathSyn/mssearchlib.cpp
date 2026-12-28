#include "mssearchlib.h"
#include "msglobal.h"
#include "nk2searchfiledialog.h"
#include <qapplication.h>
#include <qcopchannel_qws.h>
#include <qfile.h>
#include <qlayout.h>
#include <qscrollview.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/config.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <iostream>

void MSSearchLib::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        m_bUseConfig = false;
        loadLibInfo();
        break;
    case 4:
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
        break;
    }
}

void MSSearchLib::cardMessage(const QCString &msg, const QByteArray &)
{
#ifdef NOAH_HOST_PORT           // the vendor leaves out every second message
    static bool changed = true;
#else
    static bool changed = false;
#endif
    if (msg == "sd_device_changed()") {
        if (changed) {
            if (isActiveWindow()) {
                m_bUseConfig = false;
                loadLibInfo();
            } else {
                m_bCardChanged = true;
            }
        }
#ifndef NOAH_HOST_PORT
        changed = !changed;
#endif
    }
}

void MSSearchLib::loadLibInfo()
{
    if (!((m_bReload || m_bUseConfig) && QFile::exists("/Settings/mathsynlib.conf"))) {
        QStringList paths;
        paths.append("/mnt/UsrDisk");
        paths.append("/mnt/mmc");
        m_files.clear();
        NK2SearchFileDialog *dlg = new NK2SearchFileDialog(this);
        connect(dlg, SIGNAL(oneFileHaveFound(const QString &)), this, SLOT(addFileName( const QString & )));
        dlg->start(paths, "*.syn");
        dlg->exec();
        dlg->hide();
        delete dlg;
        saveConfig();
        m_bUseConfig = true;
    } else {
        if (!m_bReload && m_bUseConfig) {
            loadConfig();
            if (m_files.count() == 0)
                return;
        }
    }
    QString name;
    QPixmap normal = getLocalImg("filebd");
    QPixmap click = getLocalImg("filebd_clk");
    m_buttons.clear();
    if (m_files.count() != 0) {
        for (QStringList::Iterator it = m_files.begin(); it != m_files.end(); ++it) {
            name = *it;
            int pos = name.findRev("/");
            if (pos >= 0) {
                name = name.mid(pos + 1, name.length() - pos - 5);
                QHBoxLayout *layout = new QHBoxLayout;
                NK2PushButton *button = new NK2PushButton(normal, click, click, m_pPage);
                connect(button, SIGNAL(clicked()), this, SLOT(onButtonClicked()));
                button->setButtonText(QTextCodec::codecForName("GBK")->toUnicode(name));
                m_buttons.append(button);
                layout->addStretch();
                layout->addWidget(button);
                layout->addStretch();
                m_pLayout->addLayout(layout);
            }
        }
        m_pPage->show();
        for (int i = 0; i < m_buttons.count(); i++)
            m_buttons.at(i)->show();
    } else {
        QString msg = tr("没有发现数据包,下载请访问:\nhttp://www.noahedu.com");
        showMSG(this, msg);
        m_bExit = true;
        close();
    }
    if (m_bFirst) {
        QCopChannel *channel = new QCopChannel("QPE/Card", this);
        connect(channel, SIGNAL(received(const QCString&,const QByteArray&)),
                this, SLOT(cardMessage(const QCString&,const QByteArray&)));
        m_bFirst = false;
    }
}

void MSSearchLib::onButtonClicked()
{
    m_strFile = "";
    NK2PushButton *button = (NK2PushButton *)sender();
#ifdef NOAH_HOST_PORT           // by its place: packages may have the same name
    const int index = m_buttons.findRef(button);
    if (index < 0 || index >= (int)m_files.count())
        return;
    const QString path = QTextCodec::codecForName("GBK")->toUnicode(m_files[index].latin1());
    if (QFile::exists(path)) {
        m_strFile = path;
        accept();
    } else {
        showMSG(this, QTextCodec::codecForName("GBK")->toUnicode("此资源包已不存在!!"));
        deleteFormConfig(m_files[index]);
        m_files.remove(m_files.at(index));
        m_buttons.take(index);  // its signal is still being sent; the page deletes it
        button->hide();
    }
    return;
#endif
    QString name = QTextCodec::codecForName("GBK")->fromUnicode(button->getButtonText());
    name = QString("/") + name + ".syn";
    QString file;
    if (m_files.count() != 0) {
        for (QStringList::Iterator it = m_files.begin(); it != m_files.end(); it++) {
            file = *it;
            if (file.contains(name) == 1) {
                if (QFile::exists(QTextCodec::codecForName("GBK")->toUnicode(file))) {
                    m_strFile = QTextCodec::codecForName("GBK")->toUnicode(file);
                    accept();
                } else {
                    showMSG(this, QTextCodec::codecForName("GBK")->toUnicode("此资源包已不存在!!"));
                    m_buttons.remove(button);
                    deleteFormConfig(file);
                }
            }
        }
    }
}

MSSearchLib::~MSSearchLib()
{
    m_buttons.clear();
}

void MSSearchLib::addFileName(const QString &file)
{
    QString name = QTextCodec::codecForName("GBK")->fromUnicode(file);
    m_files.append(name);
}

void MSSearchLib::saveConfig()
{
    Config config("/Settings/mathsynlib.conf", Config::File);
    config.setGroup("GroupMtb");
    config.clearGroup();
    int i = 0;
    for (QStringList::Iterator it = m_files.begin(); it != m_files.end(); ++it) {
        config.writeEntry(QString::number(i), *it);
        i++;
    }
    config.writeEntry("CountMtb", i);
#ifndef NOAH_NO_SYNC     // the device's flash
    sync();
    system("cat /proc/jz/ssfdc ");
#endif
}

void MSSearchLib::deleteFormConfig(QString file)
{
    Config config("/Settings/mathsynlib.conf", Config::File);
    config.setGroup("GroupMtb");
    QString name = "";
    int count = config.readEntry("CountMtb", "0").toInt();
    for (int i = 0; i < count; i++) {
        name = config.readEntry(QString::number(i), "");
        if (file == name) {
            config.removeEntry(QString::number(i));
            break;
        }
    }
}

QImage MSSearchLib::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QString name = "";
    if (button == 4) {
        name = getImageNameForSounder(down);
    } else if (button == 5) {
        name = down ? "reload_clk" : "reload";
    }
    return getLocalImg(name).convertToImage();
}

MSSearchLib::MSSearchLib(QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f)
{
    SetCustomButtons(2);
    m_bReload = false;
    initUI();
}

void MSSearchLib::initUI()
{
    m_bFirst = true;
    m_bUseConfig = true;
    m_bExit = false;
    m_bReserved = false;
    m_bCardChanged = false;
    m_strFile = "";
    m_buttons.setAutoDelete(true);
    setFixedSize(320, 240);
    QFont font(this->font());
    font.setPointSize(16);
    setFont(font);
    qApp->installEventFilter(this);
    setCaption(tr("选择年级:"));
    m_pView = new QScrollView(this, "m_pView");
    m_pView->viewport()->setBackgroundPixmap(getLocalImg("background"));
    m_pView->setFixedSize(320, 220);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pPage = new QWidget(m_pView->viewport());
    m_pView->addChild(m_pPage);
    m_pPage->setFixedWidth(320);
    m_pPage->setBackgroundPixmap(getLocalImg("background"));
    m_pLayout = new QVBoxLayout(m_pPage);
    QTimer::singleShot(50, this, SLOT(loadLibInfo()));
}

void MSSearchLib::loadConfig()
{
    m_files.clear();
    Config config("/Settings/mathsynlib.conf", Config::File);
    config.setGroup("GroupMtb");
    QString name = "";
    int count = config.readEntry("CountMtb", "0").toInt();
    for (int i = 0; i < count; i++) {
        name = config.readEntry(QString::number(i), "");
        if ("" != name)
            m_files.append(name);
    }
}

bool MSSearchLib::eventFilter(QObject *o, QEvent *e)
{
    if (!isHidden() && isActiveWindow()) {
        if (e->type() == QEvent::KeyPress) {
            switch (((QKeyEvent *)e)->key()) {
            case Key_Escape:
                if (isActiveWindow()) {
                    m_bExit = true;
                    close();
                    return true;
                }
                break;
            case Key_Enter:
                return true;
            }
        }
    }
    return QObject::eventFilter(o, e);
}

void MSSearchLib::paintEvent(QPaintEvent *e)
{
    if (m_bCardChanged && isVisible()) {
        m_bCardChanged = false;
        QTimer::singleShot(50, this, SLOT(loadLibInfo()));
    }
    NMQDialog::paintEvent(e);
}
