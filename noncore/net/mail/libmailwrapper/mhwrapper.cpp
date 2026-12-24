#include "mhwrapper.h"
#include "mailtypes.h"
#include "mailwrapper.h"
#include <libetpan/libetpan.h>
#include <qdir.h>
#include <qmessagebox.h>
#include <stdlib.h>
#include <qpe/global.h>
#include <opie2/oprocess.h>
#include <opie2/odebug.h>
#ifdef NOAH_HOST_PORT
/* libetpan opens the folders: MHPath is the host's, in the host's UTF-8 */
#include <qfile.h>
#define local8Bit utf8
#define fromLocal8Bit fromUtf8
#endif

using namespace Opie::Core;
// np1501: the folder names are in the local character set everywhere here, was latin1()
MHwrapper::MHwrapper(const QString & mbox_dir,const QString&mbox_name)
    : Genericwrapper(),MHPath(mbox_dir),MHName(mbox_name)
{
    if (MHPath.length()>0) {
        if (MHPath[MHPath.length()-1]=='/') {
            MHPath=MHPath.left(MHPath.length()-1);
        }
        odebug << MHPath << oendl;
#ifdef NOAH_HOST_PORT
        MHPath = QString::fromUtf8(QFile::encodeName(MHPath));
#endif
        QDir dir(MHPath);
        if (!dir.exists()) {
            dir.mkdir(MHPath);
        }
        init_storage();
    }
}

void MHwrapper::init_storage()
{
    int r;
    QString pre = MHPath;
    if (!m_storage) {
        m_storage = mailstorage_new(NULL);
        r = mh_mailstorage_init(m_storage,(char*)pre.local8Bit().data(),0,0,0);
        if (r != MAIL_NO_ERROR) {
            odebug << "error initializing storage" << oendl;
            mailstorage_free(m_storage);
            m_storage = 0;
            return;
        }
    }
    r = mailstorage_connect(m_storage);
    if (r!=MAIL_NO_ERROR) {
        odebug << "error connecting storage" << oendl;
        mailstorage_free(m_storage);
        m_storage = 0;
    }
}

void MHwrapper::clean_storage()
{
    if (m_storage) {
        mailstorage_disconnect(m_storage);
        mailstorage_free(m_storage);
        m_storage = 0;
    }
}

MHwrapper::~MHwrapper()
{
    clean_storage();
}

void MHwrapper::listMessages(const QString & mailbox, QValueList<Opie::Core::OSmartPointer<RecMail> > &target )
{
    init_storage();
    if (!m_storage) {
        return;
    }
    QString f = buildPath(mailbox);
    int r = mailsession_select_folder(m_storage->sto_session,(char*)f.local8Bit().data());
    if (r!=MAIL_NO_ERROR) {
        odebug << "listMessages: error selecting folder!" << oendl;
        return;
    }
    parseList(target,m_storage->sto_session,f);
    Global::statusMessage(tr("Mailbox has %1 mail(s)").arg(target.count()));
}

#ifdef NOAH_HOST_PORT
/* The folders below path (whose own name is not listed), parents first. */
static void addFolders(QStringList &l, const QString &path)
{
    QDir d(path);
    d.setFilter(QDir::Dirs|QDir::NoSymLinks);
    for (unsigned i = 0; i < d.count(); ++i) {
        if (d[i][0] == '.')
            continue;
        l.append(path+"/"+d[i]);
        addFolders(l,path+"/"+d[i]);
    }
}
#endif

QValueList<Opie::Core::OSmartPointer<Folder> >* MHwrapper::listFolders()
{
    QValueList<Opie::Core::OSmartPointer<Folder> >* folders = new QValueList<Opie::Core::OSmartPointer<Folder> >();
    /* this is needed! */
    if (m_storage) mailstorage_disconnect(m_storage);
    init_storage();
    if (!m_storage) {
        return folders;
    }
#ifdef NOAH_HOST_PORT
    /* libetpan 1.9.4 frees the names it lists */
    QStringList names(MHPath);
    addFolders(names,MHPath);
    for (QStringList::Iterator it = names.begin(); it != names.end(); ++it)
        folders->append(new MHFolder((*it).mid(MHPath.length()),MHPath));
#else
    mail_list*flist = 0;
    clistcell*current=0;
    int r = mailsession_list_folders(m_storage->sto_session,NULL,&flist);
    if (r != MAIL_NO_ERROR || !flist) {
        odebug << "error getting folder list" << oendl;
        return folders;
    }
    for (current=clist_begin(flist->mb_list);current!=0;current=clist_next(current)) {
        QString t = QString::fromLocal8Bit((char*)current->data); // np1501
        t.replace(0,MHPath.length(),"");
        folders->append(new MHFolder(t,MHPath));
    }
    mail_list_free(flist);
#endif
    return folders;
}

