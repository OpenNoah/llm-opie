#ifndef NSSSELECTBOOK_H
#define NSSSELECTBOOK_H

#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qwidget.h>
#include "NSSQDialog.h"
#include "NSSBookTags.h"

class QGridLayout;
class QLabel;
class QScrollView;
class QStringList;

// A package that was found
struct STFileInfo
{
    QString file;
    QString name;
};

// The packages of a subject, to choose one.
class NSSSelectBook : public NSSQDialog
{
    Q_OBJECT
public:
    NSSSelectBook( int subject, QWidget *parent = 0, const char *name = 0, bool modal = false, uint flags = 0 );
    ~NSSSelectBook();

    QString getSelectedBook();

protected:
    virtual bool eventFilter( QObject *o, QEvent *e );

private slots:
    void selectBookIndex( int index );
    void RefreshBook();
    void currentID( int index );

private:
    void initUI();
    QPixmap getTagsPixmap( const QString &file );
    void addTags();
    void ReAddTags( const QStringList &dirs, bool subDirs, bool search );

    int                m_subject;
    QList<NSSBookTags> m_tags;
    QList<STFileInfo>  m_files;
    QPixmap            m_book;
    QPixmap            m_empty;
    QScrollView       *m_pView;
    QWidget           *m_pContent;
    QGridLayout       *m_pGrid;
    QLabel            *m_pCue;
    int                m_current;
};

#endif
