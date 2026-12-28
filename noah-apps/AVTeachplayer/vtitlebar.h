#ifndef VTITLEBAR_H
#define VTITLEBAR_H

#include <qlabel.h>

enum TITLEPIX_IND { TitleClose, TITLEPIXS };
enum TITLEBTNSTATE { TitleNormal, TitlePressed, TitleGray };

/* The title over the film, with the button that closes it */
class VTitleBar : public QLabel
{
    Q_OBJECT
public:
    VTitleBar(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VTitleBar();

    void setProBarSkin(QString path);
    void redrawbtn(TITLEPIX_IND index, TITLEBTNSTATE state);
    void repaintbtn();
    void show();
    void hide();

signals:
    void clickCloseBtn();

protected:
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void paintEvent(QPaintEvent *);

private:
    TITLEPIX_IND calcPixmapIndex(int x, int y);

    bool hidden;
    QString skinPath;
};

#endif
