
#include "composemail.h"
#include "nmdiskbrowser.h"

#include <libmailwrapper/smtpwrapper.h>
#include <libmailwrapper/storemail.h>
#include <libmailwrapper/abstractmail.h>
#include <libmailwrapper/mailtypes.h>

/* OPIE */
#ifndef NOAH_HOST_PORT      // not used any more
#include <opie2/ofiledialog.h>
#endif
#include <opie2/odebug.h>
#include <qpe/resource.h>
#include <qpe/config.h>
#include <qpe/global.h>
#include <qpe/contact.h>

/* QT */
#include <qt.h>

#include <stdio.h>
#include <stdlib.h>


using namespace Opie::Core;
#ifndef NOAH_HOST_PORT
using namespace Opie::Ui;
#endif
ComposeMail::ComposeMail( Settings *s, QWidget *parent, const char *name, bool modal, WFlags flags )
    : ComposeMailUI( parent, name, modal, flags ), m_diskBrowser( 0 )
{
    settings = s;
    m_replyid = "";

    QString vfilename = Global::applicationFileName("addressbook",
                "businesscard.vcf");
    Contact c;
    if (QFile::exists(vfilename)) {
        c = Contact::readVCard( vfilename )[0];
    }

    QStringList mails = c.emailList();
    QString defmail = c.defaultEmail();

    if (defmail.length()!=0) {
        fromBox->insertItem(defmail);
    }
    QStringList::ConstIterator sit = mails.begin();
    for (;sit!=mails.end();++sit) {
        if ( (*sit)==defmail)
            continue;
        fromBox->insertItem((*sit));
    }
    senderNameEdit->setText(c.firstName()+" "+c.lastName());
    Config cfg( "mail" );
    cfg.setGroup( "Compose" );
    checkBoxLater->setChecked( cfg.readBoolEntry( "sendLater", false ) );

    attList->addColumn( tr( "Name" ) );
    attList->addColumn( tr( "Size" ) );

    QList<Account> accounts = settings->getAccounts();

    Account *it;
    for ( it = accounts.first(); it; it = accounts.next() ) {
        if ( it->getType()==MAILLIB::A_SMTP ) {
           SMTPaccount *smtp = static_cast<SMTPaccount *>(it);
           smtpAccountBox->insertItem( smtp->getAccountName() );
           fromBox->insertItem( smtp->getAccountName() ); // np1501
           smtpAccounts.append( smtp );
        }
    }

    if ( smtpAccounts.count() > 0 ) {
        fillValues( smtpAccountBox->currentItem() );
    } else {
        QMessageBox::information( 0, tr( "Problem" ),
                                  tr( "<p>Please create an SMTP account first.</p>" ),
                                  tr( "Ok" ) );
        return;
    }

    // np1501
    if ( !m_diskBrowser )
        m_diskBrowser = new NMDiskBrowser( parent, "email_addattachment", true, flags, false );
    connect( m_diskBrowser, SIGNAL( sigAddAttachment() ), SLOT( slotAddAttachment() ) );

    connect( smtpAccountBox, SIGNAL( activated(int) ), SLOT( fillValues(int) ) );
    connect( toButton, SIGNAL( clicked() ), SLOT( pickAddressTo() ) );
    connect( ccButton, SIGNAL( clicked() ), SLOT( pickAddressCC() ) );
    connect( bccButton, SIGNAL( clicked() ), SLOT( pickAddressBCC() ) );
    connect( replyButton, SIGNAL( clicked() ), SLOT( pickAddressReply() ) );
    connect( addButton, SIGNAL( clicked() ), SLOT( addAttachment() ) );
    connect( deleteButton, SIGNAL( clicked() ), SLOT( removeAttachment() ) );
}

void ComposeMail::pickAddress( QLineEdit *line )
{
    QString names = AddressPicker::getNames();
    // np1501: only one address in the fields "To" and "Reply"
    if ( line == toLine || line == replyLine ) {
        line->setText( names );
    } else if ( line->text().isEmpty() ) {
        line->setText( names );
    } else if ( !names.isEmpty() ) {
        line->setText( line->text() + ", " + names );
    }
    if ( (const char*)0 != names )
        line->setEdited( true );
}


void ComposeMail::setTo( const QString & to )
{
    toLine->setText( to );
}

void ComposeMail::setSubject( const QString & subject )
{
 subjectLine->setText( subject );
}

void ComposeMail::setInReplyTo( const QString & messageId )
{
    m_replyid = messageId;
}

void ComposeMail::setMessage( const QString & text )
{
  message->setText( text );
}


void ComposeMail::pickAddressTo()
{
    pickAddress( toLine );
}

