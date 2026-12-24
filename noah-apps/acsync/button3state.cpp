// button3state.cpp: a button with three pictures
#include "button3state.h"
#include <qimage.h>
#include <qpainter.h>
#include <qpe/qpeapplication.h>

#define PICTURES QString( QPEApplication::qpeDir() += QString( "pics/np1000/Acsync/" ) )

void button3State::mousePressEvent( QMouseEvent * )
{
    if ( !m_enabled )
        return;
    if ( !m_pressed.isNull() ) {
        QPainter p( this );
        p.drawPixmap( 0, 0, m_pressed );
    }
    emit pressed();
}

void button3State::setEnable( bool on )
{
    m_enabled = on;
    repaint();
}

// not called
void button3State::setPixmap( const QPixmap &normal, const QPixmap &pressed, const QPixmap &disabled )
{
    m_normal = normal;
    m_pressed = pressed;
    m_disabled = disabled;
    update();
}

button3State::~button3State()
{
}

void button3State::paintEvent( QPaintEvent * )
{
    QPainter p( this );
    if ( !m_enabled && !m_disabled.isNull() )
        p.drawPixmap( 0, 0, m_disabled );
    else
        p.drawPixmap( 0, 0, m_normal );
}

void button3State::mouseReleaseEvent( QMouseEvent * )
{
    if ( !m_enabled )
        return;
    if ( !m_normal.isNull() ) {
        QPainter p( this );
        p.drawPixmap( 0, 0, m_normal );
    }
    emit released();
}

button3State::button3State( QWidget *parent, const char *name, WFlags f )
    : QLabel( parent, name, f ), m_normal( "" ), m_pressed( "" ), m_disabled( "" )
{
    m_enabled = TRUE;
}

// not called
void button3State::setPixmap( const QString &normal, const QString &pressed, const QString &disabled )
{
    m_normal.convertFromImage( QImage( PICTURES + normal ) );
    if ( !pressed.isEmpty() )
        m_pressed.convertFromImage( QImage( PICTURES + pressed ) );
    if ( !disabled.isEmpty() )
        m_disabled.convertFromImage( QImage( PICTURES + disabled ) );
    update();
}

void button3State::setPixmap( const char *normal, const char *pressed, const char *disabled )
{
    m_normal.convertFromImage( QImage( PICTURES + normal ) );
    if ( pressed )
        m_pressed.convertFromImage( QImage( PICTURES + pressed ) );
    if ( disabled )
        m_disabled.convertFromImage( QImage( PICTURES + disabled ) );
    update();
}

// not called
bool button3State::isEnabled()
{
    return m_enabled;
}
