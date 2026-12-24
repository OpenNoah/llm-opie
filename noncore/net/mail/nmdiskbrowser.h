/*
 * NMDiskItem, NMDiskView, NMDiskBrowser -- the file browser of the np1501 mail program: a list
 * of the user disk and the SD card, used to choose the directory an attachment is saved to and
 * the file that is attached. The classes are a reduced copy of rmanager's file browser.
 */
#ifndef NMDISKBROWSER_H
#define NMDISKBROWSER_H

#include <qlistview.h>
#include <qfileinfo.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qtimer.h>

#include "nmqdialog.h"

class NMShiftLabel;
class VIcon2Button;

class NMDiskItem : public QListViewItem
{
public:
    NMDiskItem( QListView *parent, const QFileInfo &fi );

    QString key( int column, bool ascending = TRUE ) const;
    QString getFilePath() { return fileInfo.filePath(); }
    QString getFileType();
    unsigned int getFileSize();
    QString getFileDate();
    bool isDir() { return fileInfo.isDir(); }
    bool isFile() { return fileInfo.isFile(); }
    int launch();

private:
    QString sizeString( unsigned int size );

    QFileInfo fileInfo;
};

class NMDiskView : public QListView
{
    Q_OBJECT

public:
    NMDiskView( const QString &dir, QWidget *parent = 0, const char *name = 0,
                bool hidden = FALSE, bool symlinks = FALSE, bool thumbnails = FALSE );

    void setDir( const QString &dir );
    QString cd() { return currentDir; }
    QString getAddAttachmentPath();
    void setShowHidden( bool hidden );
    void setShowSymlinks( bool symlinks );
    void setShowThumbnails( bool thumbnails );
    void setMenuKeepsOpen( bool keepOpen );
    void setNameFilter( const QString &nameFilter );
    QString nameFilter() const;

public slots:
    void updateDir();
    void parentDir();
    void lastDir();

protected:
    void generateDir( const QString &dir );
    void resizeEvent( QResizeEvent *e );
    void contentsMousePressEvent( QMouseEvent *e );
    void contentsMouseReleaseEvent( QMouseEvent *e );

protected slots:
    void itemClicked( QListViewItem *i );
    void itemDblClicked( QListViewItem *i );
    void addToDocuments();
    void run();

signals:
    void dirChanged();
    void textViewActivated( QWidget *w );
    void textViewDeactivated();

private:
    int m_unused;               // never set or read
    int fd;                     // dnotify descriptor of the listed directory, never closed
    QString currentDir;
    QStringList dirHistory, flist;
    bool selected;
    bool showHidden;
    bool showSymlinks;
    bool showThumbnails;
    bool menuKeepsOpen;
    QString m_nameFilter;
    QString m_attachmentPath;   // the file tapped last
};

class NMDiskBrowser : public NMQDialog
{
    Q_OBJECT

public:
    // save: choose a directory for an attachment, otherwise a file to attach
    NMDiskBrowser( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0,
                   bool save = FALSE );
    ~NMDiskBrowser();

    QString GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const;
    QImage GetButtonImage( WindowDecorationInterface::Button button, int state ) const;
    QString GetButtonTip( WindowDecorationInterface::Button button );
    void ButtonClicked( WindowDecorationInterface::Button button );
    int GetButtonIntervalWidth( WindowDecorationInterface::Button button );

    void setMultiSelection( bool enable );
    bool isMultiSelection() const;
    void setNameFilter( const QString &nameFilter );
    QString nameFilter() const;
    bool isSelected( const NMDiskItem *item ) const;
    NMDiskItem *selectedItem() const;
    NMDiskItem *firstChild() const;
    void setDir( const QString &dir );
    unsigned int getFileSize();
    QString cd();
    QString getAddAttachmentPath();

    static NMDiskView *fileView;

public slots:
    void changeCaption( const QString &caption );

signals:
    void lostFocus();
    void sigSaveAttachment();
    void sigAddAttachment();

private slots:
    void pcmciaMessage( const QCString &msg, const QByteArray &data );
    void updateDirMenu();
    void cleanUp();
    void accept();
    void movingPath();
    void saveAttachment();
    void addAttachment();
    void closeWindow();

private:
    void init( const QString &dir );

    QString m_fileToCopy;       // never used
    void *m_unused[3];          // never set or read
    QVBoxLayout *vLayout;
    QHBoxLayout *pathLayout;
    QHBoxLayout *buttonLayout;
    QWidget *pathZone;
    QWidget *buttonZone;
    NMShiftLabel *pathLabel;
    QLabel *pathPic;
    QTimer *m_timer;
    VIcon2Button *saveButton;
    VIcon2Button *addButton;
    VIcon2Button *cancelButton;
    bool m_save;
};

#endif
