// Recorder: plays the recorded steps again, with speech; the steps and their file.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <stdio.h>

#include <qapplication.h>
#include <qcanvas.h>
#include <qcheckbox.h>
#include <qcstring.h>
#include <qgfx_qws.h>
#include <qglist.h>
#include <qgroupbox.h>
#include <qlistbox.h>
#include <qmap.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qvaluelist.h>
#include <qwidgetstack.h>

#include "cdinputdialog.h"
#include "config.h"
#include "dmsaction.h"
#include "dmsbaseattribute.h"
#include "dmsbinarysolvefunctiondlg.h"
#include "dmscanvas.h"
#include "dmsdialog.h"
#include "dmsexpressiontext.h"
#include "dmsformulaimage.h"
#include "dmsfunctionconicdlg.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsguganfrm.h"
#include "dmshandle.h"
#include "dmshidenamedlg.h"
#include "dmsinput.h"
#include "dmsintegraldlg.h"
#include "dmssetratiodlg.h"
#include "dmsloadlib.h"
#include "dmsmovebtndlg.h"
#include "dmsmovedlg.h"
#include "dmsnewtonsolvefunctiondlg.h"
#include "dmsobjectlist.h"
#include "dmspopupmenu.h"
#include "dmspropertydlg.h"
#include "dmsrecord.h"
#include "dmssetnpdlg.h"
#include "dmssetsegmentlengthdlg.h"
#include "dmsskinbutton.h"
#include "mainwindow.h"
#include "translatedlg.h"
#include "windowdecorationinterface.h"
#include "dmshostinit.h"

// what the running step has already done, see execOperation
static bool s_speak = true;
static bool s_dialogShown;
static bool s_dialogFilled;
static bool s_actionShown;
static bool s_itemShown;
static bool s_buttonPressed;
static bool s_titleButtonPassed;
static DMSRecordItem *s_item;
static bool s_itemPending;

void DMSRecord::convertScreen(int &x, int &y)
{
    if (m_56 == gScreenFlag)
        return;
    if (gScreenFlag == 1) {
        if (m_56 == 0) {
            x += 80;
            y += 16;
        }
    } else if (gScreenFlag == 0) {
        if (m_56 == 1) {
            double dy = (double)(131 - y) / m_64;
            double dx = (double)(x - 224) / m_60;
            x = dmsInt(dx * DmsZoomX + DmsSysX);
            y = dmsInt(DmsSysY - dy * DmsZoomY);
            printf("------01-----\n");
        }
    }
}

void DMSRecord::stopTTS()
{
    if (DMSLoadLib::dmsTTS_GetCurrentState() == 1)
        DMSLoadLib::dmsTTS_PlayStop();
}

void DMSRecord::initTTS()
{
    DMSLoadLib::dmsTTS_Init((signed char *)"/opt/QtPalmtop/data/tts/Resource.dat");
}

void DMSRecordItem::setTtsText(QString str)
{
    m_20 = str;
}

void DMSRecord::playRecordContinue()
{
    m_40->start(1000);
}

void DMSRecord::pauseRecord()
{
    m_40->stop();
}

void DMSRecord::playRecord()
{
    if (!m_40) {
        m_40 = new QTimer();
        connect(m_40, SIGNAL(timeout()), this, SLOT(execOperation()));
    }
    m_44 = 0;
    m_48 = 0;
    m_52 = true;
    m_44 = m_36->count();
    initTTS();
    m_40->start(1000);
}

void DMSRecord::initRecord(bool update)
{
    m_36->clear();
    m_44 = 0;
    m_48 = 0;
    m_52 = false;
    m_53 = false;
    m_54 = true;
    m_56 = 0;
    m_60 = (int)DmsZoomX;
    m_64 = (int)DmsZoomY;
    if (update)
        onInitMain();
}

QString DMSRecordItem::getGlitterIndex(int index)
{
    if (index < 0 || index >= (int)m_32.size())
        return "";
    return m_32.at(index);
}

QString DMSRecordItem::getParameter(int index)
{
    if (index < (int)m_8.size())
        return m_8.at(index);
    return "";
}

