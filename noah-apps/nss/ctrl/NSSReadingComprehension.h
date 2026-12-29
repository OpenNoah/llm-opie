#ifndef NSSREADINGCOMPREHENSION_H
#define NSSREADINGCOMPREHENSION_H

#include <qlist.h>
#include "NSSExerciseBase.h"

class QVBoxLayout;
class MyCDQLabel;
class NSSLinkLabel;

// A text with several questions.
class NSSReadingComprehension : public NSSExerciseBase
{
public:
    NSSReadingComprehension( QWidget *parent );
    ~NSSReadingComprehension();

    virtual void setContent( void *data );
    virtual void setStat( int ) {}
    virtual void setExamWidth( int width );

private:
    void initUI();

    MyCDQLabel            *m_pText;
    QVBoxLayout           *m_pLayout;
    NSSLinkLabel          *m_pToQuestions;
    NSSLinkLabel          *m_pToText;
    QList<NSSExerciseBase> m_questions;
};

#endif
