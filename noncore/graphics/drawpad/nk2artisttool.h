#ifndef NK2ARTISTTOOL_H
#define NK2ARTISTTOOL_H

// np1501: the tools on the left side of the window

#include <qbuttongroup.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qwidget.h>

// A button made of three pictures. A click changes its state.
class NK2Button : public QPushButton
{
    Q_OBJECT

public:
    NK2Button(QPixmap& normal, QPixmap& pressed, QPixmap& on, QWidget* parent = 0, const char* name = 0);
    ~NK2Button();

    void setDown(bool down);
    const QPixmap* pixmap() const;

signals:
    void clicked();

protected:
    void drawButton(QPainter* p);
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);

private:
    QPixmap m_normal;
    QPixmap m_pressed;
    QPixmap m_on;
    bool m_down;
};

class NK2ArtistTool : public QWidget
{
    Q_OBJECT

public:
    // the number of a tool is the place of its button in the group
    enum Mode { Select, Line, Rectangle, Ellipse, Pencil, Fill, Stamp, Eraser, Color, EyeDropper, Text };

    NK2ArtistTool(QWidget* parent = 0, const char* name = 0);
    ~NK2ArtistTool();

    void setToolBtnOn(int mode);
    int lastMode() { return m_lastMode; }

public slots:
    void showToolItem(int mode);
    void showToolItemStamp(int mode);
    void setLineWidth(int item);
    void setRectStyle(int item);
    void setCircleStyle(int item);
    void setPenWidth(int item);
    void setEraseRect(int item);
    void dispCurrColor(const QColor& color, int n);

signals:
    void setPainterMode(int mode, int item);
    void dispStampDlg();
    void dispColorDlg();

private:
    void initUI();
    void loadLineItem();
    void loadRectItem();
    void loadCircleItem();
    void loadPenItem();
    void loadEraseItem();
    void clearItemGruop();
    void releaseToolItemPionter();

    NK2Button* m_pSelectBtn;
    NK2Button* m_pLineBtn;
    NK2Button* m_pRectBtn;
    NK2Button* m_pEllipseBtn;
    NK2Button* m_pPencilBtn;
    NK2Button* m_pFillBtn;
    NK2Button* m_pStampBtn;
    NK2Button* m_pEraserBtn;
    NK2Button* m_pTextBtn;
    QPushButton* m_pColorBtn;
    NK2Button* m_pEyeDropperBtn;

    // up to three buttons for the width or the style of the tool
    NK2Button* m_pItem1;
    NK2Button* m_pItem2;
    NK2Button* m_pItem3;
    NK2Button* m_pItem4;

    QButtonGroup m_toolGroup;
    QButtonGroup m_itemGroup;
    QButton* m_pButton;
    int m_mode;
    int m_lastMode;
    int m_item;
};

#endif // NK2ARTISTTOOL_H
