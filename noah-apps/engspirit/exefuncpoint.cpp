/*
 * exefuncpoint.cpp: ExeFuncPoint (vendor TU 0x67a8e0..0x67b2c0). Function
 * order follows the vendor's addresses. The static instance lives at .bss
 * 0x73b030 (its name is ours).
 */
#include <stdlib.h>
#include <time.h>
#include <qtimer.h>

#include "exefuncpoint.h"
#include "wordqueue.h"

static ExeFuncPoint exe_func_point;

void ExeFuncPoint::recycleWordQueue()
{
    if (old_queue != NULL) {
        delete old_queue;
        old_queue = NULL;
    }
}

ExeFuncPoint *get_exehandle()
{
    return &exe_func_point;
}

void ExeFuncPoint::exeOver()
{
    if (queue != NULL) {
        old_queue = queue;
        queue = NULL;
        QTimer::singleShot(0, this, SLOT(recycleWordQueue()));
    }
    emit done();
}

void ExeFuncPoint::exe(int id)
{
    if (queue != NULL) {
        queue->reShow();
    } else {
        int scene;
        switch (id) {
        case 3:
            scene = 0;
            break;
        case 4:
            scene = 1;
            break;
        case 5:
            scene = 2;
            break;
        case 7:
            scene = 3;
            break;
        case 8:
            scene = 4;
            break;
        case 9:
            scene = 5;
            break;
        default:
            return;
        }
        queue = new WordQueue;
        connect(queue, SIGNAL(back()), this, SLOT(exeOver()));
        queue->setScene(scene);
        queue->fill();
    }
}

ExeFuncPoint::~ExeFuncPoint()
{
    if (queue != NULL)
        delete queue;
}

ExeFuncPoint::ExeFuncPoint()
    : QObject(0, 0)
{
    queue = NULL;
    old_queue = NULL;
    srandom(time(0));
}
