#ifndef MYCHECKBOX_H
#define MYCHECKBOX_H

#include <qcheckbox.h>
#include <qstring.h>

// A check box with rich text.
class MyCheckBox : public QCheckBox
{
    Q_OBJECT
public:
    MyCheckBox( QWidget *parent, const char *name = 0 );
    ~MyCheckBox();

    void setContent( const QString &text );

protected:
    virtual void drawButton( QPainter *p );

private:
    QString m_text;
};

#endif
