/*
 * CBottomBar.h: CBottomBar, the line below the text: the page and four buttons.
 *
 * Reconstructed from the vendor binary (252 bytes); member names are ours.
 */
#ifndef CBOTTOMBAR_H
#define CBOTTOMBAR_H

#include <qlabel.h>
#include <qstring.h>

class NK2SkinButton;

enum E_BUTTONTYPE { BTN_START = 0, BTN_PREV = 1, BTN_NEXT = 2, BTN_END = 3, BTN_ALL = 4 };

class CBottomBar : public QLabel
{
    Q_OBJECT
public:
    CBottomBar(QWidget *parent, int x, int y, int w, int h);
    ~CBottomBar();
    void ShowTotalPage(unsigned long pages);
    void ShowCurrentPage(unsigned long page);
    void SetButton(E_BUTTONTYPE type, bool on);
    void Clear();

signals:
    void ButtonClicked(E_BUTTONTYPE type);

protected:
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif
    void paintEvent(QPaintEvent *e);
    void DrawText();

private slots:
    void btnStartPageClicked();
    void btnEndPageClicked();
    void btnPrevPageClicked();
    void btnNextPageClicked();

private:
    QString m_current;
    QString m_total;
    NK2SkinButton *m_start;
    NK2SkinButton *m_end;
    NK2SkinButton *m_prev;
    NK2SkinButton *m_next;
};

#endif
