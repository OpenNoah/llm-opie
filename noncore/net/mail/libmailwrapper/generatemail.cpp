#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include "generatemail.h"
#include "mailwrapper.h"

#include <libetpan/libetpan.h>

#include <opie2/odebug.h>

#include <qt.h>
#include <qtextcodec.h>

using namespace Opie::Core;
const char* Generatemail::USER_AGENT="OpieMail v0.6";

#ifdef NOAH_HOST_PORT
/* Text for a header: RFC 2047 words of UTF-8 if it is not ASCII (it was sent
 * as raw GB2312, names and addresses as latin1 with "?"). */
static QCString headerText( const QString &s )
{
    static const char digits[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    unsigned i;
    for ( i = 0; i < s.length(); i++ )
        if ( s[i].unicode() >= 0x7f || s[i].unicode() < ' ' )
            break;
    if ( i == s.length() )
        return QCString( s.latin1() );
    QCString out;
    // 15 characters are 45 bytes at most, a word may have 75 characters
    for ( unsigned pos = 0; pos < s.length(); pos += 15 ) {
        QCString u = s.mid( pos, 15 ).utf8();
        out += pos ? " =?UTF-8?B?" : "=?UTF-8?B?";
        for ( unsigned b = 0; b < u.length(); b += 3 ) {
            unsigned left = u.length() - b;
            unsigned v = (uchar)u[(int)b] << 16;
            if ( left > 1 ) v |= (uchar)u[(int)b + 1] << 8;
            if ( left > 2 ) v |= (uchar)u[(int)b + 2];
            out += digits[v >> 18];
            out += digits[( v >> 12 ) & 63];
            out += left > 1 ? digits[( v >> 6 ) & 63] : '=';
            out += left > 2 ? digits[v & 63] : '=';
        }
        out += "?=";
    }
    return out;
}

/* "name <address>" with the name as above */
static QCString addressText( const QString &s )
{
    int lt = s.findRev( '<' );
    if ( lt < 0 )
        return QCString( s.latin1() );
    QString name = s.left( lt ).stripWhiteSpace();
    QCString h = headerText( name );
    if ( h != QCString( name.latin1() ) && name[0] == '"' && name.right( 1 ) == "\"" )
        h = headerText( name.mid( 1, name.length() - 2 ) );
    return h + " " + s.mid( lt ).latin1();
}
#endif

Generatemail::Generatemail()
{
}

Generatemail::~Generatemail()
{
}

void Generatemail::addRcpts( clist *list, mailimf_address_list *addr_list ) {
    clistiter *it, *it2;

    for ( it = clist_begin( addr_list->ad_list ); it; it = it->next ) {
        mailimf_address *addr;
        addr = (mailimf_address *) it->data;

        if ( addr->ad_type == MAILIMF_ADDRESS_MAILBOX ) {
            esmtp_address_list_add( list, addr->ad_data.ad_mailbox->mb_addr_spec, 0, NULL );
        } else if ( addr->ad_type == MAILIMF_ADDRESS_GROUP ) {
            clist *l = addr->ad_data.ad_group->grp_mb_list->mb_list;
            for ( it2 = clist_begin( l ); it2; it2 = it2->next ) {
                mailimf_mailbox *mbox;
                mbox = (mailimf_mailbox *) it2->data;
                esmtp_address_list_add( list, mbox->mb_addr_spec, 0, NULL );
            }
        }
    }
}

char *Generatemail::getFrom( mailimf_field *ffrom) {
    char *from = NULL;
    if ( ffrom && (ffrom->fld_type == MAILIMF_FIELD_FROM)
            && ffrom->fld_data.fld_from->frm_mb_list && ffrom->fld_data.fld_from->frm_mb_list->mb_list ) {
        clist *cl = ffrom->fld_data.fld_from->frm_mb_list->mb_list;
        clistiter *it;
        for ( it = clist_begin( cl ); it; it = it->next ) {
            mailimf_mailbox *mb = (mailimf_mailbox *) it->data;
            from = strdup( mb->mb_addr_spec );
        }
    }

    return from;
}

char *Generatemail::getFrom( mailmime *mail ) {
    /* no need to delete - its just a pointer to structure content */
    mailimf_field *ffrom = 0;
    ffrom = getField( mail->mm_data.mm_message.mm_fields, MAILIMF_FIELD_FROM );
    return getFrom(ffrom);
}

mailimf_field *Generatemail::getField( mailimf_fields *fields, int type ) {
    mailimf_field *field;
    clistiter *it;

    it = clist_begin( fields->fld_list );
    while ( it ) {
        field = (mailimf_field *) it->data;
        if ( field->fld_type == type ) {
            return field;
        }
        it = it->next;
    }

    return NULL;
}

mailimf_address_list *Generatemail::parseAddresses(const QString&addr ) {
    mailimf_address_list *addresses;

    if ( addr.isEmpty() )
        return NULL;

    addresses = mailimf_address_list_new_empty();

    bool literal_open = false;
    unsigned int startpos = 0;
    QStringList list;
    QString s;
    unsigned int i = 0;
    for (; i < addr.length();++i) {
        switch (addr[i]) {
        case '\"':
            literal_open = !literal_open;
            break;
        case ',':
            if (!literal_open) {
                s = addr.mid(startpos,i-startpos);
                if (!s.isEmpty()) {
                    list.append(s);
                    odebug << "Appended " << s.latin1() << "" << oendl; 
                }
                // !!!! this is a MUST BE!
                startpos = ++i;
            }
            break;
        default:
            break;
        }
    }
    s = addr.mid(startpos,i-startpos);
    if (!s.isEmpty()) {
        list.append(s);
        odebug << "Appended " << s.latin1() << "" << oendl; 
    }
    QStringList::Iterator it;
    for ( it = list.begin(); it != list.end(); it++ ) {
#ifdef NOAH_HOST_PORT
        QCString text = addressText( *it );
        int err = mailimf_address_list_add_parse( addresses, text.data() );
#else
        int err = mailimf_address_list_add_parse( addresses, (char*)(*it).latin1() );
#endif
        if ( err != MAILIMF_NO_ERROR ) {
            odebug << "Error parsing" << oendl; 
            odebug << *it << oendl; 
        } else {
            odebug << "Parse success! " << (*it).latin1() << "" << oendl; 
        }
    }
    return addresses;
}

mailmime *Generatemail::buildFilePart(const QString&filename,const QString&mimetype,const QString&TextContent ) {
    mailmime * filePart = 0;
    mailmime_fields * fields = 0;
    mailmime_content * content = 0;
    mailmime_parameter * param = 0;
    char*name = 0;
    char*file = 0;
    int err;

    int pos = filename.findRev( '/' );

    if (filename.length()>0) {
        QString tmp = filename.right( filename.length() - ( pos + 1 ) );
#ifdef NOAH_HOST_PORT
        name = strdup( headerText( tmp ) );
#else
        name = strdup( tmp.local8Bit() );     // just filename
#endif
        file = strdup( NOAH_PATH_C( filename.local8Bit() ) );// full name with path
    }

    int disptype = MAILMIME_DISPOSITION_TYPE_ATTACHMENT;
    int mechanism = MAILMIME_MECHANISM_BASE64;

#ifndef NOAH_HOST_PORT      // a file as it is: its character set is not known
    if ( mimetype.startsWith( "text/" ) ) {
        param = mailmime_parameter_new( strdup( "charset" ),
                                        strdup( "iso-8859-1" ) );
        mechanism = MAILMIME_MECHANISM_QUOTED_PRINTABLE;
    }
#endif

    fields = mailmime_fields_new_filename(
                 disptype, name,
                 mechanism );
    content = mailmime_content_new_with_str( (char*)mimetype.latin1() );
    if (content!=0 && fields != 0) {
        if (param) {
            clist_append(content->ct_parameters,param);
            param = 0;
        }
        if (filename.length()>0) {
            QFileInfo f(filename);
            param = mailmime_parameter_new(strdup("name"),
#ifdef NOAH_HOST_PORT
                                           strdup(headerText(f.fileName())));
#else
                                           strdup(f.fileName().latin1()));
#endif
            clist_append(content->ct_parameters,param);
            param = 0;
        }
        filePart = mailmime_new_empty( content, fields );
    }
    if (filePart) {
        if (filename.length()>0) {
            err = mailmime_set_body_file( filePart, file );
        } else {
            err = mailmime_set_body_text(filePart,strdup(TextContent.data()),TextContent.length());
        }
        if (err != MAILIMF_NO_ERROR) {
            odebug << "Error setting body with file " << file << "" << oendl; 
            mailmime_free( filePart );
            filePart = 0;
        }
    }

    if (!filePart) {
        if ( param != NULL ) {
            mailmime_parameter_free( param );
        }
        if (content) {
            mailmime_content_free( content );
        }
        if (fields) {
            mailmime_fields_free( fields );
        } else {
            if (name) {
                free( name );
            }
            if (file) {
                free( file );
            }
        }
    }
    return filePart;        // Success :)

}

