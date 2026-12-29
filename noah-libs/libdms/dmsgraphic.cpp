// Paints a diagram: bars, pie, lines.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <qpointarray.h>
#include <stdlib.h>

#include <qbrush.h>
#include <qcstring.h>
#include <qglist.h>
#include <qpainter.h>
#include <qpen.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsgraphic.h"
#include "dmsgraphicwidget.h"
#include "dmsstattable.h"
#include "myqheader.h"
#include "dmshostinit.h"
#include <qdatetime.h>  // not needed; with it the compiler makes the same code as the vendor's

int DMSGraphic::getMax(int start, int n)
{
    if (m_220 == 0 || m_224 == 0)
        return -1;
    if (n == 0)
        n = m_220 * m_224;
    int max = start;
    for (int i = start; i < n + start; i++) {
        if (m_216[i] > m_216[max])
            max = i;
    }
    return max;
}

int DMSGraphic::getMin(int start, int n)
{
    if (m_220 == 0 || m_224 == 0)
        return -1;
    if (n == 0)
        n = m_220 * m_224;
    int min = start;
    for (int i = start; i < n + start; i++) {
        if (m_216[i] < m_216[min])
            min = i;
    }
    return min;
}

double DMSGraphic::getABSSum(int start, int n)
{
    if (n == 0)
        n = m_224;
    double sum = 0;
    for (int i = m_220 * start; i < m_220 * (n + start); i++)
        sum += fabs(m_216[i]);
    return sum;
}

void DMSGraphic::EnableData()
{
    for (int i = 0; i < m_220 * m_224; i++) {
        if (m_216[i] > 1e+16) {
            qDebug("data[%d]=%f,too Large,set to%f", i, m_216[i], 1e+16);
            m_216[i] = 1e+16;
        }
        if (m_216[i] < -1e+16) {
            qDebug("data[%d]=%f,too small,set to%f", i, m_216[i], -1e+16);
            m_216[i] = -1e+16;
        }
    }
}

double DMSGraphic::getUnit(double max, double min, int n, int &times)
{
    if (m_228 == 0) {
        if (max < 0)
            max = 0;
        if (min > 0)
            min = 0;
    }
    double value = (max - min) / n;
    if (value >= 1.0) {
        int units[] = { 1, 2, 5 };
        for (times = 0; times <= 18; times++) {
            for (int i = 0; i < sizeof(units) / sizeof(units[0]); i++) {
                qDebug("v=%f,u=%d,times=%d,vv=%f", value, units[i], times, units[i] * pow(10.0, times));
                if (value >= units[i] * pow(10.0, times)
                    && value < (i < 2 ? units[i + 1] : units[0]) * pow(10.0, i == 2 ? times + 1 : times)) {
                    qDebug("u=%d,times=%d", units[i], times);
                    if (i == 2)
                        times++;
                    return units[i < 2 ? i + 1 : 0];
                }
            }
        }
    } else if (value < 1.0 && value > 0) {
        int parts[] = { 5, 2, 1 };
        for (times = 0; times > -19; times--) {
            for (int i = 0; i < sizeof(parts) / sizeof(parts[0]); i++) {
                qDebug("v=%f,u=%d,times=%d", value, parts[i], times);
                if (value < parts[i] * pow(10.0, times)
                    && value >= (i < 2 ? parts[i + 1] : parts[0]) * pow(10.0, i == 2 ? times - 1 : times)) {
                    qDebug("u=%d,times=%d", parts[i], times);
                    return parts[i];
                }
            }
        }
    } else if (max != 0) {
        return fabs(max);
    }
    return 1.0;
}

DMSGraphic::DMSGraphic()
    : QObject()
{
    m_236 = 0;
    m_232 = "";
    m_160 = true;
    m_164 = 0;
    m_216 = 0;
    m_220 = 0;
    m_224 = 0;
    m_60 = 0;
    m_56 = 1;
    m_228 = 0;
    m_68 = 0;
    m_104 = 0;
    m_64 = true;
}

