#ifndef NK2TABBAR_H
#define NK2TABBAR_H

#include <qwidget.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qmap.h>
#include <qpoint.h>
#include <qscrollview.h>
#include <qbutton.h>

/* ---- NK2TabButton — the tab-strip arrow button (QButton-derived) ---- */

class NK2TabButton : public QButton
{
public:
    NK2TabButton(const QString& normal, const QString& clickedName,
                 const QString& gray, QWidget* parent = 0,
                 const char* name = 0);

    ~NK2TabButton();

    void drawButton(QPainter*);

private:
    QImage  m_imgNormal;   /* +172 — nk2LoadPixmap(normal) when the
                            * name is not a genuine null */
    QImage  m_imgClicked;  /* +176 — nk2LoadPixmap(clickedName) when
                            * not null */
    QImage  m_imgGray;     /* +180 — nk2LoadPixmap(gray) ALWAYS */
    QString m_str184;
};

#include "nk2tabitem.h"

/* ---- NK2TabBar ---- */

class NK2TabBar : public QWidget
{
    Q_OBJECT
public:
    NK2TabBar(bool, bool, QWidget* parent = 0, const char* name = 0);

    ~NK2TabBar();

    void appendItem(QString& text);

    void insertItem(NK2TabItem* item);

    void setCurrentItem(int item);

    int  count();

    /* uncalled in VLP, names ours */
    bool flag160() const;
    bool flag161() const;
    void setFlag160(bool);
    void setFlag161(bool);
    void setSpacing(int);
    void setVisibleCount(int);
    void showLast();

public slots:
    void reNew();

    void leftbtnClicked();

    void rightbtnClicked();

    void initUI();

    void selectionChanged(int);

signals:
    void isSelected(NK2TabItem*);
    void selected(int);
        /* initUI connects it to VLInstructor::procSelectTab(int) ("2selected(int)" →
         * "1procSelectTab(int)" ) */

public:
    void leftKeyPress();

    void rightKeyPress();

protected:
    void keyPressEvent(QKeyEvent*);

    void focusInEvent(QFocusEvent*);

private:
    QMap<long, NK2TabItem*> m_map;   /* the vendor +156 */
    bool m_b160;      /* +160 = 1 (C1 init) */
    bool m_b161;      /* +161 = 1 (C1 init) */
    bool m_b162;
    bool m_b163;      /* +163 = C1 arg 3: true = horizontal scroll
                       * view (259 x 29), false = vertical (65 x 259) */
    int  m_x164;      /* +164 = 1 — the width-math factor */
    int  m_gate168;
    QString m_x172;
    int  m_x176;      /* +176 = 0: +224.x = m_x176 + 30 + m_x164 */
    int  m_x180;      /* +180 = 0: +224.y */
    int  m_btnW184;   /* +184 = 63 — the tab/button width */
    int  m_btnH188;   /* +188 = 25 — the tab/button height */
    int  m_edge192;   /* +192 = 0 — the carousel edge */
    NK2TabButton* m_right196;  /* +196 — initUI */
    NK2TabButton* m_left200;   /* +200 — initUI */
    QScrollView*  m_scroll204; /* +204 — the "scroll" container (C1) */
    int  m_count208;  /* +208 — the insert counter (= count()) */
    NK2TabItem* m_x212;

    QPoint m_pt216;   /* +216 = (-1, 0) — the left-button position */
    QPoint m_pt224;   /* +224 = (31, 0) — the scroll-view position */
    QPoint m_pt232;   /* +232 = (291, 0) on both ctor paths: where
                       * reNew puts the right button */
    int  m_cur240;    /* +240 = 0 — the current item */
};

#endif /* NK2TABBAR_H */