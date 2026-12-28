// The file dialogs of libnmui, as far as this library uses them
#ifndef NMDIALOGS_H
#define NMDIALOGS_H

#include <nmqdialog.h>
#include <qfileinfo.h>
#include <qlistview.h>

class NMFileBrowser : public NMQDialog
{
public:
    NMFileBrowser( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0 );
    ~NMFileBrowser();
    void setMultiSelection( bool enable );
    void setNameFilter( const QString &nameFilter );
    QListViewItem *selectedItem() const;
    void setDir( const QString &dir );
    void changeCaption( const QString & );

private:
#if !defined(__LP64__) && !defined(_WIN64)
    int m_members[12];
#else
    QString m_fileToCopy;
    void *m_pointers[9];
    bool m_flags[4];
    void *m_cardChannel;
#endif
};

class NMFileItem : public QListViewItem
{
public:
    QString getFilePath() { return fileInfo.filePath(); }

private:
    QFileInfo fileInfo;
};

class NMSaveFileDialog : public NMQDialog
{
    Q_OBJECT
public:
    NMSaveFileDialog( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0 );
    ~NMSaveFileDialog();
    void setDir( const QString & );
    void setNameFilter( const QString & );
    void setFileName( QString );
    QString GetSaveFileName();
    QString GetButtonTip( WindowDecorationInterface::Button );
    QString GetButtonImageSrc( WindowDecorationInterface::Button, int state ) const;
    void ButtonClicked( WindowDecorationInterface::Button );
    int GetButtonIntervalWidth( WindowDecorationInterface::Button );

public slots:
    void changeCaption( const QString & );

signals:
    void lostFocus();

protected:
    void closeEvent( QCloseEvent * );

protected slots:
    void accept();

private:
#if !defined(__LP64__) && !defined(_WIN64)
    int m_members[14];
#else
    QString m_fileToCopy;
    void *m_pointers[10];
    bool m_flags[3];
    void *m_more[2];
#endif
};

#endif
