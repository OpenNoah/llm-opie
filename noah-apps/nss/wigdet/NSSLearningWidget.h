#ifndef NSSLEARNINGWIDGET_H
#define NSSLEARNINGWIDGET_H

#include <iostream>
#include <qdatetime.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qwidget.h>
#include "NSSTester.h"

class MyCDQLabel;
class NSSDriver;
class NSSPushButton;
class QTimer;

// One thing to learn with, for setContent()
struct MLLearningContent
{
    MLLearningContent()
    {
        type = 0;
        path = "";
        labFile = "";
        addr = "";
        name = "";
        describe = "";
        title = "";
    }

    int     type;       // NSSLearningWidget::Type
    QString path;       // in the directories of the package, by numbers
    QString labFile;    // argument for the laboratory programs; for a text the name of its section
    QString addr;       // number of the file in the package
    QString name;
    QString describe;
    QString title;      // shown instead of the name
};

// A picture button with two lines of text that opens a film, a program or an exercise.
class NSSLearningWidget : public QWidget
{
    Q_OBJECT
public:
    enum Type {
        VIDEO = 1, FLASH, COURSEWARE, TEXTBOOK, SKETCHPAD, WORDGAME, REPEATER, PHYSICS, CHEMISTRY, EXERCISE, EXAMINATION,
        NOPICTURE, MOREEXERCISE, GUIDE
    };

    NSSLearningWidget( NSSDriver *driver, int type, int big, QWidget *parent = 0 );
    ~NSSLearningWidget();

    void setContent( void *item );
    void addIntegral( int minutes );

    static bool m_runap;        // one program at a time

public slots:
    void loadProject();
    void JifenFun();
    void setBtnSign();

private:
    void initUI();
    QString saveDmsFile( QString text );
    // RE: not called, names free
    QStringList getParts( QString text, const QString &begin, const QString &end );
    QString getAVXFile();
    QString breakText( const QString &text, int count );

    NSSPushButton    *m_pButton;
    NSSExerciseResult m_result;
    int               m_big;
    int               m_type;
    QString           m_path;
    QString           m_labFile;
    QString           m_addr;
    QString           m_name;
    QString           m_title;
    MyCDQLabel       *m_pName;
    MyCDQLabel       *m_pDescribe;
    NSSDriver        *m_pDriver;
    QString           m_desktop;    // the program that was started
    QTime             m_time;
    QTimer           *m_pProgramTimer;
    QString           m_film;
    int               m_subject;
    QString           m_kind;
    QString           m_key;
    QString           m_caption;
    int               m_bookId;
    QTimer           *m_pButtonTimer;
};

#endif