void Generatemail::addFileParts( mailmime *message,const QList<Attachment>&files ) {
    const Attachment *it;
    unsigned int count = files.count();
    odebug << "List contains " << count << " values" << oendl; 
    for ( unsigned int i = 0; i < count; ++i ) {
        odebug << "Adding file" << oendl; 
        mailmime *filePart;
        int err;
        it = ((QList<Attachment>)files).at(i);

        filePart = buildFilePart( it->getFileName(), it->getMimeType(),"" );
        if ( filePart == NULL ) {
            odebug << "addFileParts: error adding file:" << oendl; 
            odebug << it->getFileName() << oendl; 
            continue;
        }
        err = mailmime_smart_add_part( message, filePart );
        if ( err != MAILIMF_NO_ERROR ) {
            mailmime_free( filePart );
            odebug << "error smart add" << oendl; 
        }
    }
}

mailmime *Generatemail::buildTxtPart(const char*str ) {
    mailmime *txtPart;
    mailmime_fields *fields;
    mailmime_content *content;
    mailmime_parameter *param;
    int err;

    // np1501: the text comes in GB2312
    if ( str == NULL )
        return NULL;

    param = mailmime_parameter_new( strdup( "charset" ),

#ifdef NOAH_HOST_PORT       // see Mail::setMessage()
                                    strdup( "UTF-8" ) );
#else
                                    strdup( "GB2312" ) );