void ComposeMail::pickAddressCC()
{
    pickAddress( ccLine );
}

void ComposeMail::pickAddressBCC()
{
    pickAddress( bccLine );
}

void ComposeMail::pickAddressReply()
{
    pickAddress( replyLine );
}

void ComposeMail::fillValues( int )
{
#if 0
    SMTPaccount *smtp = smtpAccounts.at( current );
    ccLine->clear();
    if ( smtp->getUseCC() ) {
        ccLine->setText( smtp->getCC() );
    }
    bccLine->clear();
    if ( smtp->getUseBCC() ) {
        bccLine->setText( smtp->getBCC() );
    }
    replyLine->clear();
    if ( smtp->getUseReply() ) {
        replyLine->setText( smtp->getReply() );
    }
    sigMultiLine->setText( smtp->getSignature() );
#endif
}

void ComposeMail::slotAdjustColumns()
{
    int currPage = tabWidget->currentPageIndex();

    tabWidget->showPage( attachTab );
    attList->setColumnWidth( 0, 80 );
    attList->setColumnWidth( 1, 80 );

    tabWidget->setCurrentPage( currPage );
}

void ComposeMail::addAttachment()
{
    // np1501: the vendor's file browser instead of OFileDialog; no file twice, not more than 5 MB
    m_attachPath = "";
    m_diskBrowser->exec( false );
    DocLnk lnk( m_attachPath );
    if ( !lnk.name().isEmpty() ) {
        QFileInfo info( m_attachPath );
        uint size = info.size();
        AttachViewItem *it = (AttachViewItem *) attList->firstChild();
        if ( it == NULL ) {
                if ( size > 5 * 1024 * 1024 ) {
                QMessageBox::warning( 0, tr( "warning" ), tr( "Do not add more than 5M documents" ),
                                  tr( "Yes" ), QString::null, 0, 1 );
                return;
            }
        }
        for ( ; it != NULL; it = (AttachViewItem *) it->nextSibling() ) {
            if ( lnk.file().compare( it->getAttachment()->getDocLnk().file() ) == 0 )
                return;
            QFileInfo fileInfo( it->getAttachment()->getDocLnk().file() );
            size += fileInfo.size();
            if ( size > 5 * 1024 * 1024 ) {
                QMessageBox::warning( 0, tr( "warning" ), tr( "Do not add more than 5M documents" ),
                                  tr( "Yes" ), QString::null, 0, 1 );
                return;
            }
        }
            Attachment *att = new Attachment( lnk );
            (void) new AttachViewItem( attList, att );
    }
}

// np1501
void ComposeMail::slotAddAttachment()
{
    m_attachPath = m_diskBrowser->getAddAttachmentPath();
    m_diskBrowser->close();
}

void ComposeMail::removeAttachment()
{
    if ( !attList->currentItem() ) {
        QMessageBox::information( 0, tr( "Error" ),
                                  tr( "<p>Please select a File.</p>" ),
                                  tr( "Ok" ) );
    } else {
        attList->takeItem( attList->currentItem() );
    }
}

void ComposeMail::accept()
{
    saveAdress(); // np1501
    if ( checkBoxLater->isChecked() ) {
        odebug << "Send later" << oendl;
    }

#if 0
    odebug << "Sending Mail with "
           << smtpAccounts.at( smtpAccountBox->currentItem() )->getAccountName() << oendl;
#endif
    Opie::Core::OSmartPointer<Mail> mail=new Mail;

    SMTPaccount *smtp = smtpAccounts.at( fromBox->currentItem() ); // np1501: was smtpAccountBox
    mail->setMail(fromBox->currentText());

    if ( !toLine->text().isEmpty() ) {
        mail->setTo( toLine->text() );
    } else {
        QMessageBox::warning(0,tr("Sending mail"),
            tr("No Receiver specified" ) );
        return;
    }
    mail->setName(senderNameEdit->text());
    mail->setCC( ccLine->text() );
    mail->setBCC( bccLine->text() );
    mail->setReply( replyLine->text() );
    mail->setSubject( subjectLine->text() );
    if (!m_replyid.isEmpty()) {
        QStringList ids;
        ids.append(m_replyid);
        mail->setInreply(ids);
    }
    QString txt = message->text();
    if ( !sigMultiLine->text().isEmpty() ) {
        txt.append( "\n--\n" );
        txt.append( sigMultiLine->text() );
    }
    mail->setMessage( txt );
    AttachViewItem *it = (AttachViewItem *) attList->firstChild();
    while ( it != NULL ) {
        mail->addAttachment( it->getAttachment() );
        it = (AttachViewItem *) it->nextSibling();
    }

    SMTPwrapper wrapper( smtp );
    wrapper.sendMail( mail,checkBoxLater->isChecked() );

    QDialog::accept();
}

