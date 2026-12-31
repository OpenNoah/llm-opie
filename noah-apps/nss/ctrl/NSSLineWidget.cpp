#include <qfontmetrics.h>
#include <qlayout.h>
#include <qpainter.h>
#include "NSSLineWidget.h"
#include "NSSPublic.h"
#include "NSSThemeHandle.h"

NSSLineWidget::NSSLineWidget( int type, QWidget *parent, const char *name )
    : QWidget( parent, name )
{
    m_type = type;
    initUI();
}

// Vendor bug: the layout and the lines that are left in the list are not deleted.
NSSLineWidget::~NSSLineWidget()
{
    clearAllList();
}

void NSSLineWidget::initUI()
{
    setBackgroundColor( white );
    m_left = QList<NSSLineLabel>();
    m_right = QList<NSSLineLabel>();
    m_lines = QList<NSSLine>();
    m_bEnabled = true;
    m_pLabel = 0;
    m_pLine = 0;
    m_bLeft = false;
    m_bRight = false;
    m_pen.setStyle( SolidLine );
    m_pen.setWidth( 1 );
    m_pen.setColor( blue );
}

// Vendor bug: the pictures of the left column are looked for in the right one.
void NSSLineWidget::setContent( void *data )
{
    STLineTest *test = (STLineTest *)data;
    m_answers = test->answers;
    if ( test->left.count() < test->right.count() )
        m_rows = test->right.count();
    else
        m_rows = test->left.count();
    m_pGrid = new QGridLayout( this, m_rows + 1, 3, 2, 10 );
    for ( uint i = 0; i < test->left.count(); i++ ) {
        NSSLineLabel *label = new NSSLineLabel( 1, this );
        label->setLineWidth( 1 );
#ifdef __mips__
        test->right[i][1] = NSSPublic::setImageContent( test->right[i][1], label );
#else
        test->left[i][1] = NSSPublic::setImageContent( test->left[i][1], label );
#endif
        label->setLabelId( test->left[i][0] );
        label->setLabelName( test->left[i][1] );
        label->setFixedWidth( 120 );
        m_pGrid->addWidget( label, i, 0 );
        connect( label, SIGNAL( clicked() ), this, SLOT( setLeftClicked() ) );
        m_left.append( label );
    }
    m_pGrid->setColStretch( 1, 10 );
    m_pGrid->setRowStretch( m_rows, 10 );
    for ( uint i = 0; i < test->right.count(); i++ ) {
        NSSLineLabel *label = new NSSLineLabel( 1, this );
        label->setLineWidth( 1 );
        label->setFixedWidth( 120 );
        test->right[i][1] = NSSPublic::setImageContent( test->right[i][1], label );
        label->setLabelId( test->right[i][0] );
        label->setLabelName( test->right[i][1] );
        m_pGrid->addWidget( label, i, 2 );
        connect( label, SIGNAL( clicked() ), this, SLOT( setRightClicked() ) );
        m_right.append( label );
    }
}

// RE: not called.
int NSSLineWidget::getMaxWidth( QValueList<QStringList> &list )
{
    int n = list.count();
    int widths[n];
    for ( uint i = 0; i < list.count(); i++ ) {
        widths[i] = QFontMetrics( font() ).width( list[i][1] );
    }
    int max = 0;
    for ( int i = 0; i < n; i++ )
        if ( max < widths[i] )
            max = widths[i];
    return max + 20;
}

void NSSLineWidget::initSline()
{
    m_bLeft = false;
    m_bRight = false;
    m_from.x = -1;
    m_from.y = -1;
    m_to.x = -1;
    m_to.y = -1;
}

void NSSLineWidget::setAnswerLine( QStringList list )
{
    m_answerLine = list;
}

void NSSLineWidget::setLineEnabled( bool on )
{
    m_bEnabled = on;
    if ( on )
        return;
    QPalette pal = palette();
    pal.setColor( QColorGroup::Dark, QColor( 200, 200, 200 ) );
    pal.setColor( QColorGroup::Light, QColor( 200, 200, 200 ) );
    m_pen.setColor( QColor( 200, 200, 200 ) );
    if ( m_left.count() ) {
        for ( int i = 0; i < (int)m_left.count(); i++ ) {
            m_pLabel = m_left.at( i );
            if ( m_pLabel )
                m_pLabel->setPalette( pal );
        }
    }
    if ( m_right.count() ) {
        for ( int i = 0; i < (int)m_right.count(); i++ ) {
            m_pLabel = m_right.at( i );
            if ( m_pLabel )
                m_pLabel->setPalette( pal );
        }
    }
}

QStringList NSSLineWidget::getAnswerList()
{
    QStringList list;
    if ( m_lines.count() ) {
        for ( int i = 0; i < (int)m_lines.count(); i++ ) {
            m_pLine = m_lines.at( i );
            list.append( m_pLine->text );
        }
    }
    return list;
}

