// The window that is shown while a pack is searched for exercises, and the thread that searches (libtutorship.so).
#ifndef CTTSEARCHTHREAD_H
#define CTTSEARCHTHREAD_H

#include <iostream>

#include <qdialog.h>
#include <qlist.h>
#include <qstring.h>

#include "cstrubric.h"

class QLabel;

class CTTSearchThread : public QDialog
{
    Q_OBJECT
public:
    CTTSearchThread(QList<CRubricIndex> *l, QString &z, QString &k, int t, int n, QWidget *parent = 0, const char *name = 0);
    ~CTTSearchThread();

    void start();
    void stop();
    void search();

protected:
    void showEvent(QShowEvent *e);
    void timerEvent(QTimerEvent *e);
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    QLabel *label;              // 168
    int pollTimer;              // 172
    int pictureTimer;           // 176
    int unused;                 // 180
    QString keyword;            // 184
    QString zip;                // 188
    int type;                   // 192: '0': all, '1' to '5': by difficulty
    int count;                  // 196: how many questions are wanted
    QList<CRubricIndex> *list;  // 200

public:
    int status;                 // 204: of the search, 0: good
    int state;                  // 208: 1: runs, 2: done
};

#endif
