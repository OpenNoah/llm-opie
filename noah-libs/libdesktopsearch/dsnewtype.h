// libdesktopsearch.so (np1501): asks for the name of a new type or a new name of a type. np1501/notes/60-system-programs.md
#ifndef DSNEWTYPE_H
#define DSNEWTYPE_H

#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qstring.h>
#include <nmqdialog.h>

class DSNewType : public NMQDialog
{
    Q_OBJECT
public:
    DSNewType(int rename, QWidget *parent = 0, const char *name = 0);
    ~DSNewType();
    void init();
    void creatWidget();
    void setLineEditText(const QString &text);

public slots:
    void NewORRenameType();
    void closeNewType();

protected:
    void paintEvent(QPaintEvent *);
    void keyReleaseEvent(QKeyEvent *);

private:
    QLabel *m_label;
    QLineEdit *m_edit;
    QPushButton *m_ok;
    QPushButton *m_cancel;
    QString m_name;             // the old name
    int m_rename;               // 0: new type, 1: new name
};

#endif
