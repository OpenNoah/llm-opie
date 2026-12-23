/*
 * myskinbutton.h: MySkinButton, a push button drawn from three pictures
 * (normal, pressed, disabled). An early form of HandBookcase's NK2SkinButton;
 * the vendor's unit and rate apps carry the same class.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 228); member names are ours.
 */
#ifndef MYSKINBUTTON_H
#define MYSKINBUTTON_H

#include <iostream>
#include <qpushbutton.h>
#include <qpixmap.h>
#include <qiconset.h>
#include <qstring.h>

class MySkinButton : public QPushButton
{
    Q_OBJECT
public:
    MySkinButton(const QString &text, QWidget *parent, const QString &normal,
                 const QString &pressed, const QString &disabled);
    MySkinButton(const QString &text, QWidget *parent, QPixmap &normal, QPixmap &pressed,
                 QPixmap &disabled);
    MySkinButton(const QString &text, QWidget *parent, QIconSet &icons);
    ~MySkinButton() {}

    QPixmap m_pressed;          /* +0xb0 */
    QPixmap m_normal;           /* +0xc0 the windows swap this one for the selected look */
    QPixmap m_disabled;         /* +0xd0 */
    QString m_text;             /* +0xe0 shown when there is no picture */

protected:
    void drawButton(QPainter *p);
    void drawButtonLabel(QPainter *p);
    void enabledChange(bool enabled);

protected slots:
    void slotPressed();
    void slotReleased();
};

#endif
