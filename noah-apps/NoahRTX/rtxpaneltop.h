// The title above the friends and above the groups; its text flickers when there are messages
#ifndef RTXPANELTOP_H
#define RTXPANELTOP_H

#include <qtimer.h>

#include "nk2stylebutton.h"

class RTXPanelTop : public NK2StyleButton
{
    Q_OBJECT
public:
    RTXPanelTop(QString &text, QWidget *parent = 0, const char *name = 0);
    ~RTXPanelTop();

    bool isFlicking();

public slots:
    void startFlicker();
    void stopFlicker();
    void flicker();

private:
    QString m_title;
    QTimer *m_timer;
    int m_step;                 // -1: off, 0: text, 1: no text
};

#endif
