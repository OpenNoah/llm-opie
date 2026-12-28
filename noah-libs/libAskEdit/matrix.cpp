// Matrix: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>
#include <string.h>
#include "askeditconst.h"

long Matrix::getArraySum(long *a, long n)
{
    long sum = (n - 1) * 5;
    for (long i = 0; i < n; i++)
        sum += a[i];
    return sum;
}

void Matrix::setMaxWidthAndHeightArray()
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (boxes[i * cols + j]->getWidth() > widths[j])
                widths[j] = boxes[i * cols + j]->getWidth();
            if (boxes[i * cols + j]->getHeight() > heights[i])
                heights[i] = boxes[i * cols + j]->getHeight();
        }
    }
}

void Matrix::resetMaxWidthAndHeightArray()
{
    memset(widths, 0, sizeof(long) * cols);
    memset(heights, 0, sizeof(long) * rows);
}

void Matrix::setSpace()
{
    setMaxWidthAndHeightArray();
    int w = getArraySum(widths, cols);
    int h = getArraySum(heights, rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int cw = boxes[i * cols + j]->getWidth();
            int ch = boxes[i * cols + j]->getHeight();
            boxes[i * cols + j]->setHspace(w - cw + j * 20);
            boxes[i * cols + j]->setVspace(h - ch);
        }
    }
    resetMaxWidthAndHeightArray();
}

void Matrix::paint(QPainter &p)
{
    SymbolBox::paint(p);
    setMaxWidthAndHeightArray();
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int bx = getX();
            int by = getY();
            if (i > 0)
                by = boxes[(i - 1) * cols + j]->getY() + boxes[(i - 1) * cols + j]->getHeight() / 2 + heights[i - 1] / 2 + heights[i] / 2 - boxes[i * cols + j]->getHeight() / 2 + 5;
            else
                by += (heights[i] - boxes[i * cols + j]->getHeight()) / 2;
            if (j > 0)
                bx = boxes[i * cols + j - 1]->getX() + boxes[i * cols + j - 1]->getWidth() / 2 + widths[j - 1] / 2 + widths[j] / 2 - boxes[i * cols + j]->getWidth() / 2 + 25;
            else
                bx = bx + widths[j] / 2 - boxes[i * cols + j]->getWidth() / 2;
            boxes[i * cols + j]->setLocation(bx, by);
            boxes[i * cols + j]->paint(p);
        }
    }
    resetMaxWidthAndHeightArray();
}

Matrix::~Matrix()
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (boxes[i * cols + j])
                delete boxes[i * cols + j];
        }
    }
    delete[] boxes;
    delete[] widths;
    delete[] heights;
}

void Matrix::addBox(long m, long n)
{
    QString id = "";
    QString tag = "";
    tag += "<mtable>";
    for (int i = 0; i < rows; i++) {
        tag += "<mtr>";
        int k = i * n;
        for (int j = 0; j < cols; j++) {
            boxes[i * cols + j] = BBox::createStandardBox(handle);
            tag += "<mtd>";
            id.sprintf("#%d#", k + j + 1);
            boxes[i * cols + j]->setID(id);
            tag += id;
            tag += "</mtd>";
            boxes[i * cols + j]->setParent(this);
            childrenAppend(boxes[i * cols + j]->getID(), boxes[i * cols + j]);
            id = "";
        }
        tag += "</mtr>";
    }
    tag += "</mtable>";
    setMathTag(tag);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (i > 0)
                boxes[i * cols + j]->setNorth(boxes[(i - 1) * cols + j]);
            if (i + 1 < rows)
                boxes[i * cols + j]->setSouth(boxes[(i + 1) * cols + j]);
            if (j > 0)
                boxes[i * cols + j]->setWest(boxes[i * cols + j - 1]);
            if (j + 1 < cols)
                boxes[i * cols + j]->setEast(boxes[i * cols + j + 1]);
        }
    }
}

void Matrix::allotMathML_to_children(QDomNode node)
{
    QDomNodeList trs = node.childNodes();
    long n = 1;
    for (uint i = 0; i < trs.length(); i++) {
        QDomNode tr = trs.item(i);
        QDomNodeList tds = tr.childNodes();
        for (uint j = 0; j < tds.length(); j++) {
            QDomNode td = tds.item(j);
            BBox *box = childrenFind(QString("#") + QString::number(n) + QString("#"));
            box->allotMathML_to_children(td.childNodes());
            n++;
        }
    }
}

Matrix::Matrix(InputHandle *handle, const QString &key)
    : SymbolBox(handle)
{
    QString s = key.right(key.length() - 2);
    QStringList list = QStringList::split("0", s);
    rows = list[0].toInt();
    cols = list[1].toInt();
    boxes = new BBox *[rows * cols];
    widths = new long[cols];
    heights = new long[rows];
    // RE: vendor: x and y are the place of the box (still 0 here), not the numbers of rows and
    // columns: both sizes are -5 until resize().
    int w = (getWidth() + 5) * y - 5;
    int h = (getHeight() + 5) * x - 5;
    setSize(w, h);
    setminiSize(w, h);
    addBox(rows, cols);
    resize();
    mainChild = boxes[0];
}
