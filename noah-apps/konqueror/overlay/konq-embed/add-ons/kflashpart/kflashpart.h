#ifndef __KFLASH_H
#define __KFLASH_H

#include <config.h>

#include <kparts/browserextension.h>
#include <kparts/factory.h>
#include <kparts/part.h>
#include <kio/job.h>
#include <klibloader.h>
#include <qwidget.h>
#include <qimage.h>
#include <qtimer.h>
#include <qguardedptr.h>

#include "flashlib/flash.h"

class KAboutData;
class KInstance;
class QLabel;
class KFlashPart;


class KFlashFactory : public KParts::Factory
{
    Q_OBJECT

public:
    KFlashFactory();
    virtual ~KFlashFactory();

    virtual KParts::Part *createPartObject( QWidget *parentWidget = 0, 
		                            const char *widgetName = 0, 
		                            QObject *parent = 0, const char *name = 0, 
				            const char *classname = "KParts::Part", 
				            const QStringList &args = QStringList() );
    
    virtual KParts::Part * createPart( QWidget *parentWidget = 0, const char *widgetName = 0, 
		                       QObject *parent = 0, const char *name = 0, 
				       const char *classname = "KParts::ReadOnlyPart", 
				       const QStringList &args = QStringList() );

    static KInstance *instance();

private:
    static KInstance *s_instance;
    static KAboutData* s_about;
};


class KFlashWidget : public QWidget
{
    Q_OBJECT
public:
    // vendor: the address of the film, for playFlash(). Vendor bug: a longer one overruns it.
    char m_file[300];

    KFlashWidget( QWidget *parent=0, const char *name=0 );
    virtual ~KFlashWidget();

    void setPart( KFlashPart *part ) { m_part=part; }
    void setSettings ( int settings ) { m_settings = settings; }
    bool addData( const QByteArray &data, int level = 0 );

    void cbCursorOnOff( int on );

    int playFlash( const char *file );          // vendor:
#ifdef NOAH_HOST_PORT
    void start() { m_timer.start( 0 ); }
#endif

protected:
    virtual bool event( QEvent *ev );
    virtual void resizeEvent( QResizeEvent *ev );
    virtual void paintEvent ( QPaintEvent *ev );
    virtual void mousePressEvent( QMouseEvent *ev );    // vendor:
    virtual void mouseReleaseEvent( QMouseEvent *ev );
    virtual void mouseMoveEvent( QMouseEvent *ev );

    void execFlash( long flag, FlashEvent *fe = 0 );
    void reCompute();

protected slots:
    void slotTimeout();

signals:
    void resized(int,int);

private:
    void initFlash();

    QByteArray m_data;
    QImage *m_image;
    QTimer m_timer;
    FlashDisplay m_disp;
    KFlashPart *m_part;
    FlashHandle m_handle;
    FlashInfo m_info;
    long m_delay;
    int m_settings;
#ifdef NOAH_HOST_PORT
    struct swf_ui *m_ui;        // each film has its own: a page may have several
    QImage m_picture;
    friend class HostFilm;
#endif
};


class KFlashPart: public KParts::ReadOnlyPart
{
    Q_OBJECT
public:
    KFlashPart( QWidget *parentWidget, const char *widgetName, QObject *parent,
		const char *name, const QStringList &args = QStringList() );
    virtual ~KFlashPart();

    void cbGetUrl( QCString url, QCString target );
    void cbGetSwf( QCString url, int level );

    virtual bool openURL(const KURL &url);
    virtual bool closeURL();
    virtual bool openFile() { return false; };

protected slots:
    void pluginResized(int,int);

private slots:
    void slotData( KIO::Job*, const QByteArray &data );
    void slotFinished( KIO::Job* );

private:
    KIO::TransferJob *m_job;
    KFlashWidget *m_widget;
    KParts::BrowserExtension *m_extension;
};

#endif // __KFLASH_H
