#ifndef CTEXTEDIT_H
#define CTEXTEDIT_H

#include <qscrollview.h>
#include <qstring.h>
#include <qbrush.h>
#include <qpalette.h>    /* QColorGroup — the engine's +24/+32 */
#include <qcolor.h>      /* QColor — the engine's +40/+48 */
#include <qevent.h>      /* QFocusEvent/QMouseEvent/QResizeEvent — the
                          * empty event overrides */
#include "crichtext.h"

class QTimer;             /* the +60/+64 resize/autoscroll timers */
/* forward-declared (moc 2.3's grammar chokes on elaborated
 * `class X*` member declarations — use the bare name): */
class QMimeSourceFactory;
class QStyleSheet;

struct CRichTextEngine
{
    /* no user ctor — Qt's QTextViewData has none; init sets every field zeroes
     * doc_/sheet_/factory_). */
    QStyleSheet*        m_styleSheet; /* +0 — styleSheet reads it (?: defaultSheet); init zeroes it */
    CRichText*          m_richText;   /* +4  (lazy — createRichText) */
    QMimeSourceFactory* m_factory;    /* +8 */
    QString             m_text;       /* +12 */
    QString             m_q16;        /* +16 — the parse SOURCE; init sets it '<p></p>' */
    QString             m_context;    /* +20 */
    QColorGroup         m_cg24;
    QColorGroup         m_paper;      /* +32 — paperColorGroup */
    QColor              m_color40;    /* +40 — init: Qt::blue */
    QColor              m_color48;    /* +48 — init: = m_color40 */
    bool                m_flag56;     /* +56 — Qt's linkunderline (bool, not char: a
                                       * char store aliases d) */
    QTimer*             m_timer60;    /* +60 — the 'qt_resizetimer' (init stores it) */
    QTimer*             m_timer64;    /* +64 — the autoscroll timer (init stores it) */
    int                 m_format;     /* +68 — setTextFormat stores it; setText reads it (0=plain, 1=rich, 2=auto/sniff). init
      * DEFAULTS IT TO 2 */
    CRichTextFormatter* m_formatter72;
    QPoint              m_cachePt76;
    CQtTriple           m_anchorA84;
    CQtTriple           m_anchorB96;
    CQtTriple           m_anchorC108;
    /* +120: Qt's QTextViewData bitfields */
    uint selection :1;
    uint dirty :1;
    uint dragselection :1;
    uint ownpalette : 1;
                                      /* (was int m_flag120) the flag word: init's choreography |= 2, &= ~1, &= ~5, &= ~9; setText
                                       * clears bit 0; showEvent gates on bit 1; paletteChange gates on bit 3 */
};                                  /* sizeof == 124 */

class CTextEdit : public QScrollView
{
    Q_OBJECT
public:
    CTextEdit(QWidget* parent = 0, const char* name = 0);

    ~CTextEdit();

    void setText(const QString& text);

    virtual void setText(const QString& text, const QString& context);

    void setTextFormat(Qt::TextFormat fmt);

    QStyleSheet* styleSheet() const;

    CRichText* richText() const;

    void setPaper(const QBrush& b);

    virtual QString text() const;
        /* returns engine->m_text (+12) */
    virtual QString context() const;
        /* returns engine->m_context (+20) */
    const QColorGroup& paperColorGroup() const;

    const QBrush& paper();   /* returns a reference, as in Qt (vendor 32 B) */

    QMimeSourceFactory* mimeSourceFactory() const;
        /* engine->m_factory (+8) ?: QMimeSourceFactory::defaultFactory */
    void setMimeSourceFactory(QMimeSourceFactory* f);

    int heightForWidth(int width) const;

    /* uncalled in VLP: the rest of Qt 2.3's QTextView API */
    CTextEdit(const QString& text, const QString& context = QString::null,
              QWidget* parent = 0, const char* name = 0);
    void append(const QString& text);
    Qt::TextFormat textFormat() const;
    void setStyleSheet(QStyleSheet* styleSheet);
    const QBrush& paper() const;
    void setPaperColorGroup(const QColorGroup& colgrp);
    void setLinkColor(const QColor&);
    const QColor& linkColor() const;
    void setLinkUnderline(bool);
    bool linkUnderline() const;
    QString documentTitle() const;
    bool hasSelectedText() const;
private:
    QString selectedRichTextInternal() const;
public:

protected:
    void init();

    void createRichText();

    void updateLayout();

    /* selectAll — declared under public slots (moc) */

    QString selectedText() const;

    /* copy — declared under public slots (moc) */

    void clearSelection();

    void doSelection(const QPoint&);

    void focusOutEvent(QFocusEvent*);

    void viewportMouseMoveEvent(QMouseEvent*);
    void viewportResizeEvent(QResizeEvent*);

    void drawContentsOffset(QPainter* p, int ox, int oy,
                            int cx, int cy, int cw, int ch);

    void keyPressEvent(QKeyEvent*);

    void viewportMousePressEvent(QMouseEvent*);

    void viewportMouseReleaseEvent(QMouseEvent*);

    void showEvent(QShowEvent*);

    void focusInEvent(QFocusEvent*);

    void paletteChange(const QPalette&);

    void resizeEvent(QResizeEvent*);

public slots:
    /* Qt's slots, in Qt's order: the vendor's moc table is copy, selectAll, doResize,
     * clipboardChanged, doAutoScroll (2 public). */
    void copy();
    void selectAll();

private slots:
    void doResize();

    void clipboardChanged();
    void doAutoScroll();

    CRichTextEngine* m_engine;   /* +192 — the engine (sizeof 196) */
};

#endif /* CTEXTEDIT_H */