#ifndef NSSSENTENCEPARTS_H
#define NSSSENTENCEPARTS_H

#include <qframe.h>

class MyCDQLabel;

// The number of a sentence in a circle.
class NSSSentenceIDLabel : public QFrame
{
    Q_OBJECT
public:
    NSSSentenceIDLabel( QWidget *parent );
    ~NSSSentenceIDLabel();

    int index() const { return m_index; }
    void setIndex( int index ) { m_index = index; repaint(); }
    bool isActive() const { return m_bActive; }
    void setActive( bool on ) { m_bActive = on; repaint(); }

signals:
    void clicked( int );

protected:
    virtual void mouseReleaseEvent( QMouseEvent *e );
    virtual void paintEvent( QPaintEvent *e );

private:
    int  m_index;
    bool m_bActive;
};

// A sentence with its number.
class NSSSentenceParts : public QFrame
{
    Q_OBJECT
public:
    NSSSentenceParts( QWidget *parent );
    ~NSSSentenceParts();

    void setContent( int id, const QString &text );
    void setActive( bool on );
    int id() const { return m_id; }

    static int static_index;        // number of the next one

signals:
    void clicked( int );

protected:
    virtual bool eventFilter( QObject *o, QEvent *e );

private:
    void initUI();

    NSSSentenceIDLabel *m_pId;
    MyCDQLabel         *m_pText;
    int                 m_id;       // place in the right order
};

#endif
