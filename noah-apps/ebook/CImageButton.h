/*
 * CImageButton.h: CImageButton, a picture with a text. It stays down until PopUp(), or only
 * while it is pressed.
 *
 * Reconstructed from the vendor binary (180 bytes); member names are ours.
 */
#ifndef CIMAGEBUTTON_H
#define CIMAGEBUTTON_H

#include <qpixmap.h>
#include <qstring.h>
#include <qwidget.h>

class CImageButton : public QWidget
{
    Q_OBJECT
public:
    CImageButton(QWidget *parent, const QString &text, const QString &normal, const QString &down, bool stays);
    ~CImageButton();
    void PopUp();
    void PopDown();

signals:
    void clicked();

protected:
    void Compound();
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void mouseDoubleClickEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    QString m_text;
    QString m_normal;           /* files */
    QString m_down;
    QString m_unusedA8;
    bool m_pressed;
    bool m_stays;
    QPixmap *m_picture;
};

#endif
