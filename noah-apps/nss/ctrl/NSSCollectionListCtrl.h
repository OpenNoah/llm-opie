#ifndef NSSCOLLECTIONLISTCTRL_H
#define NSSCOLLECTIONLISTCTRL_H

#include <string.h>
#include <qcolor.h>
#include <qframe.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qstringlist.h>
#include <qtable.h>
#include <qvaluelist.h>
#include "../../noah-libs/libnm/nmcheckbox.h"

#define CHECKBOX_WIDTH 26

// A table that cannot be edited, the columns have an alignment.
class NSSQTable : public QTable
{
    Q_OBJECT
public:
    NSSQTable( QWidget *parent, const char *name = 0 ) : QTable( parent, name ), m_pAligns( 0 )
    {
        setFocusPolicy( NoFocus );
        viewport()->setFocusPolicy( NoFocus );
        viewport()->setBackgroundColor( white );
        setFrameStyle( NoFrame );
    }
    ~NSSQTable()
    {
        if ( m_pAligns ) {
            delete[] m_pAligns;
            m_pAligns = 0;
        }
    }

    virtual void setText( int row, int col, const QString &text );
    virtual void setPixmap( int row, int col, const QPixmap &pm );
    virtual void setNumCols( int cols )
    {
        QTable::setNumCols( cols );
        if ( m_pAligns ) {
            delete[] m_pAligns;
            m_pAligns = 0;
        }
        m_pAligns = new int[numCols()];
        memset( m_pAligns, -1, numCols() * sizeof( int ) );
    }
    void setColAlignment( int col, int align )
    {
        if ( col < numCols() && m_pAligns )
            m_pAligns[col] = align;
    }

protected:
    virtual void drawContents( QPainter *p, int cx, int cy, int cw, int ch );
    virtual QWidget *beginEdit( int, int, bool ) { return 0; }

private:
    int *m_pAligns;
};

class NSSQTableItem : public QTableItem
{
public:
    NSSQTableItem( QTable *table, EditType et, const QString &text );
    NSSQTableItem( QTable *table, EditType et, const QString &text, const QPixmap &pm );
    ~NSSQTableItem();

    virtual int alignment() const;
    void setAlignment( int align ) { m_align = align; }

private:
    int m_align;                // -1: as Qt does it
};

// The check box in front of a row.
class NSSQCheckBox : public NMCheckBox
{
    Q_OBJECT
public:
    NSSQCheckBox( int id, QWidget *parent, const char *name = 0 ) : NMCheckBox( parent, name )
    {
        m_id = id;
        setBackgroundColor( white );
    }

    int id() const { return m_id; }

private:
    int m_id;
};

// A list with check boxes that can be sorted; the title is a table of its own.
class NSSCollectionListCtrl : public QFrame
{
    Q_OBJECT
public:
    NSSCollectionListCtrl( QWidget *parent, const char *name = 0 );
    ~NSSCollectionListCtrl();

    void setColumnCount( int cols, int *widths );
    void setRowsCount( int rows );
    void setTileText( int col, const QString &text );
    void setTileText( const QStringList &texts );
    void setTitleColor( const QColor &back, const QColor &text );
    void setTitleColAlignment( int col, int align );
    void setItemColor( const QColor &back, const QColor &text );
    void setItemColAlignment( int col, int align );
    void insertItem( int id, int row, int col, const QString &text );
    void insertItem( int id, int row, int col, const QPixmap &pm );
    void insertItem( int id, int row, int col, QWidget *widget );
    void setItemCheched( int row, bool on );
    void setAllCheched( bool on );
    void clear();
    int getRowsPerPage();
    int getCheckboxW();
    QValueList<int> getSelected();

    NSSQTable          *m_pTitle;
    NSSQTable          *m_pTable;
    NSSQCheckBox       *m_pAll;
    QList<NSSQCheckBox> m_boxes;
    bool                m_bAscending;
    int                 m_sortCol;
    QPixmap             m_upPixmap;
    QPixmap             m_downPixmap;
    int                 m_onlySortCol;      // only this column can be sorted, -1: all
    int                 m_rowHeight;
    QColor              m_titleColor;
    QColor              m_itemColor;

public slots:
    void checkBoxClicked();

private slots:
    void selectAll();
    void sort( int row, int col, int button );

protected:
    virtual void resizeEvent( QResizeEvent *e );

private:
    void initUI();
    NSSQCheckBox *createNSSQCheckBox( int id );
};

#endif
