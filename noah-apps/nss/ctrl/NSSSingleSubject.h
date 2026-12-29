#ifndef NSSSINGLESUBJECT_H
#define NSSSINGLESUBJECT_H

#include "NSSExerciseBase.h"

class QButtonGroup;
class QStringList;
class MyCDQLabel;
class NSSAnswerLabel;

// One of several answers.
class NSSSingleSubject : public NSSExerciseBase
{
    Q_OBJECT
public:
    NSSSingleSubject( QWidget *parent );
    ~NSSSingleSubject();

    virtual void setContent( void *data );
    virtual void setUserAnswer( const QString &answer );
    virtual int calculateScore();
    virtual void setExamEnabled( bool on );
    QString selected() const;

private slots:
    void groupClicked( int id );
    void setLabelState( int state );

private:
    void initUI();
    void setAnswerText( QString text );
    void setSelectedBtn( QString answer );
    void setRadioBtnText( const QStringList &list );

    MyCDQLabel     *m_pTitle;
    QButtonGroup   *m_pGroup;
    NSSAnswerLabel *m_pAnswer;          // in the title
    int             m_selected;
    int             m_labelState;
};

#endif
