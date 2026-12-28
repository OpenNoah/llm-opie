#ifndef VLESSON_H
#define VLESSON_H

#include <qlabel.h>
#ifdef NOAH_HOST_RESIZE
#include <qimage.h>
#endif
#include <qlayout.h>
#include <qpushbutton.h>
#include "nmqwidget.h"
#include "vplaylist.h"

/* A lesson: picture, the parts of the film, introduction and teacher */
class VLesson : public NMQWidget
{
    Q_OBJECT
public:
    VLesson(const char *fileName, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VLesson();

signals:
    void play();

public slots:
    void playCurVido();
    void toShowLeader();
    void toShowTeacher();
    void creatUI();

protected:
    bool eventFilter(QObject *, QEvent *);
    void keyPressEvent(QKeyEvent *);
    void showEvent(QShowEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif

private:
    void setUIContent();
    void getPlayList(const QArray<char> &data);

    QLabel *picLabel;
    VPlayList *playList;
    QPushButton *leaderBtn;
    QPushButton *teacherBtn;
    QHBoxLayout *hbox1;
    QHBoxLayout *hbox2;
    QVBoxLayout *vbox;
    char *fileName;
    QVector<T_LISTCON> list;
    bool hasList;
    int fileType;
    QRect *playRect;            // the button in the picture
#ifdef NOAH_HOST_RESIZE
    void showPicture();
    QImage picture;             // as it is in the packet
#endif
};

#endif
