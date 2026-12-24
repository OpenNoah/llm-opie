#ifndef NK2SKINBUTTON_H
#define NK2SKINBUTTON_H

// np1501: a button drawn from three pictures (normal, pressed, disabled) or as plain text; not used.
// Older than the copies of the search programs (noah-apps/nk2public) and VLE.

#include <qpushbutton.h>
#include <qiconset.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qpoint.h>

class NK2SkinButton : public QPushButton
{
    Q_OBJECT
public:
    enum E_STATE { ES_Normal = 0, ES_Pressed = 1, ES_Disabled = 2 };

    NK2SkinButton(QWidget *parent, const QPixmap &normal, const QPixmap &pressed,
                  const QPixmap &disabled, const QString &text, bool stretch = FALSE,
                  const char *name = 0);
    NK2SkinButton(QWidget *parent, const QIconSet &icons, const QString &text,
                  bool stretch = FALSE, const char *name = 0);
    NK2SkinButton(const QPixmap &normal, const QPixmap &pressed, const QPixmap &disabled,
                  QWidget *parent = 0);
    ~NK2SkinButton();

    void setTextUnderLine(bool b);
    void setMargin(int m);
    int margin() const;
    void setStretch(bool b);
    bool stretch() const;
    void setCaptionButton(bool b);
    bool isCaptionButton() const;
    void setTextColor(const QColor &c);
    QString text() const;
    virtual void setText(const QString &s);
    QIconSet iconSet() const;
    void setIconSet(const QIconSet &icons);
    void click();
    const QPixmap *pixmap(E_STATE state) const;
    const QPixmap *pixmap() const;

    virtual void hide();
    virtual void show();

protected:
    virtual void enabledChange(bool);
    virtual void drawButton(QPainter *p);
    virtual void drawButtonLabel(QPainter *p);
    void initVar();

protected slots:
    void slotPressed();
    void slotReleased();

signals:
    void repaintTitleBar();

private:
    QString m_text;
    bool    m_stretch;          // set: the button keeps its size (no fit to the contents)
    QPixmap m_pmNormal;
    QPixmap m_pmPressed;
    QPixmap m_pmDisabled;
    int     m_margin;
    bool    m_captionButton;
    bool    m_underline;
};

#endif // NK2SKINBUTTON_H
