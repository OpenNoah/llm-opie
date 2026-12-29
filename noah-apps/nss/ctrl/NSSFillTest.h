#ifndef NSSFILLTEST_H
#define NSSFILLTEST_H

#include <qframe.h>
#include <qlineedit.h>
#include <qlist.h>
#include <qstringlist.h>
#include "NSSExerciseBase.h"
#include "NSSFillLineEdit.h"

class MyCDQLabel;
class NSSPushButton;

// Words into the gaps of a text.
class NSSFillTest : public NSSExerciseBase
{
    Q_OBJECT
public:
    NSSFillTest( QWidget *parent );
    ~NSSFillTest();

    virtual void setContent( void *data );
    virtual void setUserAnswer( const QString &answer );
    virtual int calculateScore();
    virtual void setExamEnabled( bool on );
    void setLineEditText( int id, QString text );

public slots:
    void delWord();
    void handShow();
    void getAnswer();
    void getState( int state );

private:
    void initUI();

    QList<NSSFillLineEdit> m_edits;
    MyCDQLabel            *m_pText;
    NSSFillLineEdit       *m_pEdit;     // the one whose button was pressed
    QStringList            m_words;     // the solution
};

#endif
