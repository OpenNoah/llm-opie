/*
 * kswaiting.h: KSWaiting, the "searching, please wait" picture (172 bytes).
 */
#ifndef KSWAITING_H
#define KSWAITING_H

#include <qdialog.h>

class QLabel;

class KSWaiting : public QDialog
{
    Q_OBJECT
public:
    KSWaiting(QWidget *parent = 0, const char *name = 0);

private:
    QLabel *m_label;                /* +0xa8 */
};

#endif
