#include "nk2artisttool.h"

#include "qembed.h"

#include <iostream>
#include <stdio.h>

#include <qpainter.h>

// red, green, blue; the same as p_ColorArray
int ColorArray[30][3] = {
    { 255, 255, 255 }, { 200, 200, 200 }, { 150, 150, 150 }, { 100, 100, 100 }, { 50, 50, 50 }, { 0, 0, 0 },
    { 255, 0, 0 }, { 255, 128, 0 }, { 255, 255, 0 }, { 128, 255, 0 }, { 0, 255, 0 }, { 0, 255, 128 },
    { 128, 0, 0 }, { 128, 64, 0 }, { 128, 128, 0 }, { 64, 128, 0 }, { 0, 128, 0 }, { 0, 128, 64 },
    { 0, 255, 255 }, { 0, 128, 255 }, { 0, 0, 255 }, { 128, 0, 255 }, { 255, 0, 255 }, { 255, 0, 128 },
    { 0, 128, 128 }, { 0, 64, 128 }, { 0, 0, 128 }, { 64, 0, 128 }, { 128, 0, 128 }, { 128, 0, 64 }
};

NK2Button::NK2Button(QPixmap& normal, QPixmap& pressed, QPixmap& on, QWidget* parent, const char* name)
    : QPushButton(parent, name), m_normal(normal), m_pressed(pressed), m_on(on)
{
    setFocusPolicy(NoFocus);
    setFlat(true);
    m_down = false;
    QButton::setPixmap(m_normal);
}

NK2Button::~NK2Button()
{
}

const QPixmap* NK2Button::pixmap() const
{
    if (m_down)
        return &m_on;
    return &m_normal;
}

void NK2Button::drawButton(QPainter* p)
{
    if (p == NULL) {
        fprintf(stderr, "---------drawButton::QPainter=NULL \n");
        return;
    }
    const QPixmap* pm = pixmap();
    QSize sz = size();
    if (parentWidget()) {
        QPixmap back(sz);
        back.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), back);
    }
    if (pm && !pm->isNull()) {
        QImage img;
        img = *pm;
        img = img.smoothScale(sz.width(), sz.height());
        p->drawImage(0, 0, img);
    } else {
        fprintf(stderr, "---------drawButton::pixmap=NULL \n");
    }
}

void NK2Button::mousePressEvent(QMouseEvent*)
{
    if (!m_down)
        setPixmap(m_pressed);
    update();
}

void NK2Button::mouseReleaseEvent(QMouseEvent*)
{
    if (m_down) {
        setPixmap(m_normal);
        m_down = false;
    } else {
        setPixmap(m_on);
        m_down = true;
    }
    update();
    emit clicked();
}

void NK2Button::setDown(bool down)
{
    if (down) {
        setPixmap(m_on);
        m_down = true;
    } else {
        setPixmap(m_normal);
        m_down = false;
    }
    update();
}

NK2ArtistTool::NK2ArtistTool(QWidget* parent, const char* name)
    : QWidget(parent, name)
{
    QPixmap back;
    back.convertFromImage(qembed_findImage("bg"));
    QWidget::setBackgroundPixmap(back);
    setFixedSize(back.width(), back.height());
    initUI();
}

NK2ArtistTool::~NK2ArtistTool()
{
}