DMSGraphic::~DMSGraphic()
{
    if (m_216)
        delete[] m_216;
    m_216 = 0;
}

void DMSGraphic::setData(double *data, int rows, int cols)
{
    if (m_216)
        HOST_DELETE m_216;
    m_216 = data;
    m_224 = cols;
    m_220 = rows;
    EnableData();
    m_72.setAutoDelete(true);
    m_168.setAutoDelete(true);
    m_168.clear();
    if (m_228 == 2 || m_60 != 0)
        m_72.clear();
    int n;
    if (m_228 == 2)
        n = m_220;
    else
        n = m_224;
    MyQHeader *top = m_104->getTable()->horizontalHeader();
    MyQHeader *left = m_104->getTable()->verticalHeader();
    for (int i = 0; i < n; i++) {
        int r, g, b;
        bool found;
        do {
            r = rand() % 255;
            g = rand() % 255;
            b = rand() % 255;
            found = false;
            for (int j = 0; j < (int)m_168.count(); j++) {
                if (r == m_168.at(j)->red() && g == m_168.at(j)->green() && b == m_168.at(j)->blue())
                    found = true;
            }
        } while (found);
        m_168.append(new QColor(r, g, b));
        if (m_228 == 2 || m_60 != 0) {
            if (m_65)
                m_72.append(new QString((m_60 == 0 ? tr(" ") : tr("组 ")) + (m_60 == 0 ? top->label(i + m_112.leftCol) : QString::number(i + 1))));
            else
                m_72.append(new QString((m_60 == 0 ? tr(" ") : tr("组 ")) + (m_60 == 0 ? left->label(i + m_112.topRow) : QString::number(i + 1))));
        }
    }
    qDebug("ssss");
}

void DMSGraphic::TeamData(double *data, int rows, int cols, double start, double step, int teams)
{
    if (teams == 0)
        teams = m_220;
    teams = HOST_TEAMS(teams);
    double *out = new double[teams];
    double inc = 1.0;
    if (m_60 == 2) {
        inc = 1.0 / (rows * cols);
        std::cout << inc << std::endl;
    }
    qDebug("teams=%d,inc=%f,DataType=%d", teams, inc, m_60);
    for (int i = 0; i < teams; i++) {
        out[i] = 0;
        qDebug("newdata[%d] ok", i);
    }
    for (int i = 0; i < rows * cols; i++) {
        qDebug("team newdata[%d]", i);
        double m = data[i] - start;
        qDebug("team newdata[%d],m=%f", i, m);
        if (m == 0) {
            out[0] += inc;
        } else if (m > 0) {
            int k = dmsInt(floor(m / step));
            if (k <= teams - 1 && HOST_INDEX(k))
                out[k] += inc;
        }
    }
    for (int i = 0; i < teams; i++)
        qDebug("now:%d=%f", i, out[i]);
    m_40 = start;
    m_48 = step;
    if (m_216) {
        delete[] m_216;
        m_216 = 0;
    }
    qDebug("over");
    setData(out, teams, 1);
    for (int i = 0; i < teams; i++)
        qDebug("setdata[%d]=%f", i, m_216[i]);
}

