/*
 * button.h: NKBButton, the picture button of newstandard (新课标): a flat
 * QPushButton with a normal, a pressed and a disabled picture.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0xe8); names are ours.
 */
#ifndef BUTTON_H
#define BUTTON_H

#include <qpushbutton.h>
#include <qpixmap.h>

class NKBButton : public QPushButton
{
    Q_OBJECT
public:
    NKBButton(const QPixmap &normal, const QPixmap &down, const QPixmap &disable,
              QWidget *parent = 0, const char *name = 0);
    NKBButton(const QString &normal, const QString &down, const QString &disable,
              QWidget *parent = 0, const char *name = 0);
    ~NKBButton();

    /* Never called; the vendor binary does not export their names (ours). */
    int getFlag();
    void setFlag(int flag);

    void setNormalPixmapData(const QPixmap &pix);
    void setDisablePixmapData(const QPixmap &pix);
    void setDownPixmapData(const QPixmap &pix);
    void setPixmapData(const QPixmap &normal, const QPixmap &down, const QPixmap &disable);
    void setNormalPixmapPath(const QString &path);
    void setDisablePixmapPath(const QString &path);
    void setDownPixmapPath(const QString &path);
    void setPixmapPath(const QString &normal, const QString &down, const QString &disable);
    void drawButtonBackground();

protected:
    void drawButton(QPainter *p);

private:
    int m_flag;                     /* +0xb0 zeroed, never read */
    QPixmap m_down;                 /* +0xb4 */
    QPixmap m_disable;              /* +0xc4 */
    QPixmap m_normal;               /* +0xd4 */
    QWidget *m_pParent;             /* +0xe4 its background shows through */
};

#endif
