#ifndef NSSSENTENCESORTING_H
#define NSSSENTENCESORTING_H

#include <qlist.h>
#include <qstringlist.h>
#include <qvaluelist.h>
#include "NSSExerciseBase.h"

class QVBoxLayout;
class MyCDQLabel;
class NSSDelLineEdit;
class NSSSentenceParts;

// Sentences that have to be put in order.
class NSSSentenceSorting : public NSSExerciseBase
{
    Q_OBJECT
public:
    NSSSentenceSorting( QWidget *parent );
    ~NSSSentenceSorting();

    virtual void setContent( void *data );
    virtual void setUserAnswer( const QString &answer );
    virtual int calculateScore();
    virtual void setExamEnabled( bool on );

private slots:
    void clickedSentence( int index );
    void delSentence();

private:
    void initUI();
    int getIndexByID( int id );
    QString getText();
    void createUseranswer();

    MyCDQLabel             *m_pTitle;
    QList<NSSSentenceParts> m_parts;
    QValueList<int>         m_order;    // the chosen ones, indexes in m_parts
    NSSDelLineEdit         *m_pEdit;
    QVBoxLayout            *m_pLayout;
    QStringList             m_words;
};

#endif