void NK2ArtistTool::initUI()
{
    QPixmap select;
    QPixmap selectSel;
    select.convertFromImage(qembed_findImage("selecttool"));
    selectSel.convertFromImage(qembed_findImage("selecttool_sel"));
    m_pSelectBtn = new NK2Button(select, selectSel, selectSel, this);
    m_pSelectBtn->setGeometry(4, 1, 23, 23);

    QPixmap line;
    QPixmap lineSel;
    line.convertFromImage(qembed_findImage("linetool"));
    lineSel.convertFromImage(qembed_findImage("linetool_sel"));
    m_pLineBtn = new NK2Button(line, lineSel, lineSel, this);
    m_pLineBtn->setGeometry(28, 1, 23, 23);

    QPixmap rect;
    QPixmap rectSel;
    rect.convertFromImage(qembed_findImage("recttool"));
    rectSel.convertFromImage(qembed_findImage("recttool_sel"));
    m_pRectBtn = new NK2Button(rect, rectSel, rectSel, this);
    m_pRectBtn->setGeometry(4, 25, 23, 23);

    QPixmap ellipse;
    QPixmap ellipseSel;
    ellipse.convertFromImage(qembed_findImage("ellipse"));
    ellipseSel.convertFromImage(qembed_findImage("ellipse_sel"));
    m_pEllipseBtn = new NK2Button(ellipse, ellipseSel, ellipseSel, this);
    m_pEllipseBtn->setGeometry(28, 25, 23, 23);

    QPixmap pencil;
    QPixmap pencilSel;
    pencil.convertFromImage(qembed_findImage("penciltool"));
    pencilSel.convertFromImage(qembed_findImage("penciltool_sel"));
    m_pPencilBtn = new NK2Button(pencil, pencilSel, pencilSel, this);
    m_pPencilBtn->setGeometry(4, 49, 23, 23);
    m_pPencilBtn->setDown(true);

    QPixmap fill;
    QPixmap fillSel;
    fill.convertFromImage(qembed_findImage("fill"));
    fillSel.convertFromImage(qembed_findImage("fill_sel"));
    m_pFillBtn = new NK2Button(fill, fillSel, fillSel, this);
    m_pFillBtn->setGeometry(28, 49, 23, 23);

    QPixmap stamp;
    QPixmap stampSel;
    stamp.convertFromImage(qembed_findImage("stamp"));
    stampSel.convertFromImage(qembed_findImage("stamp_sel"));
    m_pStampBtn = new NK2Button(stamp, stampSel, stampSel, this);
    m_pStampBtn->setGeometry(4, 73, 23, 23);

    QPixmap eraser;
    QPixmap eraserSel;
    eraser.convertFromImage(qembed_findImage("eraser"));
    eraserSel.convertFromImage(qembed_findImage("eraser_sel"));
    m_pEraserBtn = new NK2Button(eraser, eraserSel, eraserSel, this);
    m_pEraserBtn->setGeometry(28, 73, 23, 23);

    QPixmap color;
    color.convertFromImage(qembed_findImage("color"));
    m_pColorBtn = new QPushButton(this);
    m_pColorBtn->setPixmap(color);
    m_pColorBtn->setFlat(true);
    m_pColorBtn->setFocusPolicy(NoFocus);
    m_pColorBtn->setGeometry(4, 121, 23, 23);

    QPixmap eyeDropper;
    eyeDropper.convertFromImage(qembed_findImage("eyedropper"));
    m_pEyeDropperBtn = new NK2Button(eyeDropper, eyeDropper, eyeDropper, this);
    m_pEyeDropperBtn->setGeometry(28, 97, 23, 23);

    QPixmap text;
    QPixmap textSel;
    text.convertFromImage(qembed_findImage("text"));
    textSel.convertFromImage(qembed_findImage("text_sel"));
    m_pTextBtn = new NK2Button(text, textSel, textSel, this);
    m_pTextBtn->setGeometry(4, 97, 23, 23);

    m_toolGroup.insert(m_pSelectBtn);
    m_toolGroup.insert(m_pLineBtn);
    m_toolGroup.insert(m_pRectBtn);
    m_toolGroup.insert(m_pEllipseBtn);
    m_toolGroup.insert(m_pPencilBtn);
    m_toolGroup.insert(m_pFillBtn);
    m_toolGroup.insert(m_pStampBtn);
    m_toolGroup.insert(m_pEraserBtn);
    m_toolGroup.insert(m_pColorBtn);
    m_toolGroup.insert(m_pEyeDropperBtn);
    m_toolGroup.insert(m_pTextBtn);
    connect(&m_toolGroup, SIGNAL(clicked(int)), this, SLOT(showToolItem(int)));

    m_pItem1 = 0;
    m_pItem2 = 0;
    m_pItem3 = 0;
    m_pItem4 = 0;
    loadPenItem();
    m_mode = Pencil;
    m_lastMode = Pencil;
    m_item = 0;
    m_pButton = 0;
}

