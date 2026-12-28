#ifndef MSMULTDOCBUTTON_H
#define MSMULTDOCBUTTON_H

#include "msfontbutton.h"
#include <qstring.h>
#include <iostream>

class NMQDialog;
class QTimerEvent;
class QWidget;

class MSMultDocButton : public MSFontButton
{
    Q_OBJECT
public:
    MSMultDocButton(QString, QString, QWidget *parent = 0, const char *name = 0);
    ~MSMultDocButton();
    void LinkCommand(QString);
    virtual void timerEvent(QTimerEvent *);

public slots:
    void onclick();
    void playDMS(const char *);
    void playSWF(const char *);
    void playNEPlayer(const char *);

signals:
    void clicked();
    void destroyed();

public:
    QString m_strCommand;
    NMQDialog *m_pWait;
};

#endif
