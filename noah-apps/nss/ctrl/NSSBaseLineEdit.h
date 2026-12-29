#ifndef NSSBASELINEEDIT_H
#define NSSBASELINEEDIT_H

#include <qlineedit.h>

// Tells when the pen taps it.
class NSSBaseLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    NSSBaseLineEdit( QWidget *parent );
    ~NSSBaseLineEdit();

signals:
    void clicked();

protected:
    virtual void mousePressEvent( QMouseEvent *e );

private:
    void initUI();
};

#endif
