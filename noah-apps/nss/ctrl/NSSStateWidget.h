#ifndef NSSSTATEWIDGET_H
#define NSSSTATEWIDGET_H

#include <qpixmap.h>
#include <qwidget.h>

class QCheckBox;
class QLabel;
class QVBoxLayout;
class MyCDQLabel;
class MyShowLabel;
class NSSPushButton;

// Below a question: right or wrong, the solution, for free answers the points the user gives.
class NSSStateWidget : public QWidget
{
    Q_OBJECT
public:
    NSSStateWidget( QWidget *parent = 0, const char *name = 0 );
    ~NSSStateWidget();

    void setStatMode( int mode, int result, int score, int type );
    void setParseText( const QString &answer, const QString &parse, int type );
    void setBtnEnabled( bool on );
    void setErrorBookEnabled( bool on );

signals:
    void getScore( int, int );

private slots:
    void setDecScore();
    void setAddScore();
    void enterScore();

private:
    void init();
    void createSubjectiveQCtrl( QWidget *parent );
    void setStateType( int result, QString text, int type );
    void setStateType( int state, int fullScore, int score );

    QPixmap        m_topPixmap;
    QPixmap        m_redPixmap;
    QPixmap        m_greenPixmap;
    QPixmap        m_yellowPixmap;
    QPixmap        m_bluePixmap;
    QPixmap        m_top1Pixmap;
    QPixmap        m_bottomPixmap;
    QPixmap        m_middlePixmap;
    QWidget       *m_pSubjective;       // the line for the points
    QLabel        *m_pResult;
    MyCDQLabel    *m_pParse;
    NSSPushButton *m_pConfirm;
    QLabel        *m_pUnit;
    QLabel        *m_pTop;
    QLabel        *m_pBottom;
    NSSPushButton *m_pDec;
    NSSPushButton *m_pAdd;
    MyShowLabel   *m_pScoreLabel;
    QCheckBox     *m_pToErrorBook;
    QLabel        *m_pScoreText;
    QVBoxLayout   *m_pLayout;
    int            m_fullScore;
    int            m_score;
    bool           m_bNoErrorBook;
};

#endif
