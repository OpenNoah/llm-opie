// The list of groups (会话组)
#ifndef RTXGROUPPANEL_H
#define RTXGROUPPANEL_H

#include <qimage.h>
#include <qlist.h>
#include <qtimer.h>
#include <qvaluelist.h>
#include <qwidget.h>

#include "noahrtx.h"

class NK2StyleButton;

class RTXGroupItem : public QWidget
{
    Q_OBJECT
public:
    RTXGroupItem(QWidget *parent = 0);
    ~RTXGroupItem();

    void setGroupInfo(RTXGroup &group);
    RTXGroup *groupInfo();
    void setActive(bool on);
    bool flickering();
    bool canVisible();
    void repaintAll();
    const QValueList<QString> &messages() const { return m_messages; }

public slots:
    void startFlicker();
    void stopFlicker();
    void flicker();
    void recvMessage(QString &text);
    virtual void setFocus();

signals:
    void clicked();
    void SIG_StopFlicker();
    void SIG_StartFlicker();

protected:
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private:
    void init();
    void drawContents(QPainter *p);

    RTXGroup *m_group;
    QImage *m_face;
    QString m_name;
    QTimer *m_timer;
    int m_step;                 // of the flicker, 0: off
    bool m_active;
    QValueList<QString> m_messages;
};

class RTXGroupPanel : public QWidget
{
    Q_OBJECT
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *) { preCalc(); updateItems(); }
#endif
public:
    RTXGroupPanel(QWidget *parent = 0, const char *name = 0);
    ~RTXGroupPanel();

    void setItemHeight(int h);
    void addItem(RTXGroupItem *item);
    void removeItem(RTXGroupItem *item);
    void removeItem(int index);
    void updateItem(int index);
    void clear();
    void hideall();
    RTXGroupItem *item(int index);
    RTXGroupItem *itemByID(UI_IdTag &id);
    void setCurrentItem(int index);
    void clearCurrent() { m_current = 0; }

public slots:
    void procAddItem(RTXGroup &group);

signals:
    void currentChanged(RTXGroupItem *);
    void clicked(RTXGroupItem *);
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
    RTXGroupItem *m_current;
    QList<RTXGroupItem> m_items;
    bool m_scroll;              // the two buttons are shown
    NK2StyleButton *m_up;
    NK2StyleButton *m_down;
    int m_from;                 // first item shown
    int m_perPage;
    int m_visible;
};

#endif
