/*
 * nmsavefiledialog.h -- libnmui's save-file dialog: NMSaveFileItem, NMSaveFileView,
 * NMSaveFileDialog.
 *
 * No vendor header exists for these classes (the file name is a guess). They are a copy
 * of the NMFile* classes (nmfilebrowser.h) with a file-name line edit and these
 * differences, all from the vendor binary:
 * - NMSaveFileItem has drawThumbnail() and no isLib().
 * - NMSaveFileView has the protected slot currentItemChanged() and the signal
 *   selectedFileChanged(QString) (vendor staticMetaObject order).
 * - NMSaveFileDialog has setFileName(QString), GetSaveFileName() and the private slot
 *   updateFileName(QString); it has no setMultiSelection/setNeedConfirm and one button.
 * Sizes: NMSaveFileItem 48, NMSaveFileView 236, NMSaveFileDialog 268 (operator new in VLE;
 * libide.so derives from NMSaveFileDialog).
 */

#ifndef _NMSAVEFILEDIALOG_H_
#define _NMSAVEFILEDIALOG_H_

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
class QLineEdit;
class QCopChannel;

class NMSaveFileItem : public QListViewItem
{
public:
	NMSaveFileItem( QListView * parent, const QFileInfo & fi );

	QString key( int column, bool ascending = TRUE ) const;
	QString getFilePath(){ return fileInfo.filePath(); }
	QString getFileName(){ return fileInfo.fileName(); }
	QString getFileType();
	unsigned int getFileSize();
	QString getFileDate();
	bool    isDir(){ return fileInfo.isDir(); }
	bool    isExecutable(){ return fileInfo.isExecutable(); }
	int     launch();
	bool    rename( const QString & name );
private:
	QString sizeString( double size );
	QFileInfo fileInfo;                     // +36
	QPixmap drawThumbnail(const QFileInfo &file);
};


class NMSaveFileView : public QListView
{
	Q_OBJECT

public:
	NMSaveFileView( const QString & dir, QWidget * parent = 0,
		const char * name = 0,
		bool hidden = FALSE,
		bool symlinks = FALSE,
		bool thumbnails = FALSE );
	~NMSaveFileView();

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
	void currentItemChanged();
	void addToDocuments();
	void run();
	void endRenaming();
private:
	int         fd;                         // +200 dnotify descriptor of the listed directory
	                                        // (generateDir; never closed -- vendor quirk)
	QString     currentDir;                 // +204
	QStringList dirHistory, flist;          // +208, +212
	NMFileRename * rn;                      // +216
	NMSaveFileItem * itemToRename;          // +220
	bool         selected;                  // +224
	bool    showHidden;                     // +225
	bool    showSymlinks;                   // +226
	bool    showThumbnails;                 // +227
	bool menuKeepsOpen;                     // +228
	QString m_NameFilter;                   // +232

	bool copyFile( const QString & dest, const QString & src );

signals:
	void dirChanged();
	void selectedFileChanged( QString );
	void textViewActivated( QWidget * w );
	void textViewDeactivated();
};

class NMSaveFileDialog : public NMQDialog
{
	Q_OBJECT

public:
	NMSaveFileDialog( QWidget * parent=0, const char * name=0, bool modal=FALSE, WFlags f=0 );
	~NMSaveFileDialog();

public:
	QString GetButtonTip(WindowDecorationInterface::Button);
	QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
	void  ButtonClicked(WindowDecorationInterface::Button);
	int GetButtonIntervalWidth(WindowDecorationInterface::Button);
	bool isMultiSelection () const;
	void setNameFilter ( const QString & nameFilter );
	QString nameFilter () const;
	bool isSelected ( const QListViewItem * ) const;
	NMSaveFileItem* selectedItem () const;
	NMSaveFileItem* firstChild () const;
	void setDir( const QString & dir );
	QString cd();
	void setFileName( QString name );
	QString GetSaveFileName();

	static NMSaveFileView * fileView;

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
	QLabel * fileNameLabel;                 // +236 RE: names of +236..+248 guessed
	QLineEdit * fileNameEdit;               // +240
	QLabel * pathLabel;                     // +244
	QLabel * pathPic;                       // +248
	QPushButton * okButton;                 // +252
	bool bDeleteAbled;                      // +256
	bool bRenameAbled;                      // +257
	bool bSelAllOn;                         // +258
	QCopChannel * cardChannel;              // +260
	void * m_unknown264;                    // +264 RE: no vendor function uses it

private slots:
	void cardMessage( const QCString &msg, const QByteArray &);
	void updateDirMenu();
	void updateFileName( QString name );
	void updateStateLabel();
	void cleanUp();
	void accept();

};

#endif
