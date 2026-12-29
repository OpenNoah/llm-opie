#ifndef NSSMUTISUBJECT_H
#define NSSMUTISUBJECT_H

#include <qcheckbox.h>
#include "NSSExerciseBase.h"

class QButtonGroup;
class QStringList;
class MyCDQLabel;
class NSSAnswerLabel;

// Some of several answers.
class NSSMutiSubject : public NSSExerciseBase
{
    Q_OBJECT
public:
    NSSMutiSubject( QWidget *parent );
    ~NSSMutiSubject();

    virtual void setContent( void *data );
    virtual void setUserAnswer( const QString &answer );
    virtual int calculateScore();
    virtual void setExamEnabled( bool on );

public slots:
    QString getSelectedText();

private slots:
    void btnGroupClicked( int id );
    void setLabelState( int state );

private:
    void initUI();
    void setAnswerText( QString text );
    void setSelectedBtn( const QString &answer );
    void setCheckBoxText( const QStringList &list );

    MyCDQLabel     *m_pTitle;
    QButtonGroup   *m_pGroup;
    NSSAnswerLabel *m_pAnswer;          // in the title
    int             m_labelState;
};

#endif
