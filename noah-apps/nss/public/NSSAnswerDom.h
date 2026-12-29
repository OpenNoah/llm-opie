#ifndef NSSANSWERDOM_H
#define NSSANSWERDOM_H

#include <qdom.h>
#include <qlist.h>
#include <qstring.h>

// The answer to one question.
struct ExamAnswer
{
    ExamAnswer()
    {
        file = "";
        path = "";
        directory = "";
        id = 0;
        type = 0;
        time = 0;
        state = 0;
        text = "";
        answer = "";
        score = 0;
    }

    QString file;           // the package
    QString path;           // the exercise in it
    QString directory;      // the question in the exercise
    int     id;
    int     type;           // where it was answered, NSSIntoType
    int     state;          // 2: finished
    int     time;
    int     score;
    QString text;
    QString answer;
};

// What is kept for a whole exercise.
struct ExamPath
{
    QString path;
    int     state;
    int     time;
    int     score;
    int     examCount;
};

// The answers of a package, a XML file: savedocument/answer/path/sub
class NSSAnswerDom
{
public:
    NSSAnswerDom( QString file );
    ~NSSAnswerDom();

    bool openFile( QString file );
    bool loadAnswer();
    bool saveAnswer();

    bool addAnswerItem( ExamAnswer answer );
    bool saveAllAnswerList( bool each );
    bool getAnswerItem( ExamAnswer &answer );
    int getAnswerScore( QString path );
    int getPathScore( const QString &path );
    bool delAnswerItemPath( ExamAnswer answer );
    bool delAnswerItem( ExamAnswer answer );
    bool delPath( QString path );
    bool delAll();

    bool isFinished( QString path );
    bool getPathItem( ExamPath &item );
    bool addPathItem( ExamPath &item );
    int getInfoId( QString path );
    bool addInfoId( QString path, int id );
    QString getRawList( QString path, QString directory );
    bool addRawList( QString path, QString directory, QString list );
    int getReadNumber( QString path, QString directory );
    bool addReadNumber( QString path, QString directory, int number );

    static QList<ExamAnswer> allAnswerList;     // not written yet

private:
    QDomNode loadRootNode();
    QDomNode loadAnswerNode( QDomNode root );
    QDomNode loadPathNode( QDomNode answer, QString path );
    QDomElement createRootNode();
    QDomElement createAnswerNode( QDomNode root );
    QDomElement createPathNode( QDomNode answer, QString path );
    void addSubElement( QDomNode path, ExamAnswer answer );

    QDomDocument m_doc;
    QString      m_fileName;
    QString      m_bookFile;
};

#endif
