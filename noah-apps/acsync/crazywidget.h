// crazywidget.h: CrazyWidget, 会话疯狂说: a text is played sentence by sentence, read after, or acted with roles
#ifndef CRAZYWIDGET_H
#define CRAZYWIDGET_H

#include <nmqwidget.h>
#include <qmap.h>
#include <systhread.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

class QScrollBar;
class button3State;

class CrazyWidget : public NMQWidget, public CSysThread
{
    Q_OBJECT
public:
    CrazyWidget( QWidget *parent = 0 );
    ~CrazyWidget();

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
    void proAct();
    void proReRead();
    void proPriVolume();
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
    void setBnNOActer();
    int parseData();
    void quit();

#ifdef NOAH_HOST_RESIZE
    NoahStretch m_stretch;
#endif
    QString m_path;
    QScrollBar *m_scroll;               // a step is a sentence
    bool m_first;                       // the file is not loaded yet
    bool m_paused;
    QMap<int, button3State *> *m_buttons;
    void ( CrazyWidget::*m_titleButton[1] )();
    button3State *m_play;
    button3State *m_stop;
    button3State *m_read;
    button3State *m_act;
    button3State *m_reread;
    button3State *m_original;
    button3State *m_lang;
    button3State *m_font;
};

#endif
