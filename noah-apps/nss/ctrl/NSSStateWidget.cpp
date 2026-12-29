#include <iostream>
#include <stdlib.h>
#include <qcheckbox.h>
#include <qfontmetrics.h>
#include <qlabel.h>
#include <qlayout.h>
#include "NSSExerciseBase.h"
#include "NSSLabel.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSStateWidget.h"
#include "mycdqlabel.h"

NSSStateWidget::NSSStateWidget( QWidget *parent, const char *name )
    : QWidget( parent, name )
{
    m_pConfirm = 0;
    m_bNoErrorBook = false;
    m_fullScore = 0;
    m_score = 0;
    m_pScoreLabel = 0;
    m_pToErrorBook = 0;
    m_pDec = 0;
    m_pAdd = 0;
    m_pLayout = 0;
    init();
    setBackgroundColor( white );
}

NSSStateWidget::~NSSStateWidget()
{
}

void NSSStateWidget::init()
{
    m_pSubjective = new QWidget( this );
    m_topPixmap = QPixmap( NSS_PIC( "state_top.png" ) );
    m_bluePixmap = QPixmap( NSS_PIC( "state_bluebg.png" ) );
    m_pSubjective->setBackgroundPixmap( m_topPixmap );
    setFixedWidth( m_topPixmap.width() + 20 );
    m_pSubjective->setFixedHeight( m_topPixmap.height() );
    createSubjectiveQCtrl( m_pSubjective );
    m_pResult = new QLabel( this );
    m_pResult->setAlignment( AlignCenter );
    QPalette pal = m_pResult->palette();
    pal.setColor( QColorGroup::Foreground, white );
    m_pResult->setPalette( pal );
    m_pParse = new MyCDQLabel( this );
    m_pParse->setTextFormat( RichText );
    m_pParse->setBackgroundColor( white );
    m_top1Pixmap = QPixmap( NSS_PIC( "state_top_1.png" ) );
    m_bottomPixmap = QPixmap( NSS_PIC( "state_bot.png" ) );
    m_pTop = new QLabel( this );
    m_pTop->setPixmap( m_top1Pixmap );
    m_pTop->hide();
    m_pBottom = new QLabel( this );
    m_pBottom->setPixmap( m_bottomPixmap );
    m_pBottom->hide();
}

void NSSStateWidget::createSubjectiveQCtrl( QWidget *parent )
{
    m_pScoreText = new QLabel( parent );
    QPalette pal = m_pScoreText->palette();
    pal.setColor( QColorGroup::Foreground, blue );
    m_pScoreText->setPalette( pal );
    m_pScoreText->setBackgroundPixmap( QPixmap( NSS_PIC( "state_top.png" ) ) );
    m_pScoreText->setBackgroundOrigin( ParentOrigin );
    m_pDec = new NSSPushButton( QPixmap( NSS_PIC( "dec.png" ) ), QPixmap( NSS_PIC( "dec_hit.png" ) ), parent );
    m_pScoreLabel = new MyShowLabel( parent );
    m_pAdd = new NSSPushButton( QPixmap( NSS_PIC( "add.png" ) ), QPixmap( NSS_PIC( "add_hit.png" ) ), parent );
    m_pScoreLabel->setBackgroundPixmap( QPixmap( NSS_PIC( "score_bg.png" ) ) );
    m_pUnit = new QLabel( parent );
    m_pUnit->setPalette( pal );
    m_pUnit->setBackgroundPixmap( QPixmap( NSS_PIC( "state_top.png" ) ) );
    m_pUnit->setBackgroundOrigin( ParentOrigin );
    m_pToErrorBook = new QCheckBox( parent );
    m_pToErrorBook->setText( tr( "加入错题本" ) );
    pal.setColor( QColorGroup::Text, red );
    m_pToErrorBook->setPalette( pal );
    if ( !m_topPixmap.isNull() ) {
        m_pToErrorBook->setBackgroundOrigin( ParentOrigin );
        m_pToErrorBook->setBackgroundPixmap( m_topPixmap );
    }
    QPixmap normal( NSS_PIC( "confirm.png" ) );
    QPixmap hit( NSS_PIC( "confirm_hit.png" ) );
    m_pConfirm = new NSSPushButton( normal, hit, parent );
    m_pConfirm->setFixedSize( normal.size() );

    QHBoxLayout *layout = new QHBoxLayout( parent );
    layout->addSpacing( 10 );
    layout->addWidget( m_pScoreText );
    layout->addWidget( m_pDec );
    layout->addWidget( m_pScoreLabel );
    layout->addWidget( m_pAdd );
    layout->addWidget( m_pUnit );
    layout->addSpacing( 10 );
    layout->addWidget( m_pToErrorBook );
    layout->addStretch();
    layout->addWidget( m_pConfirm );
    layout->addSpacing( 10 );
    connect( m_pDec, SIGNAL( clicked() ), this, SLOT( setDecScore() ) );
    connect( m_pAdd, SIGNAL( clicked() ), this, SLOT( setAddScore() ) );
    connect( m_pConfirm, SIGNAL( clicked() ), this, SLOT( enterScore() ) );
}