void NSSLineWidget::setLeftClicked()
{
    if ( !m_bEnabled )
        return;
    m_bLeft = false;
    for ( int i = 0; i < (int)m_left.count(); i++ )
        m_left.at( i )->setTextColor( QColor( 0, 0, 0 ) );
    for ( int i = 0; i < (int)m_right.count(); i++ )
        m_right.at( i )->setTextColor( QColor( 0, 0, 0 ) );
    if ( m_bRight ) {
        if ( !m_bLeft ) {
            m_pLabel = (NSSLineLabel *)sender();
            m_pLabel->setTextColor( QColor( 255, 0, 0 ) );
            m_to = m_pLabel->getPoint();
            m_pLine = new NSSLine;
            m_pLine->from = m_from;
            m_pLine->to = m_to;
            m_pLine->text = m_pLine->to.name + "\t——\t" + m_pLine->from.name;
            if ( m_type == 0 ) {
                if ( m_lines.count() ) {
                    for ( int i = m_lines.count(); i >= 0; i-- ) {
                        if ( m_lines.at( i ) ) {
                            if ( *m_lines.at( i ) == *m_pLine ) {
                                update();
                                initSline();
                                return;
                            }
                            if ( m_lines.at( i )->from.id == m_pLine->to.id || m_lines.at( i )->to.id == m_pLine->from.id
                                 || m_lines.at( i )->from.id == m_pLine->from.id || m_lines.at( i )->to.id == m_pLine->to.id )
                                m_lines.remove( i );
                        }
                    }
                }
            } else {
                if ( m_lines.count() ) {
                    for ( int i = m_lines.count(); i >= 0; i-- ) {
                        if ( m_lines.at( i ) ) {
                            if ( *m_lines.at( i ) == *m_pLine ) {
                                m_lines.remove( i );
                                update();
                                initSline();
                                return;
                            }
                            if ( m_lines.at( i )->from.id == m_pLine->from.id || m_lines.at( i )->to.id == m_pLine->from.id )
                                m_lines.remove( i );
                        }
                    }
                }
            }
            m_lines.append( m_pLine );
            emit lineClicked();
            update();
            initSline();
        }
    } else {
        if ( !m_bLeft ) {
            m_bLeft = true;
            m_pLabel = (NSSLineLabel *)sender();
            m_pLabel->setTextColor( QColor( 255, 0, 0 ) );
            m_from = m_pLabel->getPoint();
        }
    }
}

void NSSLineWidget::setRightClicked()
{
    if ( !m_bEnabled )
        return;
    m_bRight = false;
    for ( int i = 0; i < (int)m_left.count(); i++ )
        m_left.at( i )->setTextColor( QColor( 0, 0, 0 ) );
    for ( int i = 0; i < (int)m_right.count(); i++ )
        m_right.at( i )->setTextColor( QColor( 0, 0, 0 ) );
    if ( m_bLeft ) {
        if ( !m_bRight ) {
            m_pLabel = (NSSLineLabel *)sender();
            m_pLabel->setTextColor( QColor( 255, 0, 0 ) );
            m_to = m_pLabel->getPoint();
            m_pLine = new NSSLine;
            m_pLine->from = m_from;
            m_pLine->to = m_to;
            m_pLine->text = m_pLine->from.name + "\t——\t" + m_pLine->to.name;
            if ( m_type == 0 ) {
                if ( m_lines.count() ) {
                    for ( int i = m_lines.count(); i >= 0; i-- ) {
                        if ( m_lines.at( i ) ) {
                            if ( *m_lines.at( i ) == *m_pLine ) {
                                update();
                                initSline();
                                return;
                            }
                            if ( m_lines.at( i )->from.id == m_pLine->to.id || m_lines.at( i )->to.id == m_pLine->from.id
                                 || m_lines.at( i )->from.id == m_pLine->from.id || m_lines.at( i )->to.id == m_pLine->to.id )
                                m_lines.remove( i );
                        }
                    }
                }
            } else {
                if ( m_lines.count() ) {
                    for ( int i = m_lines.count(); i >= 0; i-- ) {
                        if ( m_lines.at( i ) ) {
                            if ( *m_lines.at( i ) == *m_pLine ) {
                                m_lines.remove( i );
                                update();
                                initSline();
                                return;
                            }
                            if ( m_lines.at( i )->from.id == m_pLine->to.id || m_lines.at( i )->to.id == m_pLine->to.id )
                                m_lines.remove( i );
                        }
                    }
                }
            }
            m_lines.append( m_pLine );
            emit lineClicked();
            update();
            initSline();
        }
    } else {
        if ( !m_bRight ) {
            m_bRight = true;
            m_pLabel = (NSSLineLabel *)sender();
            m_pLabel->setTextColor( QColor( 255, 0, 0 ) );
            m_from = m_pLabel->getPoint();
        }
    }
}

