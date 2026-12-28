#ifndef MSLEARNINGGUIDANCE_H
#define MSLEARNINGGUIDANCE_H

#include "nmqdialog.h"
#include <qlist.h>
#include "nk2pushbutton.h"
#include <iostream>

class QWidget;

class MSLearningGuidance : public NMQDialog
{
    Q_OBJECT
public:
    MSLearningGuidance(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSLearningGuidance();
    void initUI();

public slots:
    void guidanceBtnClicked();

public:
    QList<NK2PushButton> m_buttons;
};

#endif
