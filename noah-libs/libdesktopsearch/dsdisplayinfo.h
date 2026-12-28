// libdesktopsearch.so (np1501): name, path, size, time and type of a file. np1501/notes/60-system-programs.md
#ifndef DSDISPLAYINFO_H
#define DSDISPLAYINFO_H

#include <qdialog.h>
#include <qlabel.h>
#include <qstring.h>

class DSDisplayInfo : public QDialog
{
    Q_OBJECT
public:
    DSDisplayInfo(QString &file, QString &type, QWidget *parent = 0, const char *name = 0);
    ~DSDisplayInfo();
    void init();
    QString getStr(QString &s);

protected:
    void timerEvent(QTimerEvent *);

private:
    int m_timer;
    QLabel *m_nameLabel;
    QLabel *m_pathLabel;
    QLabel *m_sizeLabel;
    QLabel *m_timeLabel;
    QLabel *m_typeLabel;
    QString m_file;
    QString m_type;
    QString m_name;
    QString m_path;
    int m_size;
    QString m_time;
};

#endif