void NSSLineWidget::clearAllList()
{
    if ( m_left.count() ) {
        for ( int i = 0; i < (int)m_left.count(); i++ ) {
            m_pLabel = m_left.at( i );
            if ( m_pLabel )
                delete m_pLabel;
        }
    }
    m_left.clear();
    if ( m_right.count() ) {
        for ( int i = 0; i < (int)m_right.count(); i++ ) {
            m_pLabel = m_right.at( i );
            if ( m_pLabel )
                delete m_pLabel;
        }
    }
    m_right.clear();
    if ( m_lines.count() ) {
        for ( int i = 0; i < (int)m_lines.count(); i++ ) {
            m_pLine = m_lines.at( i );
            if ( m_pLine )
                delete m_pLine;
        }
    }
    m_lines.clear();
}

// Vendor bug: the points times the full score are cut to 8 bits before they are divided by the number of
// answers, so more than 255 comes out too small (type 0 does not cut).
unsigned char NSSLineWidget::getScore( unsigned char fullScore )
{
    if ( m_type == 0 ) {
        int right = 0;
        QStringList list = getAnswerList();
        for ( QStringList::Iterator it = m_answers.begin(); it != m_answers.end(); ++it )
            for ( QStringList::Iterator it2 = list.begin(); it2 != list.end(); ++it2 )
                if ( ( *it ).stripWhiteSpace() == ( *it2 ).stripWhiteSpace() )
                    right++;
        if ( m_answers.count() )
            return right * fullScore / m_answers.count();
        return 0;
    }
    float total = 0;
    QStringList list = getAnswerList();
    for ( QStringList::Iterator it = m_answers.begin(); it != m_answers.end(); ++it ) {
        int right = 0;
        for ( QStringList::Iterator it2 = list.begin(); it2 != list.end(); ++it2 ) {
            QStringList pair = QStringList::split( "\t——\t", *it2 );
            if ( ( *it ).find( pair.first().stripWhiteSpace() ) != -1 ) {
                if ( ( *it ).find( pair[1].stripWhiteSpace() ) == -1 ) {
                    right = 0;
                    break;
                }
                right++;
            }
        }
        if ( right == ( *it ).contains( "\t|\t" ) + 1 )
            total += 1.0f;
        else if ( right != 0 )
            total += 0.5f;
    }
    return (unsigned char)(uint)( total * fullScore ) / m_answers.count();
}

// The lines of the saved answer.
void NSSLineWidget::loadLine()
{
    QStringList pair;
    for ( QStringList::Iterator it = m_answerLine.begin(); it != m_answerLine.end(); ++it ) {
        if ( *it != "" ) {
            m_pLine = new NSSLine;
            pair = QStringList::split( "\t——\t", *it );
            if ( m_left.count() ) {
                for ( int i = 0; i < (int)m_left.count(); i++ ) {
                    m_pLabel = m_left.at( i );
                    if ( m_pLabel && m_pLabel->getLabelName() == pair[0] )
                        m_pLine->from = m_pLabel->getPoint();
                }
            }
            if ( m_right.count() ) {
                for ( int i = 0; i < (int)m_right.count(); i++ ) {
                    m_pLabel = m_right.at( i );
                    if ( m_pLabel && m_pLabel->getLabelName() == pair[1] )
                        m_pLine->to = m_pLabel->getPoint();
                }
            }
            if ( m_pLine->from.name != "" && m_pLine->to.name != "" ) {
                m_pLine->text = m_pLine->from.name + "\t——\t" + m_pLine->to.name;
                if ( m_lines.count() ) {
                    for ( int i = 0; i < (int)m_lines.count(); i++ ) {
                        if ( *m_lines.at( i ) != *m_pLine ) {
                            m_lines.append( m_pLine );
                            break;
                        }
                    }
                } else
                    m_lines.append( m_pLine );
            }
        }
    }
    m_answerLine.clear();
}

void NSSLineWidget::setLabelList()
{
    if ( m_left.count() ) {
        for ( int i = 0; i < (int)m_left.count(); i++ ) {
            m_pLabel = m_left.at( i );
            if ( m_pLabel )
                m_pLabel->setLabelPoint( m_pLabel->x() + m_pLabel->width(), m_pLabel->y() + m_pLabel->height() / 2 );
        }
    }
    if ( m_right.count() ) {
        for ( int i = 0; i < (int)m_right.count(); i++ ) {
            m_pLabel = m_right.at( i );
            if ( m_pLabel )
                m_pLabel->setLabelPoint( m_pLabel->x(), m_pLabel->y() + m_pLabel->height() / 2 );
        }
    }
}

void NSSLineWidget::setDrawLine()
{
    QPainter p( this );
    p.setPen( m_pen );
    if ( m_lines.count() ) {
        for ( int i = 0; i < (int)m_lines.count(); i++ ) {
            m_pLine = m_lines.at( i );
            if ( m_pLabel )
                p.drawLine( (int)m_pLine->from.x, (int)m_pLine->from.y, (int)m_pLine->to.x, (int)m_pLine->to.y );
        }
    }
}

void NSSLineWidget::paintEvent( QPaintEvent * )
{
    setLabelList();
    loadLine();
    setDrawLine();
}