void MHwrapper::deleteMail(const RecMailP&mail)
{
    init_storage();
    if (!m_storage) {
        return;
    }
    int r = mailsession_select_folder(m_storage->sto_session,(char*)mail->getMbox().local8Bit().data());
    if (r!=MAIL_NO_ERROR) {
        odebug << "error selecting folder!" << oendl;
        return;
    }
    r = mailsession_remove_message(m_storage->sto_session,mail->getNumber());
    if (r != MAIL_NO_ERROR) {
        odebug << "error deleting mail" << oendl;
    }
}

void MHwrapper::answeredMail(const RecMailP&)
{
}

RecBodyP MHwrapper::fetchBody( const RecMailP &mail )
{
    RecBodyP body = new RecBody();
    init_storage();
    if (!m_storage) {
        return body;
    }
    mailmessage * msg;
    char*data=0;

    /* mail should hold the complete path! */
    int r = mailsession_select_folder(m_storage->sto_session,(char*)mail->getMbox().local8Bit().data());
    if (r != MAIL_NO_ERROR) {
        return body;
    }
    r = mailsession_get_message(m_storage->sto_session, mail->getNumber(), &msg);
    if (r != MAIL_NO_ERROR) {
        odebug << "Error fetching mail " << mail->getNumber() << "" << oendl;
        return body;
    }
    body = parseMail(msg);
    mailmessage_fetch_result_free(msg,data);
    return body;
}

void MHwrapper::mbox_progress( size_t current, size_t maximum )
{
    odebug << "MH " << (uint)current << " von " << (uint)maximum << "" << oendl;
}

QString MHwrapper::buildPath(const QString&p)
{
    QString f="";
    if (p.length()==0||p=="/")
        return MHPath;
    if (!p.startsWith(MHPath)) {
        f+=MHPath;
    }
    if (!p.startsWith("/")) {
        f+="/";
    }
    f+=p;
    return f;
}

int MHwrapper::createMbox(const QString&folder,const FolderP&pfolder,const QString&,bool )
{
    init_storage();
    if (!m_storage) {
        return 0;
    }
    QString f;
    if (!pfolder) {
        // toplevel folder
        f  = buildPath(folder);
    } else {
        f = pfolder->getName();
        f+="/";
        f+=folder;
    }
    odebug << f << oendl;
    int r = mailsession_create_folder(m_storage->sto_session,(char*)f.local8Bit().data());
    if (r != MAIL_NO_ERROR) {
        odebug << "error creating folder " << r << "" << oendl;
        return 0;
    }
    odebug << "Folder created" << oendl;
    return 1;
}

void MHwrapper::storeMessage(const char*msg,size_t length, const QString&Folder)
{
    init_storage();
    if (!m_storage) {
        return;
    }
    QString f = buildPath(Folder);
    int r = mailsession_select_folder(m_storage->sto_session,(char*)f.local8Bit().data());
    if (r!=MAIL_NO_ERROR) {
        odebug << "error selecting folder!" << oendl;
        return;
    }
    r = mailsession_append_message(m_storage->sto_session,(char*)msg,length);
    if (r!=MAIL_NO_ERROR) {
        odebug << "error storing mail:" << r << oendl;
    }
    return;
}

