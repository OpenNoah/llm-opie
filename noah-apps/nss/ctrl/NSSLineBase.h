#ifndef NSSLINEBASE_H
#define NSSLINEBASE_H

#include <iostream>
#include "NSSExerciseBase.h"

class MyCDQLabel;
class NSSLineWidget;

// Join by lines.
class NSSLineBase : public NSSExerciseBase
{
    Q_OBJECT
public:
    NSSLineBase( int type, QWidget *parent );
    ~NSSLineBase();

    virtual void setContent( void *data );
    virtual void setUserAnswer( const QString &answer );
    virtual int calculateScore();
    virtual void setExamEnabled( bool on );

public slots:
    void setAnswer();

private:
    void initUI();

    int            m_lineType;
    MyCDQLabel    *m_pTitle;
    NSSLineWidget *m_pLines;
};

#endif
