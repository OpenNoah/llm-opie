/*
 * NMFileBrowser -- the file manager dialog (rmanager): title-bar buttons (search, delete, paste,
 * cut, copy, rename, new folder), a path label (NMShiftLabel), the file view (NMFileView, held
 * in the static pointer fileView) and a centred tip. Base NMQDialog.
 *
 * Layout from the vendor code: m_pTip (QLabel*) +0x100; vbox +0xe4; hbox +0xe8; overlay widget
 * +0xec; path label +0xf8; shift label +0xf4; icon label +0xfc; timer +0x104.
 */
#ifndef NMFILEBROWSER_H
#define NMFILEBROWSER_H

#include <qstring.h>
#include <qlabel.h>
#include <qlistview.h>
#include <qtimer.h>
#include <qlayout.h>
#include <qwidget.h>
#include "nmqdialog.h"
#include "nmtreattype.h"

class NMFileView;
class NMShiftLabel;

class NMFileBrowser : public NMQDialog
{
    Q_OBJECT

public:
    // The application name for OApplicationFactory (main.cpp).
    static QString appName() { return QString::fromLatin1( "rmanager" ); }
    NMFileBrowser( QWidget * parent = 0, const char * name = 0, bool modal = FALSE, WFlags f = 0 );
    ~NMFileBrowser();

    // Declaration order fixes the primary-vtable order of these secondary-base
    // overrides (vendor _ZTV13NMFileBrowser +424..+436: Tip, ImageSrc,
    // Clicked, IntervalWidth; fixed 2026-12-18).
    QString GetButtonTip( WindowDecorationInterface::Button );
    QString GetButtonImageSrc( WindowDecorationInterface::Button, int state ) const;
    void    ButtonClicked( WindowDecorationInterface::Button );
    int     GetButtonIntervalWidth( WindowDecorationInterface::Button );

    void setMultiSelection( bool enable );
    bool isMultiSelection() const;
    void setNameFilter( const QString & nameFilter );
    QString nameFilter() const;
    bool isSelected( const QListViewItem * ) const;
    QListViewItem * selectedItem() const;
    QListViewItem * firstChild() const;
    void setDir( const QString & dir );
    QString cd();

public slots:
    // Vendor slot table (10 entries, staticMetaObject @0x43d7a0: new_metaaccess(10),
    // access [2,2,2,0*7]): changeCaption, showTip and hideTip are public slots; the
    // other seven are private slots. showTip/hideTip were plain methods in ours --
    // the SLOT(hideTip()) connects then failed at run time ("No such slot",
    // audit 2026-12-15 S1). showTip/hideTip stay callable from NMFileItem via
    // the public access.
    void changeCaption( const QString & );
    void showTip( const QString & tip );
    void hideTip();

signals:
    void lostFocus();
    // The vendor's NMFileBrowser::toRootDir is a pure signal (moc emitter at
    // 0x43d6c0, identical to NMFileView's; never connected anywhere in the
    // binary). Qt2 signals are protected, so the old "fileView->toRootDir()"
    // forward could not exist in the vendor.
    void toRootDir();

protected:
    void closeEvent( QCloseEvent * );
    bool eventFilter( QObject *, QEvent * );

private slots:
    void cardMessage( const QCString &, const QByteArray & );
    void updateDirMenu();
    void updateStateLabel( bool );
    void dirSelected( int id );
    void cleanUp();
    void accept();
    void movingPath();

private:
    void init( const QString & dir );

    QString        m_fileToCopy;   // +0xd4 (RE: the vendor's copy-source string)
    void *         m_reserved[3];  // +0xd8..+0xe0 (actions; not recovered)
    QVBoxLayout *  m_pVLayout;     // +0xe4
    QHBoxLayout *  m_pHLayout;     // +0xe8
    QWidget *      m_pZone;        // +0xec
    void *         m_reserved2;    // +0xf0
    NMShiftLabel * m_pPathShift;   // +0xf4
    QLabel *       m_pPathLabel;   // +0xf8
    QLabel *       m_pIcon;        // +0xfc
    QLabel *       m_pTip;         // +0x100
    QTimer *       m_timer;        // +0x104

public:
    static NMFileView * fileView;
#ifdef NOAH_HOST_ROOTFS
    bool noahBusy() const;
#endif
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent( QResizeEvent * e );
#endif
};

#endif /* NMFILEBROWSER_H */