void ComposeMail::reject()
{
    // np1501: asks only if something was written
    if ( !( toLine->edited() || ccLine->edited() || bccLine->edited() || replyLine->edited()
            || subjectLine->edited() || message->edited() ) ) {
        QDialog::reject();
        return;
    }
    int yesno = QMessageBox::warning(0,tr("Store message"),
                                     tr("Store message into drafts?"),
                                     tr("Yes"),
                                     tr("No"),QString::null,0,1);

    if (yesno == 0) {
        saveAdress(); // np1501
        Opie::Core::OSmartPointer<Mail> mail=new Mail();
        mail->setMail(fromBox->currentText());
        mail->setTo( toLine->text() );
        mail->setName(senderNameEdit->text());
        mail->setCC( ccLine->text() );
        mail->setBCC( bccLine->text() );
        mail->setReply( replyLine->text() );
        mail->setSubject( subjectLine->text() );
        if (!m_replyid.isEmpty()) {
            QStringList ids;
            ids.append(m_replyid);
            mail->setInreply(ids);
        }
        QString txt = message->text();
        if ( !sigMultiLine->text().isEmpty() ) {
            txt.append( "\n--\n" );
            txt.append( sigMultiLine->text() );
        }
        odebug << txt << oendl;
        mail->setMessage( txt );

        /* only use the default drafts folder name! */
        Storemail wrapper(AbstractMail::draftFolder());
        wrapper.storeMail(mail);

        AttachViewItem *it = (AttachViewItem *) attList->firstChild();
        /* attachments we will ignore! */
        if ( it != NULL ) {
            QMessageBox::warning(0,tr("Store message"),
                tr("<center>Attachments will not be stored in \"Draft\" folder</center>"));
        }
    }
    QDialog::reject();
}

ComposeMail::~ComposeMail()
{
    // np1501
    if ( m_diskBrowser ) {
        delete m_diskBrowser;
        m_diskBrowser = 0;
    }
}

// np1501: keeps the receiver in the file the address picker reads (50 places, used in turn)
void ComposeMail::saveAdress()
{
    QString address = toLine->text();
    if ( address.isEmpty() )
        return;
    odebug << "----liuhuang ComposeMail::saveAdress()" << oendl;
    QString file = QString( getenv( "HOME" ) ) + "/mnt/UsrDisk/" + tr( "E-mail" ) + "/address";
    Config *cfg = new Config( file, Config::File );
    cfg->setGroup( "address" );
    char key[100];
    for ( int i = 1; i < 51; i++ ) {
        sprintf( key, "%d%c", i, 0 );
        QString value = cfg->readEntry( key, "" );
        if ( address == value )
            return; // Vendor bug: cfg is not freed
    }
    int where = cfg->readNumEntry( "Where", 1 );
    sprintf( key, "%d%c", where, 0 );
    cfg->writeEntry( key, address );
    if ( where == 50 )
        where = 0;
    cfg->writeEntry( "Where", where + 1 );
    if ( cfg )
        delete cfg;
}

// np1501
void ComposeMail::clearEditedFlag()
{
    toLine->setEdited( false );
    ccLine->setEdited( false );
    bccLine->setEdited( false );
    replyLine->setEdited( false );
    subjectLine->setEdited( false );
    message->setEdited( false );
}

void ComposeMail::reEditMail(const RecMailP&current)
{
    RecMailP data = current;
    message->setText(data->Wrapper()->fetchBody(current)->Bodytext());
    subjectLine->setText( data->getSubject());
    toLine->setText(data->To().join(","));
    ccLine->setText(data->CC().join(","));
    bccLine->setText(data->Bcc().join(","));
    replyLine->setText(data->Replyto());
}

AttachViewItem::AttachViewItem( QListView *parent, Attachment *att )
    : QListViewItem( parent )
{
    attachment = att;
    odebug << att->getMimeType() << oendl;
    setPixmap( 0, attachment->getDocLnk().pixmap().isNull() ?
                  Resource::loadPixmap( "UnknownDocument-14" ) :
                  attachment->getDocLnk().pixmap() );
    // np1501: the name of the file with its suffix
    QString name = "";
    for ( uint i = 0; i < att->getFileName().length(); i++ ) {
        if ( QString( att->getFileName()[i] ).compare( "/" ) == 0 )
            name = att->getFileName().mid( i + 1 );
    }
    setText( 0, att->getName().isEmpty() ? att->getFileName() : name );
    setText( 1, QString::number( att->getSize() ) );
}

