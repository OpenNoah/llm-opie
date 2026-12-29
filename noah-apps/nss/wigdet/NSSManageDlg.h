#ifndef NSSMANAGEDLG_H
#define NSSMANAGEDLG_H

#include <iostream>
#include <qlabel.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qvaluelist.h>
#include "NSSQDialog.h"
#include "NSSTester.h"

class MyShowLabel;
class NSSDriver;
class NSSPushButton;
class NSSTrainBtn;

// The questions of an exercise and what the user got for them.
class NSSManageDlg : public NSSQDialog
{
    Q_OBJECT
public:
    NSSManageDlg( int mode, NSSDriver *driver, int reserved = 0, QWidget *parent = 0, const char *name = 0 );
    ~NSSManageDlg();

    NSSExerciseResult m_result;

private slots:
    void loadSubInfo();
    void startDoExercise();
    void clearExerciseNote();
    void closeDlg();
    void getTesterData();

private:
    void clear();
    void initUI();
    void readlibInfo();
    void readAnswerInfo();
    void initState();
    void setPowerText( QString text );
    void setGradeCue( int score );
    void setErrorCue( bool errors, bool done );     // RE: not called, name free

    QLabel             *m_pCue;
    int                 m_reserved1;
    NSSPushButton      *m_pStart;
    NSSPushButton      *m_pClear;
    MyShowLabel        *m_pMedal;
    QList<NSSTrainBtn>  m_buttons;
    int                 m_count;
    int                 m_fullScore;
    int                 m_state;        // 2: all done
    int                *m_pStates;      // NSSTrainBtn::State
    int                 m_mode;         // NSSTester::Mode
    NSSDriver          *m_pDriver;
    NSSTester          *m_pTester;
    int                 m_bookId;
    QString             m_file;
    QString             m_path;
    QValueList<int>     m_scores;       // full points of the questions
};

// The number of a question with a sign for how it was answered
class NSSTrainBtn : public QLabel
{
    Q_OBJECT
public:
    enum State { RIGHT, HALFRIGHT, WRONG, NOTDONE };

    NSSTrainBtn( QWidget *parent = 0, const char *name = 0 );

    void setIndexAndState( int index, int state );

signals:
    void clicked();

protected:
    virtual void drawContents( QPainter *p );
    virtual void mousePressEvent( QMouseEvent *e );
    virtual void mouseReleaseEvent( QMouseEvent *e );

private:
    QPixmap getStateToPix( int state );

    int     m_index;
    int     m_state;
    bool    m_bPressed;
    QPixmap m_back;
};

#endif
