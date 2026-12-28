#ifndef NK2PIMRECPLAY_H
#define NK2PIMRECPLAY_H

#include "nmqdialog.h"

class QHBoxLayout;
class QLabel;
class QPushButton;
class QTimer;
class QVBoxLayout;
class NK2PlayThread;

/* Plays the recording of a diary page */
class NK2PimRecPlay : public NMQDialog
{
    Q_OBJECT
public:
    NK2PimRecPlay(QString &fileName, QWidget *parent = 0, const char *name = 0, bool modal = FALSE,
                  WFlags f = 0, bool hasTaskBar = FALSE);
    ~NK2PimRecPlay();

    int getState() const { return state; }

private slots:
    void timeoutDo();
    void toClose();

private:
    void initUI();

    QLabel *label;
    QPushButton *cancelBtn;
    QHBoxLayout *labelLayout;
    QHBoxLayout *btnLayout;
    QVBoxLayout *layout;
    NK2PlayThread *thread;
    QTimer *timer;
    int state;                  // 0 plays, 1 no player, 2 not a file it can play
};

#endif