void NK2ArtistTool::loadLineItem()
{
    QPixmap normal;
    QPixmap selected;
    normal.convertFromImage(qembed_findImage("line_01"));
    selected.convertFromImage(qembed_findImage("line_01_sel"));
    m_pItem1 = new NK2Button(normal, selected, selected, this);
    m_pItem1->setGeometry(6, 158, 20, 20);
    m_pItem1->setDown(true);
    m_pItem1->show();

    QPixmap normal2;
    QPixmap selected2;
    normal2.convertFromImage(qembed_findImage("line_02"));
    selected2.convertFromImage(qembed_findImage("line_02_sel"));
    m_pItem2 = new NK2Button(normal2, selected2, selected2, this);
    m_pItem2->setGeometry(28, 158, 20, 20);
    m_pItem2->show();

    QPixmap normal3;
    QPixmap selected3;
    normal3.convertFromImage(qembed_findImage("line_03"));
    selected3.convertFromImage(qembed_findImage("line_03_sel"));
    m_pItem3 = new NK2Button(normal3, selected3, selected3, this);
    m_pItem3->setGeometry(6, 180, 20, 20);
    m_pItem3->show();

    m_itemGroup.insert(m_pItem1);
    m_itemGroup.insert(m_pItem2);
    m_itemGroup.insert(m_pItem3);
    connect(&m_itemGroup, SIGNAL(clicked(int)), this, SLOT(setLineWidth(int)));
    m_item = 0;
}

void NK2ArtistTool::loadRectItem()
{
    QPixmap normal;
    QPixmap selected;
    normal.convertFromImage(qembed_findImage("rect_01"));
    selected.convertFromImage(qembed_findImage("rect_01_sel"));
    m_pItem1 = new NK2Button(normal, selected, selected, this);
    m_pItem1->setGeometry(6, 158, 20, 20);
    m_pItem1->setDown(true);
    m_pItem1->show();

    QPixmap normal2;
    QPixmap selected2;
    normal2.convertFromImage(qembed_findImage("rect_02"));
    selected2.convertFromImage(qembed_findImage("rect_02_sel"));
    m_pItem2 = new NK2Button(normal2, selected2, selected2, this);
    m_pItem2->setGeometry(28, 158, 20, 20);
    m_pItem2->show();

    QPixmap normal3;
    QPixmap selected3;
    normal3.convertFromImage(qembed_findImage("rect_03"));
    selected3.convertFromImage(qembed_findImage("rect_03_sel"));
    m_pItem3 = new NK2Button(normal3, selected3, selected3, this);
    m_pItem3->setGeometry(6, 180, 20, 20);
    m_pItem3->show();

    m_itemGroup.insert(m_pItem1);
    m_itemGroup.insert(m_pItem2);
    m_itemGroup.insert(m_pItem3);
    connect(&m_itemGroup, SIGNAL(clicked(int)), this, SLOT(setRectStyle(int)));
    m_item = 0;
}

void NK2ArtistTool::loadCircleItem()
{
    QPixmap normal;
    QPixmap selected;
    normal.convertFromImage(qembed_findImage("ellipse_01"));
    selected.convertFromImage(qembed_findImage("ellipse_01_sel"));
    m_pItem1 = new NK2Button(normal, selected, selected, this);
    m_pItem1->setGeometry(6, 158, 20, 20);
    m_pItem1->setDown(true);
    m_pItem1->show();

    QPixmap normal2;
    QPixmap selected2;
    normal2.convertFromImage(qembed_findImage("ellipse_02"));
    selected2.convertFromImage(qembed_findImage("ellipse_02_sel"));
    m_pItem2 = new NK2Button(normal2, selected2, selected2, this);
    m_pItem2->setGeometry(28, 158, 20, 20);
    m_pItem2->show();

    QPixmap normal3;
    QPixmap selected3;
    normal3.convertFromImage(qembed_findImage("ellipse_03"));
    selected3.convertFromImage(qembed_findImage("ellipse_03_sel"));
    m_pItem3 = new NK2Button(normal3, selected3, selected3, this);
    m_pItem3->setGeometry(6, 180, 20, 20);
    m_pItem3->show();

    m_itemGroup.insert(m_pItem1);
    m_itemGroup.insert(m_pItem2);
    m_itemGroup.insert(m_pItem3);
    connect(&m_itemGroup, SIGNAL(clicked(int)), this, SLOT(setCircleStyle(int)));
    m_item = 0;
}

