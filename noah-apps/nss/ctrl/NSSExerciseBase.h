#ifndef NSSEXERCISEBASE_H
#define NSSEXERCISEBASE_H

#include <qpixmap.h>
#include <qstring.h>
#include <qwidget.h>

class NSSPushButton;
class NSSScoreWidget;
class NSSStateWidget;

// What all kinds of questions have in common.
class NSSExerciseBase : public QWidget
{
    Q_OBJECT
public:
    enum State { NOTDONE, TIPS, FINISHED };
    enum { RIGHT, HALFRIGHT, WRONG };       // m_result

    NSSExerciseBase( QWidget *parent );
    ~NSSExerciseBase();

    virtual void setContent( void *data ) = 0;
    virtual void setStat( int state );
    virtual void setExamWidth( int width );
    virtual void setOriginalScore( unsigned char score ) { m_fullScore = score; }
    virtual void setAnwserstring( const QString &answer ) { m_answer = answer; }
    virtual void setCatalog( const QString &catalog );
    virtual void setParseText( const QString &answer, const QString &parse, int type );
    virtual void setUserAnswer( const QString &answer ) { m_userAnswer = answer; }
    virtual int calculateScore();
    virtual void setExamEnabled( bool on );
    virtual void saveAnswerFile();

    void setFileaName( const QString &file );
    void setScore( int score );
    void setSaveError( bool on );
    void setShowCollectButton( bool on );
    void addToErrorFile( bool right );
    void addToCollect();
    State getState() const { return m_state; }
    void changeCollectBtState( bool collected );

    int             m_reserved;
    NSSScoreWidget *m_pScore;
    NSSPushButton  *m_pCollect;
    NSSStateWidget *m_pState;
    int             m_type;             // NSSTestType
    State           m_state;
    int             m_mode;             // 1: the answers count
    int             m_result;
    QWidget        *m_pContent;
    QString         m_path;             // of the exercise
    QString         m_fileName;
    QString         m_catalog;          // the numbers of the directories, "/1/2/3"
    unsigned int    m_bookId;
    int             m_subject;
    QString         m_answer;
    QString         m_userAnswer;
    QString         m_parseAnswer;
    QString         m_parse;
    unsigned char   m_fullScore;
    bool            m_bSaveError;
    bool            m_bCollected;
    unsigned char   m_score;
    int             m_parseType;

signals:
    void subjectiveQScore( int );
    void needSaveAnswer();
    void stateChanged( int );
    void showInputMethod( int );

private slots:
    void clickedcollect();
    void getSubjectiveScore( int score, int type );
    void questionNeedAnswer();

protected:
    virtual void resizeEvent( QResizeEvent *e );
    virtual bool eventFilter( QObject *o, QEvent *e );
    NSSStateWidget *CreateStateWidget();

private:
    void initUI();
};

#endif
