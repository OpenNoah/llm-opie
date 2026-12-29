#ifndef NSSCORRECTIONTEST_H
#define NSSCORRECTIONTEST_H

#include <qcolor.h>
#include <qlabel.h>
#include <qlist.h>
#include "NSSExerciseBase.h"
#include "NSSVerticalLabel.h"

class QHBoxLayout;
class MyCDQLabel;
class NSSManuscriptDlg;
class NSSPushButton;

// Find the errors: a button for each line, the answers are written by hand.
class NSSCorrectionTest : public NSSExerciseBase
{
    Q_OBJECT
public:
    NSSCorrectionTest( QWidget *parent );
    ~NSSCorrectionTest();

    virtual void setContent( void *data );
    virtual void setUserAnswer( const QString &answer );
    virtual void setExamEnabled( bool on );

public slots:
    void handShow();

private:
    void initUI();
    void setButtonImage( NSSPushButton *button, QString file );

    bool                 m_bEnabled;
    QList<NSSPushButton> m_buttons;
    MyCDQLabel          *m_pText;
    NSSPushButton       *m_pButton;     // the one that was tapped
    QHBoxLayout         *m_pLayout;
    NSSManuscriptDlg    *m_pDlg;
    NSSVerticalLabel    *m_pLine;
};

#endif
