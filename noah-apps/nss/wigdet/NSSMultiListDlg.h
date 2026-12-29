#ifndef NSSMULTILISTDLG_H
#define NSSMULTILISTDLG_H

#include <iostream>
#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>
#include "NSSLearningWidget.h"
#include "NSSQDialog.h"

class MyCDQLabel;
class NSSDriver;
class NSSPushButton;
class NSSTagsWidget;

// A group with a title and what is in it
struct MLProjectContent
{
    MLProjectContent()
    {
        mark = 0;
        title = "";
        description = "";
    }

    int                      mark;      // 1: made for the lesson, gets a sign
    QString                  title;
    QString                  description;
    QList<MLLearningContent> list;
};

// A page of the lesson
struct MLTagsContent
{
    MLTagsContent()
    {
        loaded = 0;
        path = "";
        name = "";
    }

    int                      loaded;
    QString                  path;
    QString                  name;
    QList<MLProjectContent>  projects;
    QList<MLLearningContent> list;      // without a group
};

// What there is for a lesson, a page for each of its directories.
class NSSMultiListDlg : public NSSQDialog
{
    Q_OBJECT
public:
    NSSMultiListDlg( NSSDriver *driver, QString title, QWidget *parent = 0 );
    ~NSSMultiListDlg();

public slots:
    void back();
    void loadCurr( int index );

protected:
    virtual bool eventFilter( QObject *o, QEvent *e );
    virtual void keyPressEvent( QKeyEvent *e );

private:
    void initUI();
    void initData();
    void loadData( MLTagsContent *content, int index );
    QString getChangeTitle( int width, QString text );
    bool getIsCompare( QString title, QString name );
    QPixmap getPixmap( const QString &name );   // RE: not called, name free

    QList<MLTagsContent> m_tags;
    QList<QWidget>       m_pages;
    QWidget             *m_pContent;
    MyCDQLabel          *m_pTitle;
    NSSPushButton       *m_pBack;
    NSSPushButton       *m_pHelp;
    QString              m_title;
    QString              m_path;
    QString              m_dir;         // of the package
    NSSDriver           *m_pDriver;
    NSSTagsWidget       *m_pTags;
    int                  m_current;
};

#endif
