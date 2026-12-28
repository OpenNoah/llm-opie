// NK2QTabBar: Qt 2.3.10's QTabBar with pictures instead of texts, twelve to a page (libAskEdit.so).
// After qtabbar.h of Qt/Embedded 2.3.10, Copyright (C) 1992-2000 Trolltech AS (GPL).
#ifndef NK2QTABBAR_H
#define NK2QTABBAR_H

#include <qwidget.h>
#include <qlist.h>
#include <qpixmap.h>

class NK2QTab
{
    friend class NK2QTabBar;
public:
    NK2QTab(const QString &name) : name(name), enabled(TRUE), id(0) {}
    virtual ~NK2QTab();

private:
    QString label;              // 4
    QString name;               // 8: of the picture, without path and ".png"
    QRect r;                    // 12
    bool enabled;               // 28
    int id;                     // 32
    QPixmap pix;                // 36
};

struct NK2QTabPrivate;

class NK2QTabBar : public QWidget
{
    Q_OBJECT
public:
    NK2QTabBar(QWidget *parent = 0, const char *name = 0);
    ~NK2QTabBar();

    enum Shape { RoundedAbove, RoundedBelow, TriangularAbove, TriangularBelow };

    Shape shape() const;
    virtual void setShape(Shape);

    void show();

    virtual int addTab(NK2QTab *);
    virtual int insertTab(NK2QTab *, int index = -1);
    virtual void removeTab(NK2QTab *);

    virtual void setTabEnabled(int, bool);
    bool isTabEnabled(int) const;

    QSize sizeHint() const;
    QSize minimumSizeHint() const;
    QSizePolicy sizePolicy() const;

    int currentTab() const;
    int keyboardFocusTab() const;

    NK2QTab *tab(int);
    int count() const;

    virtual void layoutTabs();

public slots:
    virtual void setCurrentTab(int);
    virtual void setCurrentTab(NK2QTab *);

signals:
    void selected(int);
    void clicked();

protected:
    virtual void paint(QPainter *, NK2QTab *, bool) const;
    virtual void paintLabel(QPainter *, const QRect &, NK2QTab *, bool) const;

    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);

    virtual NK2QTab *selectTab(const QPoint &p) const;
    void updateMask();

    void resizeEvent(QResizeEvent *);
    void paintEvent(QPaintEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void keyPressEvent(QKeyEvent *);
    void styleChange(QStyle &);

    QList<NK2QTab> *tabList();

private slots:
    void scrollTabs();

private:
    void makeVisible(NK2QTab *t = 0);
    void updateArrowButtons();
    void resetTabRect();

    QList<NK2QTab> *l;          // 156
    QList<NK2QTab> *lstatic;    // 160
    NK2QTabPrivate *d;          // 164
    int page;                   // 168
    int start;                  // 172
    int stop;                   // 176
};

#endif
