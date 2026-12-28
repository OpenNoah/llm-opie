#ifndef IDEMAIN_H
#define IDEMAIN_H

#include <nmqwidget.h>
#include <qlistview.h>
#include <qmultilinedit.h>
#include "editor.h"
#include "idedoc.h"

// The open files, the editor and below them the output of the commands
class IdeMain : public NMQWidget
{
    Q_OBJECT
public:
    IdeMain( QWidget *parent, const char *name, int fontSize );

    void addDoc( IdeDoc &doc );
    void removeDoc( IdeDoc &doc );
    void setContent( IdeDoc &doc );
    QString getContent();
    int getCurLineNum();
    void setBuildOutput( QString text, bool clear );
    QMultiLineEdit *getBuild();

    IdeEditor *m_editor;
    QListView *m_docs;
    QMultiLineEdit *m_build;
    QWidget *m_reserved;
    QWidget *m_reserved2;   // never set
};

#endif
