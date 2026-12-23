#ifndef NK2SKINBUTTON_H
#define NK2SKINBUTTON_H

#include <qwidget.h>
#include <qpushbutton.h>
#include <qiconset.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qpoint.h>

class NK2SkinButton : public QPushButton
{
    Q_OBJECT
public:
    NK2SkinButton(QWidget* parent, const QPixmap& pm0, const QPixmap& pm1,
                  const QPixmap& pm2, const QString& caption,
                  bool b = false, const char* name = 0);

    enum E_STATE { ES_State0 = 0, ES_State1 = 1, ES_State2 = 2, ES_State3 = 3 };

    void    setCaptionButton(bool);       /* [this+252] = b (tail-store) */
    void    setMargin(int);               /* [this+248] = m (tail-store) */
    void    initVar();                    /* setPixmap(pmNormal); margin=2;
                                             flag252/253/254 = 0 */
    void    setText(const QString&);      /* m_caption = s — the BASE
                                             QButton::setText is NOT called
                                             (the skin button draws its own
                                             label) */
    QString text() const;                 /* return m_caption (copy) */
    void    click(QPoint p);              /* if (captionButton && popup())
                                             popup()->exec(&p, 0);
                                             else QButton::clicked() */
    void    drawButtonLabel(QPainter*);
    void    hide();                       /* [zero-slot call — inferred
                                             QWidget::hide] + if
                                             (captionButton) repaintTitleBar */
    void    show();                       /* ditto (show) */
    void    enabledChange(bool);          /* setPixmap(e ? pmState2 :
                                             pmNormal) + [zero-slot X2 —
                                             omitted] + if (captionButton)
                                             repaintTitleBar */

    void    setIconSet(const QIconSet&);
    void setIconSet(const QPixmap& normal, const QPixmap& pressed, const QPixmap& state2);
    QPixmap* pixmap(E_STATE) const;
    QPixmap* pixmap() const;

    void    drawButton(QPainter*);

protected slots:
    /* slotPressed/slotReleased — the state-pixmap swaps (QButton::
     * setPixmap). Declared slots: the vendor keeps them as T symbols and
     * in the dead secondary-vtable pair table; the connect surface may
     * reach them by name. */
    void    slotPressed();                /* QButton::setPixmap(m_pmPressed) */
    void    slotReleased();               /* QButton::setPixmap(m_pmNormal) */

signals:
    void repaintTitleBar();               /* the vendor's moc signal body
                                             = activate_signal("repaintTitleBar()") */

protected:
    QPixmap m_pmNormal;                   /* +176 */
    QPixmap m_pmPressed;                  /* +192 */
    QPixmap m_pmState2;                   /* +208 */
    QPixmap m_pmFallback;                 /* +224 */
    QString m_caption;                    /* +240 */
    bool    m_ctorFlag;                   /* +244 (the ctor bool arg) */
    int     m_margin;                     /* +248 (setMargin; initVar = 2) */
    bool    m_captionButton;              /* +252 (setCaptionButton) */
    bool    m_flag253;                    /* +253 */
    bool    m_flag254;                    /* +254 */
};

#endif /* NK2SKINBUTTON_H */