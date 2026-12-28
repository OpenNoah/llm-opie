// EKQSkinButton: a button drawn from three pictures, or a coloured text without them.

#ifndef EKQSKINBUTTON_H
#define EKQSKINBUTTON_H

#include <iostream>

#include <qcolor.h>
#include <qiconset.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qstring.h>

class EKQSkinButton : public QPushButton
{
    Q_OBJECT
public:
    EKQSkinButton(const QString &text, QWidget *parent, QString normal, QString pressed, QString disabled);
    EKQSkinButton(const QString &text, QWidget *parent, QPixmap &normal, QPixmap &pressed, QPixmap &disabled);
    EKQSkinButton(const QString &text, QWidget *parent, const QIconSet &icons);
    ~EKQSkinButton();

    void setTextColor(const QColor &color);
    void setTextUnderLine(bool on);

protected:
    void drawButton(QPainter *p);
    void drawButtonLabel(QPainter *p);
    void enabledChange(bool b);

protected slots:
    void slotPressed();
    void slotReleased();

private:
    QPixmap m_pressed;
    QPixmap m_normal;
    QPixmap m_disabled;
    QString m_text;
    QColor m_color;
    bool m_underline;               // RE: vendor: set by one constructor only
};

#endif