// mode 0: right or wrong; 1: the solution, before the points; 2: after them
void NSSStateWidget::setStatMode( int mode, int result, int score, int type )
{
    switch ( mode ) {
    case 0:
        m_pResult->show();
        m_pSubjective->hide();
        setStateType( result, "", type );
        break;
    case 1:
        if ( type == 2 ) {
            m_pResult->hide();
            m_pSubjective->show();
            setStateType( 0, result, score );
        } else {
            m_pResult->show();
            m_pSubjective->hide();
            setStateType( result, "", type );
        }
        break;
    case 2:
        if ( type == 2 ) {
            m_pResult->hide();
            m_pSubjective->show();
            setStateType( 1, result, score );
        } else {
            m_pResult->show();
            m_pSubjective->hide();
            setStateType( result, "", type );
        }
        break;
    }
    if ( type == 2 ) {
        if ( !m_pLayout ) {
            m_pLayout = new QVBoxLayout( this );
            m_pLayout->addWidget( m_pTop );
            m_pLayout->addWidget( m_pSubjective );
            m_pLayout->addWidget( m_pParse );
            m_pLayout->addWidget( m_pBottom );
        }
    } else {
        if ( !m_pLayout ) {
            m_pLayout = new QVBoxLayout( this );
            m_pLayout->addWidget( m_pTop );
            m_pLayout->addWidget( m_pResult );
            m_pLayout->addSpacing( 10 );
            m_pLayout->addWidget( m_pParse );
            m_pTop->hide();
        }
    }
}

void NSSStateWidget::setStateType( int result, QString text, int type )
{
    QPixmap pixmap = m_bluePixmap;
    QString message = "";
    QColor color = blue;
    if ( type == 0 ) {
        switch ( result ) {
        case NSSExerciseBase::RIGHT:
            message = "恭喜，答题正确。";
            color = green;
            m_greenPixmap = QPixmap( NSS_PIC( "state_greenbg.png" ) );
            pixmap = m_greenPixmap;
            break;
        case NSSExerciseBase::HALFRIGHT:
            message = "部分正确。";
            color = yellow;
            m_yellowPixmap = QPixmap( NSS_PIC( "state_yellobg.png" ) );
            pixmap = m_yellowPixmap;
            break;
        case NSSExerciseBase::WRONG:
            message = "请对照答案理解一下吧。";
            color = red;
            m_redPixmap = QPixmap( NSS_PIC( "state_redbg.png" ) );
            pixmap = m_redPixmap;
            break;
        }
        QString html = "";
        if ( text.length() == 0 )
            html = QString( "<font color=\"#FFFFFF\">" ) + message + "</font>";
        else
            html = QString( "<font color=\"#FFFFFF\">" ) + text + "</font>";
        m_pResult->setText( tr( html.latin1() ) );
    } else if ( type == 2 ) {
        m_pResult->hide();
        m_pTop->show();
        return;
    }
    if ( pixmap.isNull() )
        m_pResult->setBackgroundColor( color );
    else {
        m_pResult->setBackgroundPixmap( pixmap );
        m_pResult->setFixedSize( pixmap.size() );
    }
}

void NSSStateWidget::setStateType( int state, int fullScore, int score )
{
    m_score = score;
    m_fullScore = fullScore;
    QString text = "评分：本题" + QString::number( fullScore ) + "分，你能得";
    m_pScoreText->setText( tr( text.latin1() ) );
    m_pScoreText->setFixedWidth( QFontMetrics( m_pScoreText->font() ).width( tr( text.latin1() ) ) + 3 );
    m_pScoreLabel->setText( QString::number( score ) );
    m_pUnit->setText( tr( "分" ) );
    m_pUnit->setFixedWidth( QFontMetrics( m_pUnit->font() ).width( tr( "分" ) ) );
    setBtnEnabled( state == 0 );
}