void DMSGraphic::OnDataChange(int flag)
{
    m_236 = 0;
    m_232 = "";
    if (flag > 0) {
        if (m_104->getTable()->numRows() <= m_112.bottomRow || m_104->getTable()->numCols() <= m_112.rightCol) {
            qDebug("Remove!!!!!!!!!!!!!!!");
            QString name = m_104->getPageLable(m_108);
            m_104->RemoveTab(m_108);
            return;
        }
    }
    m_72.setAutoDelete(true);
    m_72.clear();
    MyQHeader *top = m_104->getTable()->horizontalHeader();
    MyQHeader *left = m_104->getTable()->verticalHeader();
    if (m_228 == 2) {
        if (m_65) {
            for (int i = 0; i < m_112.rightCol - m_112.leftCol + (m_112.rightCol >= 0); i++)
                m_72.append(new QString(tr(" ") + top->label(i + m_112.leftCol)));
        } else {
            for (int i = 0; i < m_112.bottomRow - m_112.topRow + (m_112.bottomRow >= 0); i++)
                m_72.append(new QString(tr(" ") + left->label(i + m_112.topRow)));
        }
    } else if (m_60 == 0 && m_228 <= 1) {
        if (!m_65) {
            for (int i = 0; i < m_112.rightCol - m_112.leftCol + (m_112.rightCol >= 0); i++)
                m_72.append(new QString(tr(" ") + top->label(i + m_112.leftCol)));
        } else {
            for (int i = 0; i < m_112.bottomRow - m_112.topRow + (m_112.bottomRow >= 0); i++)
                m_72.append(new QString(tr(" ") + left->label(i + m_112.topRow)));
        }
    }
    int rows = m_112.bottomRow - m_112.topRow + (m_112.leftCol >= 0);
    m_160 = true;
    int cols = m_112.rightCol - m_112.leftCol + (m_112.leftCol >= 0);
    bool ok = false;
    double *data = 0;
    if (m_60 != 0)
        data = new double[rows * cols];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double value = m_104->getTable()->text(i + m_112.topRow, j + m_112.leftCol).toDouble(&ok);
            if (!ok)
                value = 0;
            qDebug("int change data[%d][%d]=%f", j, i, value);
            if (m_60 != 0)
                data[j * rows + i] = value;
            else
                m_216[j * rows + i] = value;
        }
    }
    if (m_60 != 0)
        TeamData(data, rows, cols, m_40, m_48, m_64 ? rows : m_56);
    qDebug("ooooooo");
}

void DMSGraphic::HookData(int startRow, int endRow, int startCol, int endCol)
{
    int rows = endRow - startRow + (startCol >= 0);
    int cols = endCol - startCol + (startCol >= 0);
    m_112.leftCol = startCol;
    m_112.topRow = startRow;
    m_112.rightCol = endCol;
    m_112.bottomRow = endRow;
    double *data = new double[rows * cols];
    double cells[rows][cols];
    bool ok = false;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            ok = false;
            data[j * rows + i] = m_104->getTable()->text(i + m_112.topRow, j + m_112.leftCol).toDouble(&ok);
            if (!ok)
                data[j * rows + i] = 0;
            cells[i][j] = data[j * rows + i];
            qDebug("hook data[%d][%d]=%f", i, j, data[j * rows + i]);
        }
    }
    if (m_65) {
        double turned[cols][rows];
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++)
                turned[j][i] = cells[i][j];
        }
        for (int j = 0; j < cols; j++) {
            for (int i = 0; i < rows; i++)
                data[i * cols + j] = turned[j][i];
        }
        setData(data, cols, rows);
    } else {
        setData(data, rows, cols);
    }
    if (m_60 != 0)
        TeamData(m_216, m_220, m_224, m_40, m_48, m_64 ? 0 : m_56);
}

// 369738 DMSGraphic::NumberCut(double) CONVFAIL ValueError("invalid literal for int() with base 0: '1e+100'")

QString DMSGraphic::NumberCut(double value)
{
    if (value > 1e+100)
        value = value + 0.0;
    QString exp;
    if (fabs(value) < 1e-100)
        return "0";
    if (fabs(value) < 1e-10)
        return "0";
    QString str = QString::number(value);
    bool hasExp = false;
    if (str.find("e") > 0) {
        exp = str.right(str.length() - str.find("e"));
        value = str.left(str.find("e")).toDouble();
        hasExp = true;
    }
    bool negative = false;
    if (value < 0) {
        negative = true;
        value = 0 - value;
    }
    QString num = QString::number(value);
    int pos = num.find(".");
    if (pos == -1) {
        num = num + ".000000";
        pos = num.find(".");
    }
    int decimals = num.length() - pos - 1;
    if (decimals < 6)
        num += QString("000000");
    if (num.mid(pos + 7, 1).toInt() > 4)
        num = QString::number(value + 1.0000000000000004e-06);
    pos = num.find(".");
    num.truncate(pos + 7);
    if (negative)
        num = num.insert(0, QString("-"));
    if (hasExp)
        num += exp;
    return num;
}

