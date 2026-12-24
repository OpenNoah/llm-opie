// nmwaiter.h: NMWaiter, the "please wait" window: a moving picture or, without the file, a bar.
// The same class is in NEStudy, acsync and gameplatform.
#ifndef NMWAITER_H
#define NMWAITER_H

#include <qlabel.h>

class QTimer;

class NMWaiter : public QLabel
{
    Q_OBJECT
public:
    NMWaiter( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NMWaiter();

    void startWait();

public slots:
    void stopWait();

protected slots:
    void processOneStep();

protected:
    bool eventFilter( QObject *, QEvent * );
    void paintEvent( QPaintEvent * );

private:
    void drawBackground( QPainter & );

    QTimer *m_step;             // a step every 300 ms
    QTimer *m_limit;            // gives up after two minutes
    int m_pos;                  // 0 to 29
    bool m_reserved;            // ? set, never read
    int m_escapes;              // 13 times Escape stops the waiting
    bool m_bar;                 // no picture: draw the bar
};

#endif
