// A button drawn from three pictures (libtutorship.so).
#ifndef STQSKINBUTTON_H
#define STQSKINBUTTON_H

#include <iostream>

#include <qiconset.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qstring.h>

class STQSkinButton : public QPushButton
{
    Q_OBJECT
public:
    STQSkinButton(const QString &text, QWidget *parent, QString normal, QString pressed, QString disabled);
    STQSkinButton(const QString &text, QWidget *parent, QPixmap &normal, QPixmap &pressed, QPixmap &disabled);
    STQSkinButton(const QString &text, QWidget *parent, const QIconSet &icons);
    ~STQSkinButton();

protected:
    void drawButton(QPainter *p);
    void drawButtonLabel(QPainter *p);
    void enabledChange(bool b);

protected slots:
    void slotPressed();
    void slotReleased();

private:
    QPixmap pmPressed;          // 176
    QPixmap pmNormal;           // 192
    QPixmap pmDisabled;         // 208
    QString caption;            // 224
};

#endif
