// MLWaiting: the small "please wait" window with a moving picture.

#ifndef MLWAITING_H
#define MLWAITING_H

#include <qdialog.h>

class QLabel;

class MLWaiting : public QDialog
{
    Q_OBJECT
public:
    MLWaiting(QWidget *parent = 0, const char *name = 0);

private:
    QLabel *m_label;
};

#endif
