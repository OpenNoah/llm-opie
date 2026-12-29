#ifndef NSSWORDLABEL_H
#define NSSWORDLABEL_H

#include <qlabel.h>

// A word that can be chosen.
class NSSWordLabel : public QLabel
{
    Q_OBJECT
public:
    NSSWordLabel( int id, QWidget *parent );
    NSSWordLabel( int id, const QString &text, QWidget *parent );
    ~NSSWordLabel();

    int id() const { return m_id; }
    void setClicked( bool on );

signals:
    void clicked( int, bool );

protected:
    virtual void mousePressEvent( QMouseEvent *e );

private:
    int  m_id;
    bool m_bClicked;
};

#endif
