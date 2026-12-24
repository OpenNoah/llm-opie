#ifndef NK2BKVIEWPIC_H
#define NK2BKVIEWPIC_H

#include <qimage.h>
#include <qstring.h>
#include <nmqdialog.h>

class QHBoxLayout;
class QLabel;

// Shows a picture on the whole screen; it is accepted with the button in the title.
class NK2BKViewPic : public NMQDialog
{
    Q_OBJECT
public:
    NK2BKViewPic(const QString &file, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~NK2BKViewPic();

    QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

public slots:
    void showPic();

private:
    void to_SaveFileName();

    QLabel *m_label;
    QHBoxLayout *m_layout;
    QImage m_image;
    QString m_file;
    int m_width;
    int m_height;
};

#endif
