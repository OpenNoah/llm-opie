#ifndef NSSSUBJECTIVETEST_H
#define NSSSUBJECTIVETEST_H

#include <qcolor.h>
#include <qlabel.h>
#include <qlist.h>
#include <qpixmap.h>
#include "NSSExerciseBase.h"

class QVBoxLayout;
class MyCDQLabel;
class NSSManuscriptDlg;
class NSSPushButton;

// Answers written by hand, kept as pictures.
class NSSSubjectiveTest : public NSSExerciseBase
{
    Q_OBJECT
public:
    NSSSubjectiveTest( int kind, QWidget *parent );
    ~NSSSubjectiveTest();

    virtual void setContent( void *data );
    virtual void setUserAnswer( const QString &answer );
    virtual void setExamEnabled( bool on );

public slots:
    void handShow();

private:
    void initUI();
    QStringList getSplitText( const QString &text, const QString &begin, const QString &end );
    void setButtonImage( NSSPushButton *button, QString file );

    int                  m_kind;        // 0: gaps in the text, else one answer
    bool                 m_bEnabled;
    QList<NSSPushButton> m_buttons;
    MyCDQLabel          *m_pText;
    NSSPushButton       *m_pButton;     // the one answer, or the gap that was tapped
    QVBoxLayout         *m_pLayout;
    NSSManuscriptDlg    *m_pDlg;
};

#endif
