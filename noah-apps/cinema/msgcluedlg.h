#ifndef MSGCLUEDLG_H
#define MSGCLUEDLG_H

#include "nmqdialog.h"

class QHBoxLayout;
class QLabel;

/* A text over a picture; any key closes it */
class MSGClueDlg : public NMQDialog
{
    Q_OBJECT
public:
    MSGClueDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = false);
    ~MSGClueDlg();

    void setText(const QString &text);
    void setBackgroundPixmap(const QPixmap &pixmap);

protected:
    void keyPressEvent(QKeyEvent *);

private:
    QLabel *label;
    QHBoxLayout *layout;
};

#endif
