// AskButton: a button of the row above the text, drawn from three pictures.

#ifndef ASKBUTTON_H
#define ASKBUTTON_H

#include <qiconset.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qstring.h>

class AskButton : public QPushButton
{
    Q_OBJECT
public:
    AskButton(const QString &text, QWidget *parent, QString normal, QString pressed, QString disabled);
    AskButton(const QString &text, QWidget *parent, QPixmap &normal, QPixmap &pressed, QPixmap &disabled);
    AskButton(const QString &text, QWidget *parent, const QIconSet &icons);
    ~AskButton() {}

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
};

#endif
