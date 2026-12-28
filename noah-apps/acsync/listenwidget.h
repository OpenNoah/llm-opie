// listenwidget.h: ListenWidget, 听力: a text is heard sentence by sentence, read after, or a part of it repeated
#ifndef LISTENWIDGET_H
#define LISTENWIDGET_H

#include <nmqwidget.h>
#include <qmap.h>
#include <systhread.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

class QScrollBar;
class button3State;

class ListenWidget : public NMQWidget, public CSysThread
{
    Q_OBJECT
public:
    ListenWidget( QWidget *parent = 0 );
    ~ListenWidget();

    virtual void run();
    virtual void SuspendThread();
    virtual void ResumeThread();
    virtual void wait( unsigned long );
    virtual void start();
    virtual void stop();

    virtual void ButtonClicked( WindowDecorationInterface::Button );
    virtual QString GetButtonImageSrc( WindowDecorationInterface::Button, int state ) const;
    virtual QString GetButtonTip( WindowDecorationInterface::Button );
    virtual QImage GetButtonImage( WindowDecorationInterface::Button, int state ) const;

    void setCurFilePath( QString path );

signals:
    void lostFoucs();

public slots:
    void procPlayOrPause();
    void procPlay();
    void proPause();
    void proStop();
    void proRead();
    void proMRead();
    void proAandB();
    void proOrder();
    void proFont();
    void proLang();
    void mainProc();
    void nextPage();
    void prevPage();
    void SetPage();

protected:
    bool event( QEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void keyPressEvent( QKeyEvent * );
    void paintEvent( QPaintEvent * );
    void closeEvent( QCloseEvent * );
    void customEvent( QCustomEvent * );
#ifdef NOAH_HOST_RESIZE
    void resizeEvent( QResizeEvent * );
#endif

private:
    void ChangeVolume();
    void setEnabled( button3State *button, bool on );
    void setBnState( int state );
    int parseData();
    void quit();

#ifdef NOAH_HOST_RESIZE
    NoahStretch m_stretch;
#endif
    QString m_path;
    QScrollBar *m_scroll;               // a step is a sentence
    void ( ListenWidget::*m_titleButton[1] )();
    bool m_first;                       // the file is not loaded yet
    QMap<int, button3State *> *m_buttons;
    bool m_paused;
    button3State *m_play;
    button3State *m_stop;
    button3State *m_read;
    button3State *m_repeat;
    button3State *m_ab;
    button3State *m_order;
    button3State *m_lang;
    button3State *m_font;
};

#endif
