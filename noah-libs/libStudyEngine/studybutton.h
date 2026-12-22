/*
 * studybutton.h: StudyButton, the picture button of the exam window (232
 * bytes).
 */
#ifndef STUDYBUTTON_H
#define STUDYBUTTON_H

#include <qpushbutton.h>
#include <qpixmap.h>

class StudyButton : public QPushButton
{
    Q_OBJECT
public:
    StudyButton(const QString &normal, const QString &down, const QString &disabled,
                QWidget *parent = 0, const char *name = 0);
    StudyButton(const QPixmap &normal, const QPixmap &down, const QPixmap &disabled,
                QWidget *parent = 0, const char *name = 0);
    ~StudyButton();

    void setPixmapPath(const QString &normal, const QString &down, const QString &disabled);
    void setDownPixmapPath(const QString &path);
    void setDisablePixmapPath(const QString &path);
    void setNormalPixmapPath(const QString &path);
    void setPixmapData(const QPixmap &normal, const QPixmap &down, const QPixmap &disabled);
    void setDownPixmapData(const QPixmap &pixmap);
    void setDisablePixmapData(const QPixmap &pixmap);
    void setNormalPixmapData(const QPixmap &pixmap);
    void setTag(int tag);
    int getTag() const;

protected:
    virtual void drawButton(QPainter *p);
    void drawButtonBackground();

private:
    int m_tag;                      /* +0xb0 */
    QPixmap m_down;                 /* +0xb4 */
    QPixmap m_disabled;             /* +0xc4 */
    QPixmap m_normal;               /* +0xd4 */
    QWidget *m_parent;              /* +0xe4 */
};

#endif