void DMSRecordItem::save(QDataStream &s)
{
    s << 1;
    s << m_0;
    s << m_4;
    s << m_28;
    s << (int)m_8.size();
    for (int i = 0; i < (int)m_8.size(); i++)
        s << m_8.at(i);
    s << m_20;
    s << m_24;
    s << (int)m_32.size();
    for (int i = 0; i < (int)m_32.size(); i++)
        s << m_32.at(i);
    int size = m_44.size();
    s << size;
    if (size > 0)
        s << m_44;
}

void DMSRecord::save(QDataStream &s)
{
    s << 1;
    s << (int)m_36->count();
    for (int i = 0; i < (int)m_36->count(); i++)
        m_36->at(i)->save(s);
    s << gScreenFlag;
    s << DmsZoomX;
    s << DmsZoomY;
}

void DMSRecordItem::parseByteBuffer()
{
    if (m_0 != 8)
        return;
    QDataStream s(m_44, IO_ReadOnly);
    if ("Attribute" == m_4) {
        int count = 0;
        s >> count;
        for (int i = 0; i < count; i++) {
            int id;
            s >> id;
            if (id >= 0) {
                DMSBaseAttribute *attr = m_pDMSObjectList->find(id);
                if (attr) {
                    attr->loadBaseAttr(s);
                } else {
                    printf("------record loadBaseAttr error!!!----\n");
                    return;
                }
            }
        }
    } else if ("HideObjects" == m_4) {
        int count = 0;
        s >> count;
        for (int i = 0; i < count; i++) {
            int id;
            s >> id;
            if (id >= 0) {
                DMSBaseAttribute *attr = m_pDMSObjectList->find(id);
                if (attr) {
                    int hide = 0;
                    s >> hide;
                    attr->setDmsHideAndEnable(hide == 1);
                    s >> hide;
                    attr->setDmsHideName(hide == 1);
                } else {
                    printf("------record loadBaseAttr error!!!----\n");
                    return;
                }
            }
        }
    } else if ("HideObjectName" == m_4) {
        int count = 0;
        s >> count;
        for (int i = 0; i < count; i++) {
            int id;
            s >> id;
            if (id >= 0) {
                DMSBaseAttribute *attr = m_pDMSObjectList->find(id);
                if (attr) {
                    int hide = 0;
                    s >> hide;
                    attr->setDmsHideName(hide == 1);
                } else {
                    printf("------record loadBaseAttr error!!!----\n");
                    return;
                }
            }
        }
    }
}

DMSRecord::DMSRecord()
    : QObject()
{
    m_36 = new QList<DMSRecordItem>;
    m_36->setAutoDelete(true);
    m_40 = 0;
    m_44 = 0;
    m_48 = 0;
    m_52 = false;
    m_53 = false;
    m_54 = true;
    m_56 = 0;
}

void DMSRecordItem::createByteBuffer()
{
    if (m_0 != 8)
        return;
    QList<DMSBaseAttribute> *list = &DMSBaseAttribute::m_ItemIdList;
    QDataStream s(m_44, IO_WriteOnly);
    if ("Attribute" == m_4) {
        int count = list->count();
        s << count;
        for (int i = 0; i < count; i++) {
            DMSBaseAttribute *attr = DMSBaseAttribute::m_ItemIdList.at(i);
            int id = attr->m_76;
            if (id >= 0) {
                s << id;
                attr->saveBaseAttr(s);
            } else {
                s << id;
            }
        }
    } else if ("HideObjects" == m_4) {
        int count = list->count();
        s << count;
        for (int i = 0; i < count; i++) {
            DMSBaseAttribute *attr = DMSBaseAttribute::m_ItemIdList.at(i);
            int id = attr->m_76;
            if (id >= 0) {
                s << id;
                s << (attr->m_117 > 0);
                s << (attr->m_116 > 0);
            } else {
                s << id;
            }
        }
    } else if ("HideObjectName" == m_4) {
        int count = list->count();
        s << count;
        for (int i = 0; i < count; i++) {
            DMSBaseAttribute *attr = DMSBaseAttribute::m_ItemIdList.at(i);
            int id = attr->m_76;
            if (id >= 0) {
                s << id;
                s << (attr->m_116 > 0);
            } else {
                s << id;
            }
        }
    }
}

void DMSRecord::hideAllPopupMenu()
{
    QMap<QString, DMSPopupMenu *>::Iterator it;
    for (it = m_68.begin(); it != m_68.end(); it++)
        it.data()->hide();
}

