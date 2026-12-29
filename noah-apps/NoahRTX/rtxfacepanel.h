// The picture and the name of the user, above the list of friends
#ifndef RTXFACEPANEL_H
#define RTXFACEPANEL_H

#include "nk2pub.h"
#include <qimage.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <qwidget.h>

#include "noahrtx.h"

// A picture on a frame that has another picture while it is pressed
class RTXFaceLabel : public QLabel
{
    Q_OBJECT
public:
    RTXFaceLabel(QWidget *parent = 0, const char *name = 0);
    ~RTXFaceLabel();

    void setFace(QImage &img);
    void setFace(QPixmap &pm);
    void setBasemapNormal(QImage &img);
    void setBasemapClick(QImage &img);
    void setDown(bool on);
    QImage *face();

signals:
    void clicked();

protected:
    void drawContents(QPainter *p);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private:
    QImage *m_face;
    QImage *m_normal;
    QImage *m_click;
    bool m_down;
};

class RTXFacePanel : public QWidget
{
    Q_OBJECT
public:
    RTXFacePanel(QWidget *parent = 0, const char *name = 0);
    RTXFacePanel(UI_UserInfo &info, QWidget *parent = 0, const char *name = 0);
    ~RTXFacePanel();

    void setUserInfo(UI_UserInfo &info);
    UI_UserInfo &userInfo();
    void setBackgroundPixmap(const QPixmap &pm);

public slots:
    void procEditUserInfo();

protected:
    void resizeEvent(QResizeEvent *e);

private slots:
    void updateUserInfo();

private:
    void initUI();

    RTXFaceLabel *m_face;
    QLabel *m_name;
    UI_UserInfo m_info;
};

#endif