#endif
    if ( param == NULL )
        goto err_free;

    content = mailmime_content_new_with_str( "text/plain" );
    if ( content == NULL )
        goto err_free_param;

    err = clist_append( content->ct_parameters, param );
    if ( err != MAILIMF_NO_ERROR )
        goto err_free_content;

    fields = mailmime_fields_new_encoding(MAILMIME_MECHANISM_8BIT);
    if ( fields == NULL )
        goto err_free_content;

    txtPart = mailmime_new_empty( content, fields );
    if ( txtPart == NULL )
        goto err_free_fields;

    err = mailmime_set_body_text( txtPart, (char*)str, strlen( str ) );
    if ( err != MAILIMF_NO_ERROR )
        goto err_free_txtPart;

    return txtPart;     // Success :)

err_free_txtPart:
    mailmime_free( txtPart );
err_free_fields:
    mailmime_fields_free( fields );
err_free_content:
    mailmime_content_free( content );
err_free_param:
    mailmime_parameter_free( param );
err_free:
    odebug << "buildTxtPart - error" << oendl; 

    return NULL;        // Error :(
}

mailimf_mailbox *Generatemail::newMailbox(const QString&name, const QString&mail ) {
#ifdef NOAH_HOST_PORT
    return mailimf_mailbox_new( strdup( headerText( name ) ),
#else
    return mailimf_mailbox_new( strdup( name.latin1() ),
#endif
                                strdup( mail.latin1() ) );
}

mailimf_fields *Generatemail::createImfFields(const Opie::Core::OSmartPointer<Mail>&mail )
{
    mailimf_fields *fields = NULL;
    mailimf_field *xmailer = NULL;
    mailimf_mailbox *sender=0,*fromBox=0;
    mailimf_mailbox_list *from=0;
    mailimf_address_list *to=0, *cc=0, *bcc=0, *reply=0;
    clist*in_reply_to = 0;
    // np1501: GB2312, was latin1()
#ifdef NOAH_HOST_PORT
    char *subject = strdup( headerText( mail->getSubject() ) );
#else
    char *subject = strdup( QTextCodec::codecForName( "GB2312" )->fromUnicode( mail->getSubject() ) );
#endif
    int err;
    int res = 1;

    sender = newMailbox( mail->getName(), mail->getMail() );
    if ( sender == NULL ) {
        res = 0;
    }

    if (res) {
        fromBox = newMailbox( mail->getName(), mail->getMail() );
    }
    if ( fromBox == NULL ) {
        res = 0;
    }

    if (res) {
        from = mailimf_mailbox_list_new_empty();
    }
    if ( from == NULL ) {
        res = 0;
    }

    if (res && from) {
        err = mailimf_mailbox_list_add( from, fromBox );
        if ( err != MAILIMF_NO_ERROR ) {
            res = 0;
        }
    }

    if (res) to = parseAddresses( mail->getTo() );
    if (res) cc = parseAddresses( mail->getCC() );
    if (res) bcc = parseAddresses( mail->getBCC() );
    if (res) reply = parseAddresses( mail->getReply() );

    if (res && mail->Inreply().count()>0) {
        in_reply_to = clist_new();
        char*c_reply;
        unsigned int nsize = 0;
        for (QStringList::ConstIterator it=mail->Inreply().begin();
             it != mail->Inreply().end();++it) {
            if ((*it).isEmpty())
                continue;
            QString h((*it));
            while (h.length()>0 && h[0]=='<') {
                h.remove(0,1);
            }
            while (h.length()>0 && h[h.length()-1]=='>') {
                h.remove(h.length()-1,1);
            }
            if (h.isEmpty()) continue;
            nsize = strlen(h.latin1());
            /* yes! must be malloc! */
            c_reply = (char*)malloc( (nsize+1)*sizeof(char));
            memset(c_reply,0,nsize+1);
            memcpy(c_reply,h.latin1(),nsize);
            clist_append(in_reply_to,c_reply);
            odebug << "In reply to: " << c_reply << "" << oendl; 
        }
    }

    if (res) {
        fields = mailimf_fields_new_with_data( from, sender, reply, to, cc, bcc,
                                           in_reply_to, NULL, subject );
        if ( fields == NULL ) {
            odebug << "Error creating mailimf fields" << oendl; 
            res = 0;
        }
    }
    if (res) xmailer = mailimf_field_new_custom( strdup( "User-Agent" ),
                                        strdup( USER_AGENT ) );
    if ( xmailer == NULL ) {
        res = 0;
    } else {
        err = mailimf_fields_add( fields, xmailer );
        if ( err != MAILIMF_NO_ERROR ) {
            res = 0;
        }
    }
    if (!res ) {
        if (xmailer) {
            mailimf_field_free( xmailer );
            xmailer = NULL;
        }
        if (fields) {
            mailimf_fields_free( fields );
            fields = NULL;
        } else {
            if (reply)
                mailimf_address_list_free( reply );
            if (bcc)
                mailimf_address_list_free( bcc );
            if (cc)
                mailimf_address_list_free( cc );
            if (to)
                mailimf_address_list_free( to );
            if (fromBox) {
                mailimf_mailbox_free( fromBox );
            } else if (from) {
                mailimf_mailbox_list_free( from );
            }
            if (sender) {
                mailimf_mailbox_free( sender );
            }
            if (subject) {
                free( subject );
            }
        }
    }
    return fields;
}

mailmime *Generatemail::createMimeMail(const Opie::Core::OSmartPointer<Mail> &mail ) {
    mailmime *message, *txtPart;
    mailimf_fields *fields;
    int err;

    fields = createImfFields( mail );
    if ( fields == NULL )
        goto err_free;

    message = mailmime_new_message_data( NULL );
    if ( message == NULL )
        goto err_free_fields;

    mailmime_set_imf_fields( message, fields );

    txtPart = buildTxtPart( mail->getGB2312Message() ) /* np1501 */;

    if ( txtPart == NULL )
        goto err_free_message;

    err = mailmime_smart_add_part( message, txtPart );
    if ( err != MAILIMF_NO_ERROR )
        goto err_free_txtPart;

    addFileParts( message, mail->getAttachments() );

    return message;         // Success :)

err_free_txtPart:
    mailmime_free( txtPart );
err_free_message:
    mailmime_free( message );
err_free_fields:
    mailimf_fields_free( fields );
err_free:
    odebug << "createMimeMail: error" << oendl; 

    return NULL;            // Error :(
}

clist *Generatemail::createRcptList( mailimf_fields *fields ) {
    clist *rcptList;
    mailimf_field *field;

    rcptList = esmtp_address_list_new();

    field = getField( fields, MAILIMF_FIELD_TO );
    if ( field && (field->fld_type == MAILIMF_FIELD_TO)
            && field->fld_data.fld_to->to_addr_list ) {
        addRcpts( rcptList, field->fld_data.fld_to->to_addr_list );
    }

    field = getField( fields, MAILIMF_FIELD_CC );
    if ( field && (field->fld_type == MAILIMF_FIELD_CC)
            && field->fld_data.fld_cc->cc_addr_list ) {
        addRcpts( rcptList, field->fld_data.fld_cc->cc_addr_list );
    }

    field = getField( fields, MAILIMF_FIELD_BCC );
    if ( field && (field->fld_type == MAILIMF_FIELD_BCC)
            && field->fld_data.fld_bcc->bcc_addr_list ) {
        addRcpts( rcptList, field->fld_data.fld_bcc->bcc_addr_list );
    }

    return rcptList;
}
