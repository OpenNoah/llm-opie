#ifndef NSSRADIOBUTTON_H
#define NSSRADIOBUTTON_H

#include <qradiobutton.h>
#include <qstring.h>

// A radio button with rich text.
class NSSRadioButton : public QRadioButton
{
    Q_OBJECT
public:
    NSSRadioButton( QWidget *parent, const char *name = 0 );
    NSSRadioButton( const QString &text, QWidget *parent, const char *name = 0 );
    ~NSSRadioButton();

    virtual void setText( const QString &text );

protected:
    virtual void drawButton( QPainter *p );

private:
    QString m_text;
};

#endif
