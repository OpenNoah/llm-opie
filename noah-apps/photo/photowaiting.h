#ifndef PHOTOWAITING_H
#define PHOTOWAITING_H

#include <qdialog.h>

class QLabel;

/* Shown while the pictures are searched */
class PHOTOWaiting : public QDialog
{
    Q_OBJECT
public:
    PHOTOWaiting(QWidget *parent = 0, const char *name = 0);

    void hide();
    void setText(const QString &name);

private:
    QLabel *label;
};

#endif