void NSSStateWidget::setParseText( const QString &answer, const QString &parse, int type )
{
    int pos;
    QString answerText = answer;
    pos = answerText.find( '\r' );
    while ( pos != -1 ) {
        answerText.replace( pos, 1, "<br>" );
        pos = answerText.find( '\r' );
    }
    QString parseText = parse;
    pos = parseText.find( '\r' );
    while ( pos != -1 ) {
        parseText.replace( pos, 1, "<br>" );
        pos = parseText.find( '\r' );
    }
    QString text = "";
    if ( answer != "" )
        text += QString( "<font color=\"#FF0000\">" ) + "答案:" + "</font>" + answerText;
    if ( parse != "" )
        text += "<br>" + QString( "<font color=\"#FF0000\">" ) + "解析:" + "</font>" + parseText;
    if ( m_pParse ) {
        if ( type == 2 ) {
            m_middlePixmap = QPixmap( NSS_PIC( "state_mid.png" ) );
            m_pParse->setBackgroundPixmap( m_middlePixmap );
            MyCDQLabel *label = new MyCDQLabel( m_pParse );
            label->setBackgroundOrigin( ParentOrigin );
            label->setBackgroundColor( white );
            label->setBackgroundPixmap( m_middlePixmap );
            label->setTextFormat( RichText );
            label->setMargin( 10 );
            label->setFixedWidth( m_middlePixmap.width() );
            QHBoxLayout *layout = new QHBoxLayout( m_pParse );
            layout->setMargin( 10 );
            layout->addWidget( label );
            label->setText( tr( NSSPublic::setImageContent( text, label ).latin1() ) );
            m_pBottom->show();
        } else {
            MyCDQLabel *label = new MyCDQLabel( m_pParse );
            label->setBackgroundOrigin( ParentOrigin );
            label->setBackgroundColor( white );
            label->setTextFormat( RichText );
            label->setMargin( 10 );
            label->setFixedWidth( m_pResult->width() );
            QHBoxLayout *layout = new QHBoxLayout( m_pParse );
            layout->addWidget( label );
            label->setText( tr( NSSPublic::setImageContent( text, label ).latin1() ) );
            m_pBottom->hide();
        }
    }
    if ( m_bNoErrorBook && m_pToErrorBook )
        m_pToErrorBook->setEnabled( false );
}

void NSSStateWidget::setAddScore()
{
    if ( m_score < m_fullScore ) {
        m_score++;
        if ( m_score == m_fullScore ) {
            if ( m_pToErrorBook ) {
                m_pToErrorBook->setChecked( false );
                m_pToErrorBook->setEnabled( false );
            }
        } else if ( m_pToErrorBook && !m_bNoErrorBook )
            m_pToErrorBook->setEnabled( true );
        m_pScoreLabel->setText( QString::number( m_score ) );
    }
}

void NSSStateWidget::setDecScore()
{
    if ( m_score > 0 ) {
        m_score--;
        if ( m_pToErrorBook && !m_bNoErrorBook )
            m_pToErrorBook->setEnabled( true );
        m_pScoreLabel->setText( QString::number( m_score ) );
    }
}

void NSSStateWidget::enterScore()
{
    bool toErrorBook = false;
    if ( m_pToErrorBook )
        toErrorBook = m_pToErrorBook->isChecked();
    emit getScore( m_score, toErrorBook );
    m_pSubjective->hide();
    m_pTop->show();
}

// Vendor bug: without a parent asks the parent for its class.
// RE: not called.
void NSSStateWidget::setErrorBookEnabled( bool on )
{
    if ( m_pToErrorBook )
        m_pToErrorBook->setEnabled( on );
    m_bNoErrorBook = true;
}

void NSSStateWidget::setBtnEnabled( bool on )
{
    if ( m_pConfirm ) {
        m_pConfirm->setEnabled( on );
        if ( !on ) {
            m_pSubjective->hide();
            m_pTop->show();
        }
    }
    if ( m_pDec )
        m_pDec->setEnabled( on );
    if ( m_pAdd )
        m_pAdd->setEnabled( on );
    if ( m_pToErrorBook ) {
#ifdef __mips__
        if ( !parentWidget() && !parentWidget()->inherits( "NSSExerciseBase" ) )
#else
        if ( !parentWidget() )
#endif
            return;
        if ( ( (NSSExerciseBase *)parentWidget() )->m_bSaveError && on )
            m_pToErrorBook->show();
        else
            m_pToErrorBook->hide();
    }
}
