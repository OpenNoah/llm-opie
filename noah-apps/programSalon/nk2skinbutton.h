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
        NK2SkinButton(QWidget* parent, const QPixmap& pm0, const QPixmap& pm1,
                  const QPixmap& pm2, const QPixmap& pm3, const QString& caption,
                  bool b, const char* name);
    NK2SkinButton(QWidget* parent, const QIconSet& ic, const QString& caption,
                  bool b, const char* name);
    ~NK2SkinButton();

    enum E_STATE { ES_State0 = 0, ES_State1 = 1, ES_State2 = 2, ES_State3 = 3 };

    void    setCaptionButton(bool);
    void    setMargin(int);
    void    setTextUnderLine(bool);
    void    setFrame(bool);
#ifdef NK2_GRAY_TEXT                      /* NoahRTX */
    void    setGrayTextColor(const QColor&);
#endif
    int     margin() const;
    void    setCtorFlag(bool);
    bool    ctorFlag() const;
    bool    isCaptionButton() const;
    void    setTextColor(const QColor&);
    QIconSet iconSet() const;
    void    initVar();                    /* setPixmap(pmNormal); margin=2;
                                             captionButton, underLine,
                                             frame = 0 */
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

    void    setIconSet(const QPixmap&, const QPixmap&, const QPixmap&);
    void    setIconSet(const QIconSet&);  /* the three QIconSet::pixmap(Automatic, Mode) extractions: Normal → m_pmNormal (+176), Active →
   * m_pmPressed (+192), Disabled → m_pmState2 (+208); then if (m_captionButton) emit
   * repaintTitleBar */

    QPixmap* pixmap(E_STATE) const;
    QPixmap* pixmap() const;

    void    drawButton(QPainter*);

protected:
    void    keyPressEvent(QKeyEvent*);

protected slots:   /* vendor moc access 1 (both) */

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
    bool    m_underLine;                  /* +253 */
    bool    m_frame;                      /* +254 */
#ifdef NK2_GRAY_TEXT
    QColor  m_grayTextColor;              /* +256 */
#endif
};

#endif /* NK2SKINBUTTON_H */