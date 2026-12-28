// desktopsearch (np1501): the list of the found files or of the last opened files. np1501/notes/60-system-programs.md
#ifndef DSSEARCHRESULT_H
#define DSSEARCHRESULT_H

#include <qlabel.h>
#include <qlayout.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qstrlist.h>
#include <nmqdialog.h>

class DSCharactorBtn;
class WSTextBrowser;

extern QString VIEWRECORD;              // the file with the last opened files
extern int VIEWMAXCOUNT;                // so many of them are kept

#define DS_RESULT_ROWS 10               // files on a page

class DSSearchResult : public NMQDialog
{
    Q_OBJECT
public:
    // Searches for key in the files of a type (null: all).
    DSSearchResult(const QString &type, const QString &key, QWidget *parent = 0, const char *name = 0,
                   bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    // The last opened files.
    DSSearchResult(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    ~DSSearchResult();
    void saveViewRecord();

protected slots:
    void startSearch();
    void loadPageByIndex();
    void procLinkClicked(const QString &link);
    void procNextPage();
    void procPriorPage();

private:
    void initUI();
    void initViewRecord();
    QString fileToString(const QString &file, int index, const QString &key);
    void markKeyword(QString &text, const QString &key);
    int findStringFirst(const QString &text, int from, const QStringList &keys, uint &which);
    int getTxt(const char *file, QString &text);
    int launch(const char *file);

    bool m_search;
    int m_page;                         // from 1 on; 0: no files
    int m_pages;
    QString m_type;
    QString m_key;
    QStrList m_fileList;
    QStrList m_viewList;                // the last opened files
    QLabel *m_status;
    DSCharactorBtn *m_prior;
    DSCharactorBtn *m_next;
    WSTextBrowser *m_browser;
    QVBoxLayout *m_layout;
};

#endif
