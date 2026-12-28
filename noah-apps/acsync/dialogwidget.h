// dialogwidget.h: DialogWidget, 情景会话: dialogues in six languages, with the sounds in the same file
#ifndef DIALOGWIDGET_H
#define DIALOGWIDGET_H

#include <nmqwidget.h>
#include <qmap.h>
#include <systhread.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

class QScrollBar;
class button3State;

class DialogWidget : public NMQWidget, public CSysThread
{
    Q_OBJECT
public:
    DialogWidget( QWidget *parent = 0 );
    ~DialogWidget();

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
    void proOrder();
    void proLang();
    void mainProc();
    void nextPage();
    void prevPage();
    void SetPage();

protected:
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
    void parseData();
    void quit();

#ifdef NOAH_HOST_RESIZE
    NoahStretch m_stretch;
#endif
    QString m_path;
    QScrollBar *m_scroll;               // a step is a sentence
    void ( DialogWidget::*m_titleButton[1] )();
    bool m_first;                       // the file is not loaded yet
    QMap<int, button3State *> *m_buttons;
    bool m_paused;
    button3State *m_play;
    button3State *m_stop;
    button3State *m_read;
    button3State *m_act;
    button3State *m_reread;
    button3State *m_original;
    button3State *m_lang;
    button3State *m_order;
};

#endif