void DMSRecord::stopRecord()
{
    hideAllPopupMenu();
    m_40->stop();
    m_53 = true;
    m_44 = 0;
    m_48 = 0;
    m_52 = false;
    iRecordFlag = 2;
    playRecordEnded();
}

void DMSRecord::addToolBar(QString name, DmsSkinButton *button)
{
    m_72.insert(name, button);
}

void DMSRecord::addMenuItem(QString name, DMSAction *action)
{
    m_76.insert(name, action);
}

void DMSRecord::addMenuBar(QString name, DMSPopupMenu *menu)
{
    m_68.insert(name, menu);
}

DMSBaseAttribute *DMSRecordItem::getObjectFromName(QString name)
{
    QListIterator<DMSBaseAttribute> it(DMSBaseAttribute::m_ItemIdList);
    it.toFirst();
    DMSBaseAttribute *attr = it.current();
    while (attr) {
        if (attr->dmsName() == name)
            break;
        ++it;
        attr = it.current();
    }
    return attr;
}

void DMSRecordItem::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version < 0)
        return;
    s >> m_0;
    s >> m_4;
    s >> m_28;
    int count = 0;
    {
        QString str;
        s >> count;
        for (int i = 0; i < count; i++) {
            s >> str;
            m_8.push_back(str);
        }
        s >> m_20;
        s >> m_24;
        if (m_24 < 1000)
            m_24 = 1000;
        if ("MouseMoveEvent" == m_4)
            m_24 = 50;
        else if ("MousePressEvent" == m_4)
            m_24 = 50;
        s >> count;
        for (int i = 0; i < count; i++) {
            s >> str;
            m_32.push_back(str);
        }
    }
    if (version > 0) {
        count = 0;
        s >> count;
        if (count > 0)
            s >> m_44;
    }
}

QString DMSRecordItem::parseGlitterName()
{
    QString text = m_28;
    if ("" == m_28)
        return "";
    QString name("");
    int start = 0;
    int pos = text.find(";");
    while (pos >= 0) {
        name = text.mid(start, pos - start);
        if (!getObjectFromName(name))
            return name;
        m_32.push_back(name);
        start = pos + 1;
        pos = text.find(";", start);
    }
    name = text.mid(start);
    if (!getObjectFromName(name))
        return name;
    m_32.push_back(name);
    return "";
}

void DMSRecordItem::autoCreateTtsText()
{
    switch (m_0) {
    case 0:
        if ("undo" == m_4)
            m_20 = QObject::tr("点击 撤销 功能");
        else if ("EditOpt" == m_4)
            m_20 = QObject::tr("点击 编辑 功能");
        break;
    case 2: {
        QString name = (*m_pMainWin->getMenuString())[m_4];
        m_20 = QObject::tr("点击 ") + name + QObject::tr(" 按钮,弹出菜单");
        break;
    }
    case 3: {
        QString name = (*m_pMainWin->getMenuString())[m_4];
        m_20 = QObject::tr("选中 ") + name + QObject::tr(",弹出下级菜单");
        break;
    }
    case 4: {
        QString name = (*m_pMainWin->getMenuString())[m_4];
        m_20 = QObject::tr("点击菜单项 ") + name + QObject::tr(", 开始作图");
        break;
    }
    case 8:
        if ("Attribute" == m_4)
            m_20 = QObject::tr("设置对象属性");
        break;
    }
}

void DMSRecord::addNewOperObj(DMSRecordItem *recordItem)
{
    if (iRecordFlag == 1) {
        m_54 = true;
        m_36->append(recordItem);
        recordItem->autoCreateTtsText();
    }
}

void DMSRecord::addCurrOperObj(DMSRecordItem *recordItem)
{
    if (iRecordFlag == 1 && m_36 && m_54) {
        m_36->append(recordItem);
        recordItem->autoCreateTtsText();
    }
}

void DMSRecord::vioceTTS(QString str)
{
    str = QTextCodec::codecForName("GBK")->fromUnicode(str);
    tagPlayMode mode = { 0 };
    Config config("/Settting/tts.conf");
    config.setGroup("config");
    mode.volume = config.readNumEntry("Volume", 0);
    mode.speed = config.readNumEntry("VoiceSpeed", 0);
    mode.tone = config.readNumEntry("VoiceTone", 0);
    mode.language = config.readNumEntry("Language", 1);
    mode.role = config.readNumEntry("Role", 19);
    DMSLoadLib::dmsTTS_PlaySoundAdd(&mode, (const signed char *)str.latin1());
}

