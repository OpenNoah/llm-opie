// libdesktopsearch.so (np1501): puts the marked files into another type. np1501/notes/60-system-programs.md
#ifndef DSCHANGETYPE_H
#define DSCHANGETYPE_H

#include <qlistview.h>
#include <qpushbutton.h>
#include <qstringlist.h>
#include <nmqdialog.h>

class DSChangeType : public NMQDialog
{
    Q_OBJECT
public:
    DSChangeType(QWidget *parent = 0, const char *name = 0);
    ~DSChangeType();
    void createWidget();
    void init();
    void readFileType();
    void showTypeList(const QStringList &list);
    void setFileChange(const QStringList &files, const QString &type);

public slots:
    void changeType();
    void closeWidget();

signals:
    void exitWindow();
    void changeTypeOK();

protected:
    void keyPressEvent(QKeyEvent *);

private:
    QListView *m_list;
    QPushButton *m_ok;
    QPushButton *m_cancel;
    QStringList m_files;
    QString m_type;             // the type that has the files now, empty: none
};

#endif
