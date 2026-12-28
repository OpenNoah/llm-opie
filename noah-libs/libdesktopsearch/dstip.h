// libdesktopsearch.so (np1501): "loading, please wait". np1501/notes/60-system-programs.md
#ifndef DSTIP_H
#define DSTIP_H

#include <qdialog.h>
#include <qlabel.h>

class DSTip : public QDialog
{
    Q_OBJECT
public:
    // What to do for the parent as soon as the message shows
    enum Work { SortScan, FileWidget, NoTypeWidget, TypeListFile, SomeType, SomeTypeList };

    DSTip(int work, QWidget *parent = 0, const char *name = 0);
    ~DSTip();

protected:
    void timerEvent(QTimerEvent *);

private:
    QLabel *m_label;
    int m_timer;
    int m_work;
};

#endif