int DMSRecord::findIdinMenuBar(DMSPopupMenu *menu, QString text)
{
    for (int i = 0;; i++) {
        int id = menu->idAt(i);
        if (id == -1)
            return id;
        if (menu->text(id) == text)
            return i;
    }
}

DMSRecordItem::DMSRecordItem()
{
    m_0 = -1;
    m_4 = "";
    m_8.clear();
    m_20 = "";
    m_24 = 1000;
    m_28 = "";
    m_44.resize(0);
}

void DMSRecord::load(QDataStream &s)
{
    int version;
    s >> version;
    initRecord(false);
    if (version < 0)
        return;
    int count = -1;
    s >> count;
    for (int i = 0; i < count; i++) {
        DMSRecordItem *item = new DMSRecordItem();
        item->load(s);
        m_36->append(item);
    }
    if (version > 0) {
        s >> m_56;
        // the vendor reads ints here, save() writes two doubles
#ifdef NOAH_HOST_PORT
        double x = 0, y = 0;
        s >> x;
        s >> y;
        if (x >= 1 && x < 1e6 && y >= 1 && y < 1e6) {
            m_60 = (int)x;
            m_64 = (int)y;
        }
#else
        s >> m_60;
        s >> m_64;
#endif
    }
}

DMSRecordItem::DMSRecordItem(int type, QString name)
{
    m_0 = type;
    m_4 = name;
    m_8.clear();
    m_32.clear();
    m_20 = "";
    m_24 = 1000;
    m_28 = "";
    m_44.resize(0);
}

void DMSRecord::addEventOperObj(QEvent *e)
{
    if (iRecordFlag != 1)
        return;
    QMouseEvent *mouse = (QMouseEvent *)e;
    DMSRecordItem *item = new DMSRecordItem(7, "QMouseEvent");
    item->m_8.push_back(QString::number(mouse->x()));
    item->m_8.push_back(QString::number(mouse->y()));
    item->m_8.push_back(QString::number(mouse->globalX()));
    item->m_8.push_back(QString::number(mouse->globalY()));
    item->m_8.push_back(QString::number((int)mouse->button()));
    item->m_8.push_back(QString::number((int)mouse->state()));
    item->m_8.push_back(QString::number((int)mouse->type()));
    addCurrOperObj(item);
}

void DMSRecord::addNewOperObj(int type, QString name)
{
    if (iRecordFlag == 1)
        addNewOperObj(new DMSRecordItem(type, name));
}

void DMSRecord::addCurrOperObj(int type, QString name, int x, int y)
{
    if (iRecordFlag == 1 && m_54) {
        DMSRecordItem *item = new DMSRecordItem(type, name);
        item->m_8.push_back(QString::number(x));
        item->m_8.push_back(QString::number(y));
        if ("MouseMoveEvent" == name)
            item->m_24 = 50;
        else if ("MousePressEvent" == name)
            item->m_24 = 50;
        addCurrOperObj(item);
    }
}

void DMSRecord::addCurrOperObj(int type, QString name)
{
    if (iRecordFlag != 1)
        return;
    if ("images" == name || "Transform" == name || "InequalArea" == name) {
        m_54 = false;
        return;
    }
    addCurrOperObj(new DMSRecordItem(type, name));
}

