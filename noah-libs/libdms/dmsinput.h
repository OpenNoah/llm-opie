#ifndef DMSINPUT_H
#define DMSINPUT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qstring.h>

class QKeyEvent;
class QLineEdit;
class QPushButton;
class QWidget;

class DMSInput : public NMQDialog
{
    Q_OBJECT
public:
    DMSInput(QString, QString, QWidget *parent = 0);
    virtual ~DMSInput();
    virtual void keyPressEvent(QKeyEvent *);
    QString text();

    static QString result;    // 4 bytes

public slots:
    void Submit();

public:
    QLineEdit *             m_212;
    QPushButton *           m_216;
};

#endif
