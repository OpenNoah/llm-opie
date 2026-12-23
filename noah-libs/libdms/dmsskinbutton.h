#ifndef DMSSKINBUTTON_H
#define DMSSKINBUTTON_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qcolor.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qstring.h>

class QIconSet;
class QPainter;
class QWidget;

class DmsSkinButton : public QPushButton
{
    Q_OBJECT
public:
    enum E_STATE { ES_Normal = 0, ES_Pressed = 1, ES_Disabled = 2 };

public:
    DmsSkinButton(QWidget *, const QIconSet &, const QString &, bool, const char *name = 0);
    DmsSkinButton(QWidget *, const QPixmap &, const QPixmap &, const QPixmap &, const QString &,
                  bool, const char *name = 0);
    virtual ~DmsSkinButton();
    virtual void drawButton(QPainter *);
    virtual void setText(const QString &);
    virtual void drawButtonLabel(QPainter *);
    virtual void enabledChange(bool);
    virtual void show();
    virtual void hide();
    QPixmap *pixmap() const;
    void click();
    void setIconSet(const QIconSet &);
    QIconSet iconSet() const;
    QString text() const;
    void setTextColor(const QColor &);
    bool isCaptionButton();
    void setCaptionButton(bool);
    bool stretch() const;
    void setStretch(bool);
    int margin() const;
    void setMargin(int);
    void setTextUnderLine(bool);
    QPixmap *pixmap(DmsSkinButton::E_STATE) const;
    void initVar();

public slots:
    void slotPressed();
    void slotReleased();

signals:
    void repaintTitleBar();

public:
    QString                 m_176;
    bool                    m_180;
    QPixmap                 m_184;
    QPixmap                 m_200;
    QPixmap                 m_216;
    int                     m_232;
    bool                    m_236;
    bool                    m_237;
};

#endif
