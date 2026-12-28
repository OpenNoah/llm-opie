// desktopsearch (np1501): the small dialogs. np1501/notes/60-system-programs.md
#ifndef DSCLUEDLG_H
#define DSCLUEDLG_H

#include <qlabel.h>
#include <qlayout.h>
#include <qstring.h>
#include <qtimer.h>
#include <nmqdialog.h>

class DSCharactorBtn;

// A line of text.
class DSClueDlg : public NMQDialog
{
    Q_OBJECT
public:
    DSClueDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    ~DSClueDlg();
    void setText(const QString &text);
    void setBackgroundPixmap(const QPixmap &pix);

private:
    QLabel *m_label;
    QHBoxLayout *m_layout;
};

// How much of the index is ready.
class DSCreatIndex : public NMQDialog
{
    Q_OBJECT
public:
    DSCreatIndex(int percent, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0,
                 bool hasTaskBar = false);
    ~DSCreatIndex();

protected slots:
    void freshIndex();

private:
    int m_percent;
    QTimer *m_timer;
    QLabel *m_text;
    QLabel *m_number;
    DSCharactorBtn *m_cancel;
    QHBoxLayout *m_layout;
};

// Name, directory, size, date and type of a file.
class DSResultProperty : public NMQDialog
{
    Q_OBJECT
public:
    DSResultProperty(QString &file, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0,
                     bool hasTaskBar = false);
    ~DSResultProperty();

protected slots:
    void initPropertyStr();

private:
    void decString(int width, QString &s);
    QString getType();

    QString m_file;
    QLabel *m_label;
    QHBoxLayout *m_layout;
};

#endif