encodedString* MHwrapper::fetchRawBody(const RecMailP&mail)
{
    encodedString*result = 0;
    init_storage();
    if (!m_storage) {
        return result;
    }
    mailmessage * msg = 0;
    char*data=0;
    size_t size;
    int r = mailsession_select_folder(m_storage->sto_session,(char*)mail->getMbox().local8Bit().data());
    if (r!=MAIL_NO_ERROR) {
        odebug << "error selecting folder!" << oendl;
        return result;
    }
    r = mailsession_get_message(m_storage->sto_session, mail->getNumber(), &msg);
    if (r != MAIL_NO_ERROR) {
        Global::statusMessage(tr("Error fetching mail %i").arg(mail->getNumber()));
        return 0;
    }
    r = mailmessage_fetch(msg,&data,&size);
    if (r != MAIL_NO_ERROR) {
        Global::statusMessage(tr("Error fetching mail %i").arg(mail->getNumber()));
        if (msg) mailmessage_free(msg);
        return 0;
    }
    result = new encodedString(data,size);
    if (msg) mailmessage_free(msg);
    return result;
}

void MHwrapper::deleteMails(const QString & mailbox,const QValueList<RecMailP> &target)
{
    QString f = buildPath(mailbox);
    int r = mailsession_select_folder(m_storage->sto_session,(char*)f.local8Bit().data());
    if (r!=MAIL_NO_ERROR) {
        odebug << "deleteMails: error selecting folder!" << oendl;
        return;
    }
    QValueList<RecMailP>::ConstIterator it;
    for (it=target.begin(); it!=target.end();++it) {
        r = mailsession_remove_message(m_storage->sto_session,(*it)->getNumber());
        if (r != MAIL_NO_ERROR) {
            odebug << "error deleting mail" << oendl;
            break;
        }
    }
}

int MHwrapper::deleteAllMail(const FolderP&tfolder)
{
    init_storage();
    if (!m_storage) {
        return 0;
    }
    int res = 1;
    if (!tfolder) return 0;
    int r = mailsession_select_folder(m_storage->sto_session,(char*)tfolder->getName().local8Bit().data());
    if (r!=MAIL_NO_ERROR) {
        odebug << "error selecting folder!" << oendl;
        return 0;
    }
    mailmessage_list*l=0;
    r = mailsession_get_messages_list(m_storage->sto_session,&l);
    if (r != MAIL_NO_ERROR) {
        odebug << "Error message list" << oendl;
        res = 0;
    }
    unsigned j = 0;
    for(unsigned int i = 0 ; l!= 0 && res==1 && i < carray_count(l->msg_tab) ; ++i) {
        mailmessage * msg;
        msg = (mailmessage*)carray_get(l->msg_tab, i);
        j = msg->msg_index;
        r = mailsession_remove_message(m_storage->sto_session,j);
        if (r != MAIL_NO_ERROR) {
            Global::statusMessage(tr("Error deleting mail %1").arg(i+1));
            res = 0;
            break;
        }
    }
    if (l) mailmessage_list_free(l);
    return res;
}

int MHwrapper::deleteMbox(const FolderP&tfolder)
{
    init_storage();
    if (!m_storage) {
        return 0;
    }
    if (!tfolder) return 0;
    if (tfolder->getName()=="/" || tfolder->getName().isEmpty()) return 0;

    int r = mailsession_delete_folder(m_storage->sto_session,(char*)tfolder->getName().local8Bit().data());

    if (r != MAIL_NO_ERROR) {
        odebug << "error deleting mail box" << oendl;
        return 0;
    }
    // np1501: with a message for the user, and without OProcess
#ifdef __mips__
    // Vendor bug: the folder name goes to the shell as it is
    char cmd[256];
    memset(cmd,0,sizeof(cmd));
    sprintf(cmd,"rm -rf %s",(const char*)tfolder->getName().local8Bit());
    int err = system(cmd);
#elif defined(NOAH_HOST_PORT)
    /* never a command: the name can be one like "/home" (it is that of the
       folder below MHPath) */
    int err = 0;
    QString path = MHPath+"/"+tfolder->getName();
    if (tfolder->getName().find("..")<0) {
        QDir d(path);
        d.setFilter(QDir::Files|QDir::Hidden|QDir::NoSymLinks);
        for (unsigned i = 0; i < d.count(); ++i)
            d.remove(d[i]);
        if (d.exists() && !d.rmdir(path))
            err = -1;
    }
#else
    OProcess process;
    process << "rm" << "-rf" << "--" << (const char*)tfolder->getName().local8Bit();
    int err = process.start(OProcess::Block) ? 0 : -1;
#endif
    if (err == -1) {
        QMessageBox::warning( 0, tr("Error"), tr("err delete folder"), tr("Ok") );
    } else {
        QMessageBox::warning( 0, tr("sucess"), tr("success delete folder"), tr("Ok") );
    }
    odebug << "mail box deleted" << oendl;
    return 1;
}

