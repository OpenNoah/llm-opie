// The list of friends: everybody whose card has arrived. Those who have left stay in it, hidden.
#ifndef RTXFRIENDPANEL_H
#define RTXFRIENDPANEL_H

#include <qdatetime.h>
#include <qimage.h>
#include <qlist.h>
#include <qtimer.h>
#include <qvaluelist.h>
#include <qwidget.h>

#include "noahrtx.h"

class NK2StyleButton;

class RTXFriendItem : public QWidget
{
    Q_OBJECT
public:
    RTXFriendItem(QWidget *parent = 0);
    ~RTXFriendItem();

    void setFriendInfo(UI_UserInfo &info);
    UI_UserInfo *friendInfo();
    void setActive(bool on);
    void setLastLive(QDateTime time);
    const QDateTime &lastLive() const { return m_lastLive; }
    void setLive(bool on)
    {
        m_live = on;
        emit SIG_ChangeState();
    }
    bool flickering();
    bool canVisible();
    void repaintAll();
    const QValueList<QString> &messages() const { return m_messages; }

public slots:
    void startFlicker();
    void stopFlicker();
    void flicker();
    void sendMessage(QString &text);
    void recvMessage(QString &text);
    virtual void setFocus();

signals:
    void clicked();
    void SIG_StopFlicker();
    void SIG_StartFlicker();
    void SIG_ChangeState();

protected:
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private:
    void init();
    void addMessage(QString &text);
    void drawContents(QPainter *p);

    UI_UserInfo *m_info;
    QImage *m_face;
    QString m_name;
    QTimer *m_timer;
    int m_step;                 // of the flicker, 0: off
    bool m_active;
    bool m_live;
    QValueList<QString> m_messages;
    QDateTime m_lastLive;
};

class RTXFriendPanel : public QWidget
{
    Q_OBJECT
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *) { preCalc(); updateItems(); }
#endif
public:
    RTXFriendPanel(QWidget *parent = 0, const char *name = 0);
    ~RTXFriendPanel();

    static RTXFriendPanel *Instance();

    void setItemHeight(int h);
    void addItem(RTXFriendItem *item);
    void removeItem(RTXFriendItem *item);
    void removeItem(int index);
    void updateItem(int index);
    void clear();
    RTXFriendItem *item(int index);
    RTXFriendItem *itemByID(int id);
    void setCurrentItem(int index);
    void clearCurrent() { m_current = 0; }
    void hideall();
    QList<RTXFriendItem> *items() { return &m_items; }

public slots:
    void procAddItem(UI_UserInfo &info);
    void procUpdate();
    void procRecvHeartMSG(unsigned long id);
    void procHeartCheck();

signals:
    void currentChanged(RTXFriendItem *);
    void clicked(RTXFriendItem *);
    void SIG_StopFlicker();
    void SIG_StartFlicker();

private slots:
    void procUpClicked();
    void procDownClicked();
    void procItemClicked();
    void procItemStopFlicker();

private:
    void init();
    void preCalc();
    void adjustFromIndex();
    void updateItems();

    int m_itemHeight;
    RTXFriendItem *m_current;
    QList<RTXFriendItem> m_items;
    bool m_scroll;              // the two buttons are shown
    NK2StyleButton *m_up;
    NK2StyleButton *m_down;
    int m_from;                 // first item shown
    int m_perPage;
    int m_visible;              // number of items that are not hidden
    QTimer *m_heartTimer;       // vendor: never started
};

#endif
