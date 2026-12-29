#ifndef NSSITEMWIDGET_H
#define NSSITEMWIDGET_H

#include <iostream>
#include <qcolor.h>
#include <qlist.h>
#include <qstring.h>
#include "NSSLearningWidget.h"
#include "mycdqlabel.h"

class NSSDriver;
class QGridLayout;
class QVBoxLayout;

// A group of things to learn with, in two columns
class NSSItemWidget : public MyCDQLabel
{
    Q_OBJECT
public:
    NSSItemWidget( NSSDriver *driver, int titled, QWidget *parent = 0 );
    ~NSSItemWidget();

    void setTitleText( QString text );
    void setDescriptionText( QString text );
    void addLearningList( void *item, int mark, int big );

private:
    void initUI();

    int                      m_titled;
    int                      m_count;
    int                      m_rows;
    int                      m_row;
    int                      m_column;
    QColor                   m_lineColor;
    QWidget                 *m_pBack;
    QWidget                 *m_pItems;
    MyCDQLabel              *m_pTitle;
    MyCDQLabel              *m_pDescription;
    QList<NSSLearningWidget> m_list;
    int                      m_reserved;
    QGridLayout             *m_pGrid;
    QVBoxLayout             *m_pLayout;
    NSSDriver               *m_pDriver;
};

#endif
