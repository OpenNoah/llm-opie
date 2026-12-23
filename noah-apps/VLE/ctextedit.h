/* ctextedit.h: the rich text editor widget over crichtext (see ctextedit.cpp). */
#ifndef CTEXTEDIT_H
#define CTEXTEDIT_H


#include <qscrollview.h>
#include <qstring.h>
#include <qbrush.h>
#include <qpalette.h>    /* QColorGroup — the engine's +24/+32 (8 B) */
#include <qcolor.h>      /* QColor — the engine's +40/+48 */
#include <qevent.h>      /* QFocusEvent/QMouseEvent/QResizeEvent — the
                          * empty event overrides */
class QTimer;             /* the +60/+64 resize/autoscroll timers */
/* forward-declared (moc 2.3's grammar chokes on elaborated
 * `class X*` member declarations — use the bare name): */
class QMimeSourceFactory;
class QStyleSheet;

struct CRichTextEngine;       /* Qt's QTextViewData, in ctextedit.cpp */
class CRichText;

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
        /* vendor @0x4e5854 (204 B) — engine+24 AND engine+32
         * .setBrush(role, b) + the viewport repaint — future round */
    virtual QString text() const;      /* virtual in the vendor (vtable +552; 2026-12-18) */
        /* vendor @0x4e5628 (72 B) — returns engine->m_text (+12) */
    virtual QString context() const;   /* virtual in the vendor (vtable +556) */
        /* vendor @0x4e55e0 (72 B) — returns engine->m_context (+20) */
    const QColorGroup& paperColorGroup() const;
        /* vendor @0x4e5304 (12 B) — returns engine+32 */
    const QBrush& paper();   /* returns a reference, as in Qt (vendor 32 B) */
        /* vendor @0x4e57d4 (32 B) — engine+32 .brush(Base=9) */
    QMimeSourceFactory* mimeSourceFactory() const;
        /* vendor @0x4e5920 (52 B) — engine->m_factory (+8) ?:
         * QMimeSourceFactory::defaultFactory() */
    void setMimeSourceFactory(QMimeSourceFactory* f);
    int heightForWidth(int width) const;

protected:
    void init();
    void createRichText();
        /* vendor @0x4e858c (4608 B): Qt 2.3's
         * QTextView::createRichText; fdiff-identical (see the cpp). */
    void updateLayout();
    /* selectAll() — declared under public slots (moc, 2026-12-18) */
    QString selectedText() const;
    /* copy() — declared under public slots (moc, 2026-12-18) */
    void clearSelection();
    void doSelection(const QPoint&);

    /* the EMPTY event overrides (@0x4e533c-0x4e5404 — each just
     * `jr ra`): the vendor SUPPRESSES the QScrollView/QWidget base
     * behavior (a quirk — reproduced so the vtable matches). */
    void focusOutEvent(QFocusEvent*);
    /* clipboardChanged() — a private slot (moc, 2026-12-18) */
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
    /* Qt's slots, in Qt's order: the vendor's moc table is copy,
     * selectAll, doResize, clipboardChanged, doAutoScroll (2 public)
     * (2026-12-18). */
    void copy();
    void selectAll();

private slots:
    void doResize();
    void clipboardChanged();
    void doAutoScroll();

    CRichTextEngine* m_engine;   /* +192 — the engine (sizeof 196) */
};

#endif /* CTEXTEDIT_H */