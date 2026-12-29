#ifndef NSSCLOZETEST_H
#define NSSCLOZETEST_H

#include <qcombobox.h>
#include <qlist.h>
#include <qlistbox.h>
#include "NSSExerciseBase.h"

class QLabel;
class MyCDQLabel;

// The answers of a gap.
class NSSComboBox : public QComboBox
{
    Q_OBJECT
public:
    NSSComboBox( int id, QWidget *parent = 0, const char *name = 0 )
        : QComboBox( parent, name )
    {
        m_id = id;
        connect( this, SIGNAL( activated(int) ), this, SLOT( Onactivated(int) ) );
        m_bEnabled = true;
    }

signals:
    void clicked( int, int );

public slots:
    // The list opens all the same, but takes nothing.
    virtual void setEnabled( bool on )
    {
        m_bEnabled = on;
        if ( on ) {
            if ( listBox() ) {
                connect( listBox(), SIGNAL( selected(int) ), this, SLOT( internalActivate(int) ) );
                connect( listBox(), SIGNAL( highlighted(int) ), this, SLOT( internalHighlight(int) ) );
                disconnect( listBox(), SIGNAL( selected(int) ), this, SLOT( hidelistbox() ) );
            }
        } else {
            if ( listBox() ) {
                connect( listBox(), SIGNAL( selected(int) ), this, SLOT( hidelistbox() ) );
                disconnect( listBox(), SIGNAL( selected(int) ), this, SLOT( internalActivate(int) ) );
                disconnect( listBox(), SIGNAL( highlighted(int) ), this, SLOT( internalHighlight(int) ) );
            }
        }
    }

private slots:
    void Onactivated( int index ) { emit clicked( m_id, index ); }
    void hidelistbox()
    {
        if ( listBox() )
            listBox()->hide();
    }

private:
    int  m_id;
    bool m_bEnabled;
};

// A text with gaps, several words for each.
class NSSClozeTest : public NSSExerciseBase
{
    Q_OBJECT
public:
    NSSClozeTest( QWidget *parent );
    ~NSSClozeTest();

    virtual void setContent( void *data );
    virtual void setAnwserstring( const QString &answer );
    virtual void setUserAnswer( const QString &answer );
    virtual int calculateScore();
    virtual void setExamEnabled( bool on );

private slots:
    void selectAnswer( int id, int index );

private:
    void initUI();

    QList<NSSComboBox> m_boxes;
    MyCDQLabel        *m_pText;
    QLabel            *m_pTitle;
};

#endif
