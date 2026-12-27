// A message while the database of the favourites is created.

#ifndef CMSGFORCREATESENTENCE_H
#define CMSGFORCREATESENTENCE_H

#include <qdialog.h>
#include <qlabel.h>

class CMsgForCreateSentence : public QDialog
{
    Q_OBJECT
public:
    CMsgForCreateSentence(QWidget *parent = 0, const char *name = 0);
protected:
    void showEvent(QShowEvent *e);
    void timerEvent(QTimerEvent *e);
private:
    int     m_timer;
    QLabel *m_pLabel;
};

#endif // CMSGFORCREATESENTENCE_H