void NK2ArtistTool::loadPenItem()
{
    QPixmap normal;
    QPixmap selected;
    normal.convertFromImage(qembed_findImage("pencil_01"));
    selected.convertFromImage(qembed_findImage("pencil_01_sel"));
    m_pItem1 = new NK2Button(normal, selected, selected, this);
    m_pItem1->setGeometry(6, 158, 20, 20);
    m_pItem1->setDown(true);
    m_pItem1->show();

    QPixmap normal2;
    QPixmap selected2;
    normal2.convertFromImage(qembed_findImage("pencil_02"));
    selected2.convertFromImage(qembed_findImage("pencil_02_sel"));
    m_pItem2 = new NK2Button(normal2, selected2, selected2, this);
    m_pItem2->setGeometry(28, 158, 20, 20);
    m_pItem2->show();

    QPixmap normal3;
    QPixmap selected3;
    normal3.convertFromImage(qembed_findImage("pencil_03"));
    selected3.convertFromImage(qembed_findImage("pencil_03_sel"));
    m_pItem3 = new NK2Button(normal3, selected3, selected3, this);
    m_pItem3->setGeometry(6, 180, 20, 20);
    m_pItem3->show();

    m_itemGroup.insert(m_pItem1);
    m_itemGroup.insert(m_pItem2);
    m_itemGroup.insert(m_pItem3);
    connect(&m_itemGroup, SIGNAL(clicked(int)), this, SLOT(setPenWidth(int)));
    m_item = 0;
}

void NK2ArtistTool::loadEraseItem()
{
    QPixmap normal;
    QPixmap selected;
    normal.convertFromImage(qembed_findImage("eraser_01"));
    selected.convertFromImage(qembed_findImage("eraser_01_sel"));
    m_pItem1 = new NK2Button(normal, selected, selected, this);
    m_pItem1->setGeometry(6, 158, 20, 20);
    m_pItem1->setDown(true);
    m_pItem1->show();

    QPixmap normal2;
    QPixmap selected2;
    normal2.convertFromImage(qembed_findImage("eraser_02"));
    selected2.convertFromImage(qembed_findImage("eraser_02_sel"));
    m_pItem2 = new NK2Button(normal2, selected2, selected2, this);
    m_pItem2->setGeometry(28, 158, 20, 20);
    m_pItem2->show();

    QPixmap normal3;
    QPixmap selected3;
    normal3.convertFromImage(qembed_findImage("eraser_03"));
    selected3.convertFromImage(qembed_findImage("eraser_03_sel"));
    m_pItem3 = new NK2Button(normal3, selected3, selected3, this);
    m_pItem3->setGeometry(6, 180, 20, 20);
    m_pItem3->show();

    m_itemGroup.insert(m_pItem1);
    m_itemGroup.insert(m_pItem2);
    m_itemGroup.insert(m_pItem3);
    connect(&m_itemGroup, SIGNAL(clicked(int)), this, SLOT(setEraseRect(int)));
    m_item = 0;
}

