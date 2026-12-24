#ifndef COMPOSEMAIL_H
#define COMPOSEMAIL_H

#include <qlineedit.h>
#include <qlistview.h>

#include "composemailui.h"
#include <libmailwrapper/settings.h>
#include <libmailwrapper/mailwrapper.h>

class RecMail;

#include <opie2/osmartpointer.h>

class QVBoxLayout;
class QHBoxLayout;
class QPushButton;
class NMDiskBrowser;

// np1501: written new, the addresses are kept in a file of the program (was from addresspickerui.ui and the address book)
class AddressPicker : public QDialog
{
    Q_OBJECT

public:
    AddressPicker( QWidget *parent = 0, const char *name = 0, bool modal = false, WFlags flags = 0 );
    static QString getNames();

protected:
    QString selectedNames;
    QListView *addressList;
    QPushButton *okButton;
    QPushButton *deleteButton;
    QVBoxLayout *m_layout;
    QHBoxLayout *m_buttonLayout;
    QListViewItem *m_item;
    int m_unused; // the vendor's object has one more word, never touched
    void accept();

public slots:
    void del();
};

class RecMail;

class ComposeMail : public ComposeMailUI
{
    Q_OBJECT

public:
    ComposeMail( Settings *s, QWidget *parent = 0, const char *name = 0, bool modal = false, WFlags flags = 0 );
    virtual ~ComposeMail();

    void reEditMail(const Opie::Core::OSmartPointer<RecMail>&current);
    void clearEditedFlag(); // np1501

public slots:
    void slotAdjustColumns();

    void setTo( const QString & to );
    void setSubject( const QString & subject );
    void setInReplyTo( const QString & messageId );
    void setMessage( const QString & text );
    void saveAdress(); // np1501

protected slots:
    void accept();
    void reject();

private slots:
    void fillValues( int current );
    void pickAddress( QLineEdit *line );
    void pickAddressTo();
    void pickAddressCC();
    void pickAddressBCC();
    void pickAddressReply();
    void addAttachment();
    void removeAttachment();
    void slotAddAttachment(); // np1501

protected:
    Settings *settings;
    QList<SMTPaccount> smtpAccounts;
    QString m_replyid;
    // np1501
    NMDiskBrowser *m_diskBrowser;
    QString m_attachPath;
};

class AttachViewItem : public QListViewItem
{
public:
    AttachViewItem( QListView *parent, Attachment *att );
    Attachment *getAttachment() { return attachment; }

private:
    Attachment *attachment;

};

#endif
