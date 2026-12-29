#ifndef BUILDMGR_H
#define BUILDMGR_H

#include <qmultilinedit.h>
#include <qobject.h>
#include <qstring.h>
#include <qtimer.h>
#include "ideproj.h"

// Kinds of a source file
enum { IDE_C = 1, IDE_CPP = 2, IDE_JAVA = 4 };

// Runs the compilers and other commands in a pseudo terminal and shows what they print
class BuildMgr : public QObject
{
    Q_OBJECT
public:
    BuildMgr( QMultiLineEdit *output );
#ifdef NOAH_HOST_PORT
    ~BuildMgr();
#endif

    int biuld( QString file, QString dir, QString opt, uint type );
    int compile( QString file, QString dir, QString opt, uint type );
    int make( QString dir, QString opt, uint type );
    int run( QString dir, QString prog, QString args, uint type );
    int cmd( QString command );
    int hasMakefile( QString dir );
    void tar( IdeProj proj );
    void ipkg( IdeProj proj );
    void retCompileDone();
    void retMakeDone();
    void retCmdDone();

signals:
    void compileDone();
    void makeDone();
    void cmdDone();

public slots:
    void runTimeout();

private:
    int forken( int kind );
#ifdef NOAH_HOST_PORT
    int start( const QString &dir, const QStringList &args );
    void stop();
    void print( const QString &text );
#endif

    class BuildMgrData : public QObject
    {
    public:
        BuildMgrData( QMultiLineEdit *output )
            : QObject( 0, "buildmgrdata" ), m_master( -1 ), m_slave( -1 ), m_pid( -1 ), m_output( output ) {}

        int m_master;
        int m_slave;
        int m_pid;
        QMultiLineEdit *m_output;
        QTimer *m_timer;
#ifdef NOAH_HOST_PORT
        QCString m_rest;    // the begin of a line
#endif
    };

    QString m_command;
    BuildMgrData *m_data;
};

#endif
