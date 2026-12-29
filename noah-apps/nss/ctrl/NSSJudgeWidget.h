#ifndef NSSJUDGEWIDGET_H
#define NSSJUDGEWIDGET_H

#include "NSSExerciseBase.h"

class QButtonGroup;
class MyCDQLabel;

// Right or wrong?
class NSSJudgeWidget : public NSSExerciseBase
{
    Q_OBJECT
public:
    NSSJudgeWidget( QWidget *parent, bool english );
    ~NSSJudgeWidget();

    virtual void setContent( void *data );
    virtual void setUserAnswer( const QString &answer );
    virtual int calculateScore();
    virtual void setExamEnabled( bool on );
    void setParse( const QString &answer, const QString &parse );

private slots:
    void groupClicked( int id );

private:
    void init();
    void setSelectedBtn( QString answer );

    MyCDQLabel   *m_pTitle;
    QButtonGroup *m_pGroup;
    bool          m_bEnglish;       // T and F
};

#endif
