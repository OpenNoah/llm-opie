#ifndef NSSWORDSORTING_H
#define NSSWORDSORTING_H

#include <qlist.h>
#include <qstringlist.h>
#include <qvaluelist.h>
#include "NSSExerciseBase.h"

class QGridLayout;
class QVBoxLayout;
class MyCDQLabel;
class NSSDelLineEdit;
class NSSWordLabel;

// Words that have to be put in order.
class NSSWordSorting : public NSSExerciseBase
{
    Q_OBJECT
public:
    NSSWordSorting( QWidget *parent );
    ~NSSWordSorting();

    virtual void setContent( void *data );
    virtual void setAnwserstring( const QString & ) {}
    virtual void setUserAnswer( const QString &answer );
    virtual int calculateScore();
    virtual void setExamEnabled( bool on );

private slots:
    void clickedWord( int id, bool on );
    void delLastOption();

private:
    void initUI();
    void setWordText();

    MyCDQLabel         *m_pTitle;
    NSSDelLineEdit     *m_pEdit;
    QGridLayout        *m_pGrid;
    QVBoxLayout        *m_pLayout;
    QList<NSSWordLabel> m_labels;
    QValueList<int>     m_order;        // the numbers of the words the user chose
    QStringList         m_words;
};

#endif