void DMSRecord::execOperation()
{
    if (DMSLoadLib::dmsTTS_GetCurrentState() == 1)
        return;
    if (s_itemPending && s_item) {
        s_itemPending = false;
        m_40->start(s_item->m_24);
        return;
    }
    m_48++;
    if (m_48 > m_44) {
        stopRecord();
        QWidget *widget = QApplication::activeModalWidget();
        if (widget)
            widget->close();
        return;
    }
    for (int i = 0; i < (int)m_36->count(); i++) {
        if (i + 1 == m_48) {
        int kind = m_36->at(i)->m_0;
        QString name = m_36->at(i)->name();
        int pos = name.find("root");
        if (pos == 0) {
            QWidget *widget = QApplication::activeModalWidget();
            if (widget)
                widget->close();
        }
        switch (kind) {
        case 0:
            if ("undo" == name) {
                if (!s_titleButtonPassed) {
                    s_titleButtonPassed = true;
                    m_48--;
                } else {
                    s_titleButtonPassed = false;
                    if (m_pMainWin)
                        m_pMainWin->ButtonClicked(WindowDecorationInterface::ExtraB);
                    s_speak = false;
                }
            } else if ("editbar" == name) {
                if (!s_titleButtonPassed) {
                    s_titleButtonPassed = true;
                    m_48--;
                } else {
                    s_titleButtonPassed = false;
                    if (m_pMainWin) {
                        m_pMainWin->ButtonClicked(WindowDecorationInterface::ExtraF);
                        DMSPopupMenu *menu = 0;
                        if (m_68.contains("EditOpt")) {
                            menu = m_68["EditOpt"];
                            menu->PopupMe();
                        }
                        if (i + 1 < (int)m_36->count()) {
                            QString next = m_36->at(i + 1)->name();
                            if ("Attribute" == next)
                                menu->setActiveItem(2);
                        }
                    }
                    s_speak = false;
                }
            }
            break;
        case 1:
            hideAllPopupMenu();
            break;
        case 2: {
            DmsSkinButton *button = 0;
            if (m_72.contains(name))
                button = m_72[name];
            if (!s_buttonPressed)
                hideAllPopupMenu();
            if (button) {
                if (!s_buttonPressed) {
                    QMouseEvent event(QEvent::MouseButtonPress, QPoint(0, 0), QPoint(0, 0), Qt::LeftButton, 0);
                    qApp->notify(button, &event);
                    m_48--;
                    s_buttonPressed = !s_buttonPressed;
                } else {
                    QMouseEvent event(QEvent::MouseButtonRelease, QPoint(0, 0), QPoint(0, 0), Qt::LeftButton, 0);
                    qApp->notify(button, &event);
                    if (m_68.contains(name)) {
                        DMSPopupMenu *menu = m_68[name];
                        if (menu) {
                            menu->PopupMe();
                            if (i + 1 < (int)m_36->count()) {
                                int type = m_36->at(i + 1)->m_0;
                                QString next = m_36->at(i + 1)->name();
                                QString text;
                                if (type == 4) {
                                    if (m_76.contains(next))
                                        text = m_76[next]->menuText();
                                } else if (type == 3) {
                                    if (m_68.contains(next))
                                        text = m_68[next]->menuText();
                                }
                                int id = findIdinMenuBar(menu, text);
                                if (id != -1)
                                    menu->setActiveItem(id);
                            }
                        }
                    }
                    s_buttonPressed = !s_buttonPressed;
                    s_speak = false;
                }
            }
            break;
        }
        case 3: {
            if (i > 0) {
                int type = m_36->at(i - 1)->m_0;
                QString last = m_36->at(i - 1)->name();
                if (type == 3) {
                    if (m_68.contains(last)) {
                        DMSPopupMenu *menu = m_68[last];
                        if (menu)
                            menu->hide();
                    }
                }
            }
            if (m_68.contains(name)) {
                DMSPopupMenu *menu = m_68[name];
                menu->PopupMe();
                if (i + 1 < (int)m_36->count()) {
                    int type = m_36->at(i + 1)->m_0;
                    QString next = m_36->at(i + 1)->name();
                    QString text;
                    if (type == 4) {
                        if (m_76.contains(next))
                            text = m_76[next]->menuText();
                    } else if (type == 3) {
                        if (m_68.contains(next))
                            text = m_68[next]->menuText();
                    }
                    int id = findIdinMenuBar(menu, text);
                    if (id == -1) {
                        for (int j = i - 1; j >= 0; j--) {
                            type = m_36->at(j)->m_0;
                            next = m_36->at(j)->name();
                            if (type == 2) {
                                if (m_68.contains(next)) {
                                    menu = m_68[next];
                                    id = findIdinMenuBar(menu, text);
                                    if (id != -1) {
                                        if (!s_itemShown) {
                                            QMouseEvent event(QEvent::MouseMove, QPoint(0, 0), QPoint(0, 0), Qt::LeftButton, 0);
                                            qApp->notify(menu, &event);
                                            m_48--;
                                            s_itemShown = !s_itemShown;
                                        } else {
                                            menu->setActiveItem(id);
                                            s_itemShown = !s_itemShown;
                                            s_speak = false;
                                        }
                                        break;
                                    }
                                }
                                qDebug("-------00000000-------");
                                break;
                            }
                        }
                    } else {
                        if (!s_itemShown) {
                            QMouseEvent event(QEvent::MouseMove, QPoint(0, 0), QPoint(0, 0), Qt::LeftButton, 0);
                            qApp->notify(menu, &event);
                            m_48--;
                            s_itemShown = !s_itemShown;
                        } else {
                            menu->setActiveItem(id);
                            s_itemShown = !s_itemShown;
                            s_speak = false;
                        }
                    }
                }
            }
            break;
        }
        case 4:
            if (m_76.contains(name)) {
                DMSAction *action = m_76[name];
                if (!s_actionShown) {
                    m_48--;
                    s_actionShown = true;
                    action->setOn(true);
                    s_speak = true;
                } else {
                    hideAllPopupMenu();
                    s_actionShown = !s_actionShown;
                    action->activate();
                    s_speak = false;
                }
            }
            break;
        case 5: {
            int x = m_36->at(i)->getParameter(0).toInt();
            int y = m_36->at(i)->getParameter(1).toInt();
            if (name == "MousePressEvent")
                m_phandle->DmsMousePressEvent(QPoint(x, y));
            else if (name == "MouseMoveEvent")
                m_phandle->DmsMouseMoveEvent(QPoint(x, y));
            else if (name == "MouseReleaseEvent")
                m_phandle->DmsMouseReleaseEvent(QPoint(x, y));
            break;
        }
        case 6: {
            QWidget *widget = QApplication::activeModalWidget();
            if (!widget)
                return;
            if ("DMSDialog" == name) {
                if (widget->inherits("DMSDialog")) {
                    DMSDialog *dialog = (DMSDialog *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("CoordPoint" == type || "Parameter" == type) {
                        if (!s_dialogFilled) {
                            QString x = m_36->at(i)->getParameter(1);
                            QString y = m_36->at(i)->getParameter(2);
                            dialog->m_220->setText(QTextCodec::codecForName("GBK")->toUnicode(x.latin1()));
                            dialog->m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(y.latin1()));
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->enterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    } else if ("FuncionGf" == type) {
                        if (!s_dialogFilled) {
                            QString function = m_36->at(i)->getParameter(1);
                            int left = m_36->at(i)->getParameter(2).toInt();
                            int right = m_36->at(i)->getParameter(3).toInt();
                            double min = m_36->at(i)->getParameter(4).toDouble();
                            double max = m_36->at(i)->getParameter(5).toDouble();
                            dialog->m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(function.latin1()));
                            dialog->setLeftSegment(left == 1);
                            dialog->setRightSegment(right == 1);
                            dialog->setLeftValue(min);
                            dialog->setRightValue(max);
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->enterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    } else if ("LengthLine" == type || "TwoPointConstAngle" == type || "ContrailCircle" == type
                               || "RatioPoint" == type || "MidAndTopElliplse" == type
                               || "FocusLenghtHyperbola" == type || "CalculateExp" == type) {
                        if (!s_dialogFilled) {
                            QString text = m_36->at(i)->getParameter(1);
                            dialog->m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(text.latin1()));
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->enterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("DMSBinarySolveFunctionDlg" == name) {
                if (widget->inherits("DMSBinarySolveFunctionDlg")) {
                    DMSBinarySolveFunctionDlg *dialog = (DMSBinarySolveFunctionDlg *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("BinarySolveFunction" == type) {
                        if (!s_dialogFilled) {
                            QString function = m_36->at(i)->getParameter(1);
                            QString left = m_36->at(i)->getParameter(2);
                            QString right = m_36->at(i)->getParameter(3);
                            double value = m_36->at(i)->getParameter(4).toDouble();
                            dialog->setFunction(function);
                            dialog->ShowParaValue(left, right, value);
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->enterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("DMSNewtonSolveFunctionDlg" == name) {
                if (widget->inherits("DMSNewtonSolveFunctionDlg")) {
                    DMSNewtonSolveFunctionDlg *dialog = (DMSNewtonSolveFunctionDlg *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("NewtonSolveFunction" == type) {
                        if (!s_dialogFilled) {
                            QString function = m_36->at(i)->getParameter(1);
                            QString left = m_36->at(i)->getParameter(2);
                            QString right = m_36->at(i)->getParameter(3);
                            double value = m_36->at(i)->getParameter(4).toDouble();
                            dialog->setFunction(function);
                            dialog->ShowParaValue(left, right, value);
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->enterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("DMSIntegralDlg" == name) {
                if (widget->inherits("DMSIntegralDlg")) {
                    DMSIntegralDlg *dialog = (DMSIntegralDlg *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("Integral" == type) {
                        if (!s_dialogFilled) {
                            QString function = m_36->at(i)->getParameter(1);
                            QString left = m_36->at(i)->getParameter(2);
                            QString right = m_36->at(i)->getParameter(3);
                            QString precision = m_36->at(i)->getParameter(4);
                            dialog->setFunction(function);
                            dialog->setLowerLimit(left);
                            dialog->setUpperLimit(right);
                            dialog->setPrecision(precision);
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->enterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("DMSSetSegmentLengthDlg" == name) {
                if (widget->inherits("DMSSetSegmentLengthDlg")) {
                    DMSSetSegmentLengthDlg *dialog = (DMSSetSegmentLengthDlg *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("AngleNBisector" == type) {
                        if (!s_dialogFilled) {
                            double value = m_36->at(i)->getParameter(1).toDouble();
                            dialog->setLineEditDefault(value);
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->enterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("DMSFunctionConicDlg" == name) {
                if (widget->inherits("DMSFunctionConicDlg")) {
                    DMSFunctionConicDlg *dialog = (DMSFunctionConicDlg *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("FunctionConic" == type) {
                        if (!s_dialogFilled) {
                            QString function = m_36->at(i)->getParameter(1);
                            dialog->setFunction(function);
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->enterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("DMSSetNPDlg" == name) {
                if (widget->inherits("DMSSetNPDlg")) {
                    DMSSetNPDlg *dialog = (DMSSetNPDlg *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("NPolygon" == type || "PluralNRoot" == type) {
                        if (!s_dialogFilled) {
                            QString text = m_36->at(i)->getParameter(1);
                            dialog->setNumberText(text);
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->enterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("DMSInput" == name) {
                if (widget->inherits("DMSInput")) {
                    DMSInput *dialog = (DMSInput *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("NDiamond" == type || "Trapezoid" == type || "Rectangle" == type) {
                        if (!s_dialogFilled) {
                            QString text = m_36->at(i)->getParameter(1);
                            dialog->setInputText(text);
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->Submit();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("TranslateDlg" == name) {
                if (widget->inherits("TranslateDlg")) {
                    TranslateDlg *dialog = (TranslateDlg *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("Translate" == type) {
                        if (!s_dialogFilled) {
                            int flag = m_36->at(i)->getParameter(1).toInt();
                            QString x = m_36->at(i)->getParameter(2);
                            QString y = m_36->at(i)->getParameter(3);
                            dialog->setChecked(flag == 1);
                            dialog->setValueText(x);
                            dialog->setValueName(y);
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->Apply();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("DMSMoveDlg" == name) {
                if (widget->inherits("DMSMoveDlg")) {
                    DMSMoveDlg *dialog = (DMSMoveDlg *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("MoveOffset" == type) {
                        if (!s_dialogFilled) {
                            int flag = m_36->at(i)->getParameter(1).toInt();
                            QString x = m_36->at(i)->getParameter(2);
                            QString y = m_36->at(i)->getParameter(3);
                            dialog->m_228->setChecked(flag == 1);
                            dialog->m_216->setText(QString(x));
                            dialog->m_224->setText(QString(y));
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->enterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("DMSGuganSetDlg" == name) {
                if (widget->inherits("DMSGuganSetDlg")) {
                    DMSGuganSetDlg *dialog = (DMSGuganSetDlg *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("CircleGugan" == type) {
                        if (!s_dialogFilled) {
                            QString unused = m_36->at(i)->getParameter(1);
                            double min = m_36->at(i)->getParameter(1).toDouble();
                            double max = m_36->at(i)->getParameter(2).toDouble();
                            double step = m_36->at(i)->getParameter(3).toDouble();
                            double value = m_36->at(i)->getParameter(4).toDouble();
                            int move = m_36->at(i)->getParameter(5).toInt();
                            int size = m_36->at(i)->getParameter(6).toInt();
                            dialog->setMoveIndex(move);
                            dialog->setSizeIndex(size);
                            dialog->setMinIndex(min);
                            dialog->setMaxIndex(max);
                            dialog->setStepIndex(step);
                            dialog->setCurValIndex(value);
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->enterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("CDInputDialog" == name) {
                if (widget->inherits("CDInputDialog")) {
                    CDInputDialog *dialog = (CDInputDialog *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("HelpCommitText" == type || "InsertText" == type) {
                        if (!s_dialogFilled) {
                            QString text = m_36->at(i)->getParameter(1);
                            dialog->setInputText(text);
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->EnterBtnClicked();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            } else if ("DMSMoveBtnDlg" == name) {
                if (widget->inherits("DMSMoveBtnDlg")) {
                    DMSMoveBtnDlg *dialog = (DMSMoveBtnDlg *)widget;
                    QString type = m_36->at(i)->getParameter(0);
                    if ("MoveButton" == type) {
                        if (!s_dialogFilled) {
                            int speed = m_36->at(i)->getParameter(1).toInt();
                            dialog->setMoveSpeed(speed);
                            int count = m_36->at(i)->getParameter(2).toInt();
                            for (int j = 0; j < count; j++) {
                                int index = m_36->at(i)->getParameter(j + 3).toInt();
                                dialog->addSelect(index);
                            }
                            m_48--;
                            s_dialogFilled = !s_dialogFilled;
                        } else {
                            dialog->clickEnterBtn();
                            s_dialogFilled = !s_dialogFilled;
                            s_speak = false;
                        }
                    }
                }
            }
            break;
        }
        case 7:
            if ("QMouseEvent" == name) {
                int x = m_36->at(i)->getParameter(0).toInt();
                int y = m_36->at(i)->getParameter(1).toInt();
                int globalX = m_36->at(i)->getParameter(2).toInt();
                int globalY = m_36->at(i)->getParameter(3).toInt();
                int button = m_36->at(i)->getParameter(4).toInt();
                int state = m_36->at(i)->getParameter(5).toInt();
                int type = m_36->at(i)->getParameter(6).toInt();
                QMouseEvent event((QEvent::Type)type, QPoint(x, y), QPoint(globalX, globalY), button, state);
                qApp->notify(m_pMainWin, &event);
            }
            break;
        case 8: {
            QWidget *widget = QApplication::activeModalWidget();
            if ("Attribute" == name) {
                if (widget->inherits("DMSPropertyDlg")) {
                    if (!s_dialogShown) {
                        s_dialogShown = true;
                        m_48--;
                    } else {
                        ((DMSPropertyDlg *)widget)->enterBtnClicked();
                        m_36->at(i)->parseByteBuffer();
                        s_dialogShown = !s_dialogShown;
                        s_speak = false;
                    }
                }
            } else if ("HideObjects" == name || "HideObjectName" == name) {
                if (!s_dialogShown) {
                    s_dialogShown = true;
                    m_48--;
                    if (widget->inherits("DMSHideNameDlg"))
                        ((DMSHideNameDlg *)widget)->enterBtnClicked();
                } else {
                    m_36->at(i)->parseByteBuffer();
                    if (m_pCanvas)
                        m_pCanvas->update();
                    s_dialogShown = !s_dialogShown;
                    s_speak = false;
                }
            }
            break;
        }
        }
        if (s_speak) {
            QString tts = m_36->at(i)->ttsText();
            if (tts.length() != 0)
                vioceTTS(tts);
            QString object("");
            for (int j = 0; j < (int)m_36->at(i)->m_32.size(); j++) {
                object = m_36->at(i)->getGlitterIndex(j);
                if ("" != object) {
                    DMSBaseAttribute *attr = DMSRecordItem::getObjectFromName(object);
                    if (attr)
                        attr->AnimateFocus(10, 200);
                }
            }
        } else {
            s_speak = true;
        }
        m_40->start(50);
        s_itemPending = true;
        s_item = m_36->at(i);
        return;
        }
    }
}

DMSRecord::~DMSRecord()
{
    if (m_36) {
        m_36->clear();
        delete m_36;
        m_36 = 0;
    }
    if (m_40) {
        delete m_40;
        m_40 = 0;
    }
}
