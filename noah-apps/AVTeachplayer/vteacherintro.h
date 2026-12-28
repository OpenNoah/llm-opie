#ifndef VTEACHERINTRO_H
#define VTEACHERINTRO_H

#include <qlayout.h>
#include "nmqdialog.h"
#include "petextview.h"

/* About the teacher: picture and text */
class VTeacherIntro : public NMQDialog
{
    Q_OBJECT
public:
    VTeacherIntro(const QString &text, const QString &pic, QWidget *parent = 0, const char *name = 0,
                  bool modal = FALSE, WFlags f = 0);
    ~VTeacherIntro();

    void setText(const QString &text, const QString &pic);

private:
    PETextView *view;
    QVBoxLayout *vbox;
};

#endif
