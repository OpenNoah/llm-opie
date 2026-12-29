#ifndef NSSDELLINEEDIT_H
#define NSSDELLINEEDIT_H

#include <qframe.h>

class QLabel;
class NSSPushButton;

// A line of text with a button that deletes the last word.
class NSSDelLineEdit : public QFrame
{
    Q_OBJECT
public:
    NSSDelLineEdit( QWidget *parent );
    ~NSSDelLineEdit();

    void setText( const QString &text );
    void setFixedWidth( int width );
    virtual void setEnabled( bool on );

signals:
    void clicked();

private:
    void initUI();

    QLabel        *m_pLabel;
    NSSPushButton *m_pDelete;
};

#endif
