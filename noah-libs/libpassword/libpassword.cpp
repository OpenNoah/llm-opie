#include <qdatastream.h>
#include <qfile.h>
#include "libpassword.h"
#include "mainwidget.h"

static const QString configPath = "/Settings/password/";
static const QString configFile = "password.ini";

// Coding and decoding are the same.
void decodePassword( QString &password )
{
    const char *s = password.latin1();
    // RE: vendor bug: one byte with the value length + 1, not length + 1 bytes: writes behind the
    // block (works for the 6 characters that are allowed)
#ifdef __mips__
    char *d = new char( password.length() + 1 );
#else
    char *d = new char[password.length() + 1];
#endif
    for ( int i = 0; s[i]; i++ )
        d[i] = 0xaa - s[i];
    d[password.length()] = 0;
    password = d;
#ifdef __mips__
    delete d;
#else
    delete [] d;
#endif
}

// The password of a kind, "": none. The file has them one after another.
QString initPassword( T_PasswordType type )
{
    QString password;
    QFile file( configPath + configFile );
    if ( file.exists() ) {
        if ( file.open( IO_ReadOnly ) ) {
            QDataStream stream( &file );
            for ( int i = 0; i <= type; i++ )
                stream >> password;
            decodePassword( password );
            file.close();
        } else
            password = "";
    } else
        password = "";
    return password;
}

bool judgePassword( T_PasswordType type, QWidget *parent )
{
    QString password = initPassword( type );
    if ( password == "" )
        return TRUE;
    mainWidget::MainWidget w( type, password, parent );
    return w.exec( FALSE ) == QDialog::Accepted;
}
