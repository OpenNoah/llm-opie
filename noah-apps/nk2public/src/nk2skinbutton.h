#ifndef NK2SKINBUTTON_H
#define NK2SKINBUTTON_H

// NK2SkinButton: a QPushButton drawn from three pictures (normal, pressed, disabled) or
// as plain text; as a title-bar button (MyToolBar child) it asks the window to redraw
// the title bar when it changes. The search apps' revision of the NK2 framework class
// (VLE has an older one: noah-apps/VLE/nk2skinbutton.h).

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
    ~NK2SkinButton();

    // The vendor's unreferenced members (not in the dynamic symbol table, see the
    // notes): margin(), stretch(), iconSet() and setIconSet(normal, pressed, disabled).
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
    void setIconSet(const QPixmap &normal, const QPixmap &pressed, const QPixmap &disabled);
    void setIconSet(const QIconSet &icons);
    void click(QPoint p);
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