void DMSGraphic::bigValue(double *values, int *x, int *y, double n)
{
    double max = values[0];
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += values[i] / 100.0;
    for (int i = 1; i < n; i++) {
        if (fabs(values[i]) < max)
            continue;
        max = fabs(values[i]);
    }
    if (m_236 <= m_224 - 1)
        m_232 = m_232 + "<tr><td>列" + QString::number(m_236) + "</td>";
    int found = 0;
    double rest = (1.0 - sum) * 100.0;
    for (int i = 0; i < n; i++) {
        if (values[i] == max && found == 0) {
            if (sum == 0)
                rest = 0;
            m_164->drawText(x[i], y[i], QString::number(values[i] + rest) + "%");
            if (m_236 <= m_224 - 1)
                m_232 = m_232 + "<td>" + QString::number(values[i] + rest) + "%" + "</td>";
            found = 1;
        } else {
            m_164->drawText(x[i], y[i], QString::number(values[i]) + "%");
            if (m_236 <= m_224 - 1)
                m_232 = m_232 + "<td>" + QString::number(values[i]) + "%" + "</td>";
        }
    }
    m_232 = m_232 + "</tr>";
}

void DMSGraphic::RePaint()
{
    qDebug("RePaint");
    if (m_164 && m_220 != 0 && m_224 != 0) {
        int w, h;
        if (m_108) {
            w = m_108->width();
            h = m_108->height();
        } else {
            w = gScreenWidth;
            h = gScreenHeight;
        }
        m_164->fillRect(0, 0, w, h, QBrush(Qt::white));
        double cellWidth = m_200.width() / (m_220 * m_224);
        int size = m_164->font().pixelSize();
        double left = cellWidth * (1 - 0.8) * 0.5 + 1.0;
        int max = getMax(0, 0);
        int min = getMin(0, 0);
        m_164->setPen(QPen(Qt::black));
        m_164->setBrush(Qt::gray);
        m_164->drawRect(m_200.left(), m_200.top(), m_200.width(), m_200.height());
        double step = 1.0;
        double total = 10.0;
        int bottom = 0;
        if (m_228 != 2) {
            int times = 0;
            double unit = getUnit(m_216[max], m_216[min], 10, times);
            step = dmsInt(unit) * pow(10.0, times);
            if (step == 0)
                step = 1.0;
#ifndef __mips__
            // large numbers close to each other: the search below counts in an int, the vendor's never ends. A larger
            // step, and the search starts next to the end
            if (m_228 != 0) {
                while (fabs(m_216[min]) / step > 1e9)
                    step *= 10;
                if (fabs(m_216[min]) / step > 10)
                    bottom = dmsInt(m_216[min] / step) + (m_216[min] < 0 ? 2 : -2);
            }
#endif
            total = step * 10.0;
            qDebug("YStep=%f,data[max]=%f,data[min]=%f,uni=%f", step, m_216[max], m_216[min], step);
            int digits = QString::number(step).length();
            m_164->setBrush(Qt::NoBrush);
            if (m_216[min] >= 0) {
                for (; step * (bottom + 1) < m_216[min]; bottom++) {
                    if (m_228 == 0 && bottom >= 0)
                        break;
                }
            } else {
                for (; step * bottom > m_216[min]; bottom--) {
                    if (m_228 == 0 && bottom < -10)
                        break;
                }
            }
            if (QString::number(step * (bottom + 10)).find("e") != -1) {
                m_164->setFont(QFont("times", 12));
                m_164->drawText(12, m_200.height() + 42, tr("注释：1e+6等于1乘10的6次方。"));
            }
            for (int i = 0; i < 11; i++) {
                int y = m_200.bottom() - i * m_200.height() / 10;
                m_164->drawText(m_200.left() - size * digits, y - size / 2, size * digits, size, 2, QString::number(step * (bottom + i)));
                m_164->drawLine(m_200.left(), y, m_200.right(), y);
            }
        }
        QString str("");
        int width = m_200.width();
        int digits = QString::number(m_220 * m_48 + m_40).length();
        int half = size / 2;
        double marks;
        if (m_228 == 2) {
            m_164->setFont(QFont("times", 12));
            size = m_164->font().pixelSize();
            qDebug("pixelSize=%d", size);
            marks = m_200.width() / (size * 3);
        } else {
            marks = (uint)width / (size / 2 * digits + 1);
        }
        marks = m_220 / marks;
        int interStep = 1;
        while (interStep < marks)
            interStep++;
        qDebug("now interstep=%d", interStep);
        for (int i = 1; i <= m_220; i++) {
            int x = m_200.left() + m_200.width() * (i - 1) / m_220;
            m_164->drawLine(x, m_200.bottom(), x, m_200.bottom() - 2);
            if (m_228 == 2) {
                m_164->setBrush(QBrush(*m_168.at(i - 1)));
                m_164->setPen(QPen(Qt::NoPen));
                m_164->drawRect(x, m_200.bottom() + 1, m_200.width() / m_220, size / 2);
                m_164->setPen(QPen(Qt::black));
            } else {
                str = QString::number(i * m_48 + m_40);
                qDebug((str + ":startnum=%f,i=%d,scale=%f").latin1(), m_40, i, m_48);
                if ((i - 1) % interStep == 0) {
                    m_164->drawText((int)(x + (m_228 == 3 || m_60 != 0 ? 1.0 : 0.5) * cellWidth * m_224), m_200.bottom() + 20, str);
                    qDebug("i=%d", i);
                }
            }
        }
        double low = step * bottom;
        qDebug("now BottomMark=%d,value=%f", bottom, low);
        for (int i = 0; i < m_224; i++) {
            if (m_228 != 2)
                m_164->setBrush(QBrush(*m_168.at(i)));
            if (m_228 == 1)
                m_164->setPen(QPen(*m_168.at(i)));
            else
                m_164->setPen(QPen(Qt::NoPen));
            double sum = getABSSum(i, 1);
            double angle = 0;
            int length = 0;
            double lastX = 0;
            double lastY = 0;
            double *values = new double[m_220] HOST_NEW_ZERO;
            int *xs = new int[m_220] HOST_NEW_ZERO;
            int *ys = new int[m_220] HOST_NEW_ZERO;
            for (int j = 0; j < m_220; j++) {
                qDebug("total:%f,cellwidth=%f,data[%d][%d]=%f", total, cellWidth, i, j, m_216[i * m_220 + j]);
                switch (m_228) {
                case 1: {
                    double y = m_200.bottom() - (m_216[i * m_220 + j] - low) * m_200.height() / total;
                    double x = m_200.left() + m_200.width() / m_220 / 2 + j * m_200.width() / m_220;
                    m_164->drawRect(dmsPix(x) - 2, dmsPix(y) - 2, 4, 4);
                    qDebug("sy=%f,length=%d", y, length);
                    if (j != 0)
                        m_164->drawLine(dmsPix(lastX), dmsPix(lastY), dmsPix(x), dmsPix(y));
                    lastX = x;
                    lastY = y;
                    break;
                }
                case 0: {
                    double value = m_216[i * m_220 + j];
                    double base = 0;
                    if (bottom > 0)
                        value -= low;
                    else if (bottom < -10)
                        base = step * (bottom + 10);
                    length = dmsPix((value - base) * m_200.height() / total);
                    int top = m_200.top();
                    if (bottom > 0)
                        top = m_200.bottom() - (length < 0 ? -length : length);
                    else if (bottom >= -10)
                        top = m_200.bottom() + bottom * m_200.height() / 10 - (length <= 0 ? -1 : length);
                    int width = (int)(cellWidth * 0.8);
                    m_164->drawRect(m_200.left() + (int)(left + (j * m_200.width() / m_220 + cellWidth * i)), top, width > 0 ? width : 1, length < 0 ? -length : length);
                    break;
                }
                case 2: {
                    double part = sum == 0 ? 0 : fabs(m_216[i * m_220 + j]) * 360.0 * 16.0 / sum;
                    qDebug("sum=%f", sum);
                    int width = m_200.width() / m_224;
                    int height = m_200.height();
                    m_164->setPen(QPen(*m_168.at(j)));
                    if (width > height)
                        width = height;
                    double radius = width * 0.8;
                    tag_CDMSPOINT from, center;
                    center.y = m_200.bottom() - radius + width * (1 - 0.8) * -0.5 + radius * 0.5;
                    center.x = m_200.left() + m_200.width() * i / m_224 + (m_200.width() / m_224 - radius) * 0.5 + radius * 0.5;
                    from.x = m_200.left() + m_200.width() * i / m_224 + (m_200.width() / m_224 - radius) * 0.5 + radius;
                    from.y = center.y;
                    tag_CDMSPOINT start;
                    start = AngleSpinFormPoint(from, center, angle * 0.0625 * -M_PI / 180.0);
                    double inc;
                    if (part > 2880.0)
                        inc = (5760.0 - angle) * 0.0625 * -M_PI / 180.0 / 100.0;
                    else
                        inc = part * 0.0625 * -M_PI / 180.0 / 100.0;
                    QPointArray points(102);
                    tag_CDMSPOINT arc[101];
                    points.setPoint(0, HOST_NEAR(dmsPix(center.x)), HOST_NEAR(dmsPix(center.y)));
                    for (int k = 0; k < 101; k++) {
                        arc[k] = AngleSpinFormPoint(start, center, inc * k);
                        points.setPoint(k + 1, HOST_NEAR(dmsPix(arc[k].x)), HOST_NEAR(dmsPix(arc[k].y)));
                    }
                    m_164->setBrush(*m_168.at(j));
                    m_164->drawPolygon(points);
                    angle += part;
                    qDebug("temp=%f,ang=%f,sum=%f", angle * 0.0625, part * 0.0625, sum);
                    m_164->setPen(QPen(Qt::black));
                    if (j % interStep == 0) {
                        values[j] = round(fabs(m_216[i * m_220 + j]) * 100.0 / (sum == 0 ? 1.0 : sum));
                        xs[j] = m_200.left() + j * m_200.width() / m_220;
                        ys[j] = (int)(m_200.bottom() + (i * 1.35 + 2.0) * size);
                    }
                    break;
                }
                case 3: {
                    if (!HOST_NOT_ZERO(m_224 - 1))      // no second column
                        break;
                    m_164->setBrush(*m_168.at(0));
                    double y = m_200.bottom() - (m_216[j + m_220] - low) * m_200.height() / total;
                    double x = m_200.left() + (m_216[j] - m_40) * m_200.width() * 0.5;
                    m_164->drawRect(dmsPix(x) - 2, dmsPix(y) - 2, 4, 4);
                    break;
                }
                }
            }
            if (m_228 == 2) {
                bigValue(values, xs, ys, m_220);
                m_236++;
            }
            HOST_DELETE values;
            HOST_DELETE xs;
            HOST_DELETE ys;
        }
        m_164->setPen(QPen(Qt::black, 1));
        m_164->setFont(QFont("times", 12));
        qDebug("over========");
        for (int i = 0; i < (int)m_72.count(); i++) {
            if (!m_168.at(i))
                break;
            m_164->setBrush(*m_168.at(i));
            QRect r(m_200.right() + 2, m_200.top() + 4 + m_200.height() / 10 * i, (int)(m_200.height() * 0.8 / 10.0), (int)(m_200.height() * 0.8 / 10.0));
            m_164->drawRect(r.left(), r.top(), r.width(), r.height());
            m_164->drawText(r.right() + 2, (int)(r.top() + m_200.height() * 0.8 / 10.0), *m_72.at(i));
        }
        m_160 = false;
        qDebug("end if");
    }
    qDebug("end Repaint");
}