void MHwrapper::processEnded(OProcess *p)
{
    if (p) delete p;
}

void MHwrapper::oprocessStderr(OProcess*, char *buffer, int )
{
    QString lineStr = buffer;
    QMessageBox::warning( 0, tr("Error"), lineStr ,tr("Ok") );
    removeMboxfailed = true;
}

void MHwrapper::statusFolder(folderStat&target_stat,const QString & mailbox)
{
    init_storage();
    if (!m_storage) {
        return;
    }
    target_stat.message_count = 0;
    target_stat.message_unseen = 0;
    target_stat.message_recent = 0;
    QString f = buildPath(mailbox);
    int r = mailsession_status_folder(m_storage->sto_session,(char*)f.local8Bit().data(),&target_stat.message_count,
            &target_stat.message_recent,&target_stat.message_unseen);
    if (r != MAIL_NO_ERROR) {
        Global::statusMessage(tr("Error retrieving status"));
    }
}

MAILLIB::ATYPE MHwrapper::getType()const
{
    return MAILLIB::A_MH;
}

const QString&MHwrapper::getName()const
{
    return MHName;
}
void MHwrapper::mvcpMail(const RecMailP&mail,const QString&targetFolder,AbstractMail*targetWrapper,bool moveit)
{
    init_storage();
    if (!m_storage) {
        return;
    }
    if (targetWrapper != this) {
        odebug << "Using generic" << oendl;
        Genericwrapper::mvcpMail(mail,targetFolder,targetWrapper,moveit);
        return;
    }
    odebug << "Using internal routines for move/copy" << oendl;
    QString tf = buildPath(targetFolder);
    int r = mailsession_select_folder(m_storage->sto_session,(char*)mail->getMbox().local8Bit().data());
    if (r != MAIL_NO_ERROR) {
        odebug << "Error selecting source mailbox" << oendl;
        return;
    }
    if (moveit) {
        mailsession_move_message(m_storage->sto_session,mail->getNumber(),(char*)tf.local8Bit().data());
    } else {
        mailsession_copy_message(m_storage->sto_session,mail->getNumber(),(char*)tf.local8Bit().data());
    }
    // Vendor bug: the result of moving and copying is not kept, here and in mvcpAllMails()
    if (r != MAIL_NO_ERROR) {
        odebug << "Error copy/moving mail internal (" << r << ")" << oendl;
    }
}

void MHwrapper::mvcpAllMails(const FolderP&fromFolder,
    const QString&targetFolder,AbstractMail*targetWrapper,bool moveit)
{
    init_storage();
    if (!m_storage) {
        return;
    }
    if (targetWrapper != this) {
        odebug << "Using generic" << oendl;
        Genericwrapper::mvcpAllMails(fromFolder,targetFolder,targetWrapper,moveit);
        return;
    }
    if (!fromFolder) return;
    int r = mailsession_select_folder(m_storage->sto_session,(char*)fromFolder->getName().local8Bit().data());
    if (r!=MAIL_NO_ERROR) {
        odebug << "error selecting source folder!" << oendl;
        return;
    }
    QString tf = buildPath(targetFolder);
    mailmessage_list*l=0;
    r = mailsession_get_messages_list(m_storage->sto_session,&l);
    if (r != MAIL_NO_ERROR) {
        odebug << "Error message list" << oendl;
    }
    unsigned j = 0;
    for(unsigned int i = 0 ; l!= 0 && i < carray_count(l->msg_tab) ; ++i) {
        mailmessage * msg;
        msg = (mailmessage*)carray_get(l->msg_tab, i);
        j = msg->msg_index;
        if (moveit) {
            mailsession_move_message(m_storage->sto_session,j,(char*)tf.local8Bit().data());
        } else {
            mailsession_copy_message(m_storage->sto_session,j,(char*)tf.local8Bit().data());
        }
        if (r != MAIL_NO_ERROR) {
            odebug << "Error copy/moving mail internal (" << r << ")" << oendl;
            break;
        }
    }
    if (l) mailmessage_list_free(l);
}
