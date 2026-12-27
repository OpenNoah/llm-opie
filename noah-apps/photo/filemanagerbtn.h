#ifndef FILEMANAGERBTN_H
#define FILEMANAGERBTN_H

#include <qpixmap.h>
#include <qpushbutton.h>

/* A button made of pictures */
class FileManagerBtn : public QPushButton
{
public:
    FileManagerBtn(const QString &normal, const QString &down, const QString &disabled, const QString &text,
                   QWidget *parent = 0, const char *name = 0);
    ~FileManagerBtn() {}

protected:
    void drawButton(QPainter *);

private:
    QPixmap pmNormal;
    QPixmap pmDisabled;
    QPixmap pmDown;
    QString label;
};

#endif