void NK2ArtistTool::showToolItem(int mode)
{
    if (mode == EyeDropper) {
        emit dispColorDlg();
        return;
    }
    if (mode == m_mode) {
        if (m_mode == Stamp) {
            m_pButton = m_toolGroup.find(Stamp);
            m_pButton->setDown(true);
            emit dispStampDlg();
            return;
        }
        if (m_mode == Select) {
            m_pButton = m_toolGroup.find(m_mode);
            m_pButton->setDown(true);
            emit setPainterMode(m_mode, 0);
            return;
        }
    }
    if (mode == m_mode || mode == Color) {
        m_pButton = m_toolGroup.find(m_mode);
        m_pButton->setDown(true);
        return;
    }
    m_pButton = m_toolGroup.find(m_mode);
    m_pButton->setDown(false);
    releaseToolItemPionter();
    clearItemGruop();
    m_lastMode = m_mode;
    m_mode = mode;
    switch (mode) {
    case Text:
        emit setPainterMode(Text, 0);
        break;
    default:
        break;
    case Eraser:
        loadEraseItem();
        emit setPainterMode(m_mode, 0);
        break;
    case Stamp:
        emit dispStampDlg();
        break;
    case Fill:
        emit setPainterMode(Fill, 0);
        break;
    case Pencil:
        loadPenItem();
        emit setPainterMode(m_mode, 0);
        break;
    case Ellipse:
        loadCircleItem();
        emit setPainterMode(m_mode, 0);
        break;
    case Rectangle:
        loadRectItem();
        emit setPainterMode(m_mode, 0);
        break;
    case Line:
        loadLineItem();
        emit setPainterMode(m_mode, 0);
        break;
    case Select:
        emit setPainterMode(Select, 0);
        break;
    }
}

void NK2ArtistTool::showToolItemStamp(int mode)
{
    m_pPencilBtn->setDown(true);
    showToolItem(mode);
}

void NK2ArtistTool::setLineWidth(int item)
{
    if (m_item != item) {
        m_pButton = m_itemGroup.find(m_item);
        m_pButton->setDown(false);
        m_item = item;
        emit setPainterMode(m_mode, item);
    } else {
        m_pButton = m_itemGroup.find(m_item);
        m_pButton->setDown(true);
    }
}

void NK2ArtistTool::setRectStyle(int item)
{
    setLineWidth(item);
}

void NK2ArtistTool::setCircleStyle(int item)
{
    setLineWidth(item);
}

void NK2ArtistTool::setPenWidth(int item)
{
    setLineWidth(item);
}

void NK2ArtistTool::setEraseRect(int item)
{
    setLineWidth(item);
}

void NK2ArtistTool::dispCurrColor(const QColor& color, int n)
{
    if (n == -1) {
        int found = -1;
        for (int i = 0; i < 30; i++) {
            if (color.red() == ColorArray[i][0] && color.green() == ColorArray[i][1] && color.blue() == ColorArray[i][2]) {
                found = i;
                break;
            }
        }
        if (found == -1)
            n = 5;
        else
            n = found;
    }
    QString name = QString("color") + QString::number(n);
    QPixmap pixmap;
    pixmap.convertFromImage(qembed_findImage(name.latin1()));
    m_pColorBtn->setPixmap(pixmap);
    m_pColorBtn->repaint(0, 0, m_pColorBtn->width(), m_pColorBtn->height());
}

void NK2ArtistTool::setToolBtnOn(int mode)
{
    m_pButton = m_toolGroup.find(mode);
    m_pButton->setDown(true);
}

// The buttons are taken from the wrong group (vendor), but never: they are deleted before, so m_itemGroup is empty here.
void NK2ArtistTool::clearItemGruop()
{
    m_itemGroup.disconnect();
    int count = m_itemGroup.count();
    for (int i = count; i > 0; i--) {
        m_pButton = m_toolGroup.find(i - 1);
        m_toolGroup.remove(m_pButton);
    }
}

void NK2ArtistTool::releaseToolItemPionter()
{
    if (m_pItem1) {
        delete m_pItem1;
        m_pItem1 = 0;
    }
    if (m_pItem2) {
        delete m_pItem2;
        m_pItem2 = 0;
    }
    if (m_pItem3) {
        delete m_pItem3;
        m_pItem3 = 0;
    }
    if (m_pItem4) {
        delete m_pItem4;
        m_pItem4 = 0;
    }
}
