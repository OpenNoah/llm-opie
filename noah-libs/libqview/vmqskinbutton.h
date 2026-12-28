// A button drawn from three pictures (libqview.so).
#ifndef VMQSKINBUTTON_H
#define VMQSKINBUTTON_H

#include <iostream>

#include <qiconset.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qstring.h>

class VMQSkinButton : public QPushButton
{
    Q_OBJECT
public:
    VMQSkinButton(const QString &text, QWidget *parent, QString normal, QString pressed, QString disabled);
    VMQSkinButton(const QString &text, QWidget *parent, QPixmap &normal, QPixmap &pressed, QPixmap &disabled);
    VMQSkinButton(const QString &text, QWidget *parent, const QIconSet &icons);
    ~VMQSkinButton();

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
