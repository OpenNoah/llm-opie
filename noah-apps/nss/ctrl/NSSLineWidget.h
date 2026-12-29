#ifndef NSSLINEWIDGET_H
#define NSSLINEWIDGET_H

#include <iostream>
#include <qlist.h>
#include <qpen.h>
#include <qstringlist.h>
#include <qvaluelist.h>
#include <qwidget.h>
#include "NSSLineLabel.h"

class QGridLayout;

struct NSSLine
{
    QString      text;          // "left  ——  right"
    NSSLinePoint from;
    NSSLinePoint to;
};

inline bool operator==( const NSSLine &a, const NSSLine &b ) { return a.text == b.text; }
inline bool operator!=( const NSSLine &a, const NSSLine &b ) { return a.text != b.text; }

// Two columns of texts and the lines between them.
class NSSLineWidget : public QWidget
{
    Q_OBJECT
public:
    NSSLineWidget( int type, QWidget *parent, const char *name = 0 );
    ~NSSLineWidget();

    void setContent( void *data );
    void setAnswerLine( QStringList list );
    QStringList getAnswerList();
    void setLineEnabled( bool on );
    unsigned char getScore( unsigned char fullScore );

public slots:
    void setLeftClicked();
    void setRightClicked();

signals:
    void lineClicked();

protected:
    virtual void paintEvent( QPaintEvent *e );

private:
    void initUI();
    void initSline();
    void setLabelList();
    void loadLine();
    void setDrawLine();
    void clearAllList();
    int getMaxWidth( QValueList<QStringList> &list );

    QGridLayout        *m_pGrid;
    QPen                m_pen;
    int                 m_rows;
    int                 m_type;             // 1: several lines for a text
    bool                m_bEnabled;
    bool                m_bLeft;            // the line begins on the left
    bool                m_bRight;
    QList<NSSLineLabel> m_left;
    QList<NSSLineLabel> m_right;
    QList<NSSLine>      m_lines;
    NSSLineLabel       *m_pLabel;
    int                 m_reserved1;
    QString             m_reserved2;
    NSSLinePoint        m_from;
    NSSLinePoint        m_to;
    NSSLine            *m_pLine;
    QStringList         m_answers;
    QStringList         m_answerLine;       // lines to be drawn
};

#endif
