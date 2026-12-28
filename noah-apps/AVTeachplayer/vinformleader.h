#ifndef VINFORMLEADER_H
#define VINFORMLEADER_H

#include <qlayout.h>
#include "avtnotewidget.h"
#include "nmqdialog.h"

/* The introduction to a lesson */
class VInformLeader : public NMQDialog
{
    Q_OBJECT
public:
    VInformLeader(const QString &text, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~VInformLeader();

    void setText(const QString &text);

private:
    AVTNoteWidget *view;
    QVBoxLayout *vbox;
};

#endif
