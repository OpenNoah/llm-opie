/*
 * nmfilebrowser.h -- libnmui's file browser: NMFileItem, NMFileView, NMFileBrowser.
 *
 * Public header of the libnmui reconstruction (NP1501, libnmui.so.1). The vendor shipped
 * an older (2007) version of this header in its SDK (noahmobile/nmfilebrowser.h); the
 * declarations here follow the 2010 library instead, where the two disagree:
 * - NMFileBrowser::fileView is a static member (bss symbol), and the QAction/stateLabel
 *   members of the 2007 header are gone (sizeof 260 from the apps' operator new).
 * - The four NMTitleButtonsInterface overrides are declared in the vendor vtable order
 *   (GetButtonTip, GetButtonImageSrc, ButtonClicked, GetButtonIntervalWidth).
 * - NMFileItem::sizeString takes a double; NMFileBrowser::setNeedConfirm and
 *   updateStateLabel are new; cd() is out of line.
 * - The slot and signal sets and their access are those of the vendor staticMetaObject
 *   tables. viewAsText/showFileMenu/cancelMenuTimer are not slots in the library
 *   (the constructor still connects SLOT(cancelMenuTimer()), which fails at run time:
 *   vendor quirk).
 * Member offsets (vendor) are given in the comments; the class sizes are NMFileItem 48,
 * NMFileView 236, NMFileBrowser 260.
 */

#ifndef _NMFILEBROWSER_H_
#define _NMFILEBROWSER_H_

#include <qlistview.h>
#include <qmainwindow.h>
#include <qfileinfo.h>
#include <qaction.h>
#include <qtimer.h>
#include <qstringlist.h>
#include <qlayout.h>

#include <nmqdialog.h>

#include "nmfilerename.h"

class QPushButton;
class QLabel;
class QCopChannel;

class NMFileItem : public QListViewItem
{
public:
	NMFileItem( QListView * parent, const QFileInfo & fi );

	QString key( int column, bool ascending = TRUE ) const;
	QString getFilePath(){ return fileInfo.filePath(); }
	QString getFileName(){ return fileInfo.fileName(); }
	QString getFileType();
	unsigned int getFileSize();
	QString getFileDate();
	bool    isDir(){ return fileInfo.isDir(); }
	bool    isExecutable(){ return fileInfo.isExecutable(); }
	bool    isLib();
	int     launch();
	bool    rename( const QString & name );
private:
	QString sizeString( double size );
	QFileInfo fileInfo;                     // +36
};


class NMFileView : public QListView
{
	Q_OBJECT

public:
	NMFileView( const QString & dir, QWidget * parent = 0,
		const char * name = 0,
		bool hidden = FALSE,
		bool symlinks = FALSE,
		bool thumbnails = FALSE );
	~NMFileView();

	void setDir( const QString & dir );
	QString cd(){ return currentDir; }
	QStringList history() const { return dirHistory; }
	bool showingHidden;                     // +196

	void setShowHidden(bool hidden);
	void setShowSymlinks(bool symlinks);
	void setShowThumbnails(bool thumbnails);
	bool getShowThumbnails () const { return showThumbnails; }
	void setMenuKeepsOpen(bool keepOpen);
	void setNameFilter ( const QString & nameFilter );
	QString nameFilter () const;

public slots:
	void updateDir();
	void parentDir();
	void lastDir();

	void rename();
	void copy();
	void paste();
	void del();
	void cut();
	void newFolder();
	void chPerm();

	void selectAll();
	void deselectAll(){ QListView::selectAll( FALSE ); }

protected:
	void generateDir( const QString & dir );
	void resizeEvent( QResizeEvent* );
	void contentsMousePressEvent( QMouseEvent * e );
	void contentsMouseReleaseEvent( QMouseEvent * e );

protected slots:
	void itemClicked( QListViewItem * i );
	void itemDblClicked( QListViewItem * i );
	void addToDocuments();
	void run();
	void endRenaming();
private:
	int         fd;                         // +200 dnotify descriptor of the listed directory
	                                        // (generateDir; never closed -- vendor quirk)
	QString     currentDir;                 // +204
	QStringList dirHistory, flist;          // +208, +212
	NMFileRename * rn;                      // +216
	NMFileItem   * itemToRename;            // +220
	bool         selected;                  // +224
	bool    showHidden;                     // +225
	bool    showSymlinks;                   // +226
	bool    showThumbnails;                 // +227
	bool menuKeepsOpen;                     // +228
	QString m_NameFilter;                   // +232

	bool copyFile( const QString & dest, const QString & src );

signals:
	void dirChanged();
	void textViewActivated( QWidget * w );
	void textViewDeactivated();
};

class NMFileBrowser : public NMQDialog
{
	Q_OBJECT

public:
	NMFileBrowser( QWidget * parent=0, const char * name=0, bool modal=FALSE, WFlags f=0 );
	~NMFileBrowser();

public:
	QString GetButtonTip(WindowDecorationInterface::Button);
	QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
	void  ButtonClicked(WindowDecorationInterface::Button);
	int GetButtonIntervalWidth(WindowDecorationInterface::Button);
	void setMultiSelection ( bool enable );
	bool isMultiSelection () const;
	void setNameFilter ( const QString & nameFilter );
	QString nameFilter () const;
	bool isSelected ( const QListViewItem * ) const;
	NMFileItem* selectedItem () const;
	NMFileItem* firstChild () const;
	void setDir( const QString & dir );
	QString cd();
	void setNeedConfirm( bool need );

	static NMFileView * fileView;

public slots:
	void changeCaption(const QString &);
signals :
	void lostFocus();

protected:
	void closeEvent ( QCloseEvent * );

private:
	void init(const QString & dir);
	QString      fileToCopy;                // +212

	QVBoxLayout * vLayout;                  // +216
	QHBoxLayout * zoneALayout;              // +220
	QGridLayout * zoneCLayout;              // +224
	QWidget * zoneA;                        // +228
	QWidget * zoneC;                        // +232
	QLabel * pathLabel;                     // +236
	QLabel * pathPic;                       // +240
	QPushButton * okButton;                 // +244
	QPushButton * cancelButton;             // +248
	bool bDeleteAbled;                      // +252
	bool bRenameAbled;                      // +253
	bool bSelAllOn;                         // +254
	bool bNeedConfirm;                      // +255
	QCopChannel * cardChannel;              // +256

private slots:
	void cardMessage( const QCString &msg, const QByteArray &);
	void updateDirMenu();
	void updateStateLabel();
	void cleanUp();
	void accept();

};

#endif
