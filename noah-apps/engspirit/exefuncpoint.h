/*
 * exefuncpoint.h: ExeFuncPoint, which starts a word-practice session (a
 * WordQueue) for a scene of the map and deletes it when the session ends.
 * One static instance, returned by get_exehandle(). Vendor TU
 * 0x67a8e0..0x67b2c0, moc TU 0x6bebc0..0x6bf328.
 */
#ifndef EXEFUNCPOINT_H
#define EXEFUNCPOINT_H

#include <qobject.h>

class WordQueue;

/* size 44 */
class ExeFuncPoint : public QObject
{
    Q_OBJECT
public:
    /* id: the map function, 3..5 and 7..9 = word scenes 0..5 */
    void exe(int id);
    ~ExeFuncPoint();
    ExeFuncPoint();

public slots:
    void exeOver();

private slots:
    void recycleWordQueue();

signals:
    void done();

private:
    WordQueue *queue;           /* +0x24 the running session */
    WordQueue *old_queue;       /* +0x28 deleted by recycleWordQueue() */
};

ExeFuncPoint *get_exehandle();

#endif
