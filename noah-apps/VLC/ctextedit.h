/* ctextedit.h: the rich text editor widget over crichtext (see ctextedit.cpp). */
#ifndef CTEXTEDIT_H
#define CTEXTEDIT_H

#include <qscrollview.h>
#include <qstring.h>
#include <qbrush.h>
#include <qpalette.h>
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
    virtual QString text() const;
    virtual QString context() const;   /* virtual in the vendor (vtable +556) */
    const QColorGroup& paperColorGroup() const;
    const QBrush& paper();   /* returns a reference, as in Qt (vendor 32 B) */
    QMimeSourceFactory* mimeSourceFactory() const;
    void setMimeSourceFactory(QMimeSourceFactory* f);
    int heightForWidth(int width) const;

protected:
    void init();
    void createRichText();
    void updateLayout();
    QString selectedText() const;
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
    void copy();
    void selectAll();

private slots:
    void doResize();
    void clipboardChanged();
    void doAutoScroll();

    CRichTextEngine* m_engine;   /* +192 — the engine (sizeof 196) */
};

#endif /* CTEXTEDIT_H */