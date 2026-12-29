// Paints the results of the statistics: points with their curve, distributions, box plots.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <string.h>

#include <qbrush.h>
#include <qpainter.h>
#include <qpen.h>
#include <qregexp.h>
#include <qtextbrowser.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsstatpalettedlg.h"
#include "dmstypes.h"
#include "nmqdialog.h"
#include "dmshostinit.h"

void DMSStatPalettedlg::paintEvent(QPaintEvent *)
{
    m_216.m_4 = height();
    if (m_216.m_8 == 28) {
        m_216.m_0 = (int)(width() * 0.55);
        m_216.m_12 = 20;
        m_216.m_16 = height() - 25;
        m_212->setGeometry((int)(width() * 0.55), 0, (int)(width() * 0.45), height());
        QString str(m_216.m_16104);
        str = str.replace(QRegExp(","), " , ");
        m_212->setText(tr(str.latin1()));
    } else if (m_216.m_8 == 14 || m_216.m_8 == 16) {
        m_216.m_0 = width();
        m_216.m_16 = height() - 30;
        if (QString::number(m_216.m_40).find("e") != -1)
            m_216.m_12 = 90;
    } else {
        m_216.m_0 = width();
        m_216.m_12 = width() / 2;
        m_216.m_16 = height() / 2;
    }
    QPainter painter(this);
    painter.setBrush(QBrush(Qt::white));
    painter.drawRect(0, 0, m_216.m_0, height());
    if (m_216.m_8 == 13 || m_216.m_8 == 15 || m_216.m_8 == 17 || m_216.m_8 == 18 || m_216.m_8 == 19 || m_216.m_8 == 20 || m_216.m_8 == 21 || m_216.m_8 == 22 || m_216.m_8 == 16 || m_216.m_8 == 14 || m_216.m_8 == 31) {
        painter.setPen(QPen(Qt::red, 1));
        painter.drawLine(0, m_216.m_16, m_216.m_0, m_216.m_16);
        painter.drawLine(m_216.m_0 - 10, m_216.m_16 - 5, m_216.m_0, m_216.m_16);
        painter.drawLine(m_216.m_0 - 10, m_216.m_16 + 5, m_216.m_0, m_216.m_16);
        painter.drawText(m_216.m_0 - 13, m_216.m_16 - 10, tr(m_216.m_48.latin1()));
        int n = 5;
        double d = 5;
        if (m_216.m_8 == 16 || m_216.m_8 == 14) {
            if (m_216.m_32 > 1000 || m_216.m_12 > 50) {
                n = 5;
                d = 5;
            } else {
                n = 10;
                d = 10;
            }
        } else if (m_216.m_8 == 13 || m_216.m_8 == 15 || m_216.m_8 == 17 || m_216.m_8 == 18 || m_216.m_8 == 19 || m_216.m_8 == 20 || m_216.m_8 == 21 || m_216.m_8 == 22 || m_216.m_8 == 31) {
            if (m_216.m_32 >= 100000 || (m_216.m_32 > 0 && m_216.m_32 <= 0.01)) {
                n = 2;
                d = 2;
            } else if ((m_216.m_32 >= 10000 && m_216.m_32 < 100000) || (m_216.m_32 > 0.01 && m_216.m_32 <= 0.1)) {
                n = 4;
                d = 4;
            } else {
                n = 5;
                d = 5;
            }
        }
        if (n == 2) {
            for (int i = 1; i < 5; i++) {
                painter.setPen(QPen(Qt::black, 1));
                painter.drawLine(m_216.m_12 + i * ((m_216.m_0 - m_216.m_12 - 15) / 4), m_216.m_16,
                                 m_216.m_12 + i * ((m_216.m_0 - m_216.m_12 - 15) / 4), m_216.m_16 - 5);
            }
            for (int i = 1; i < 3; i++) {
                QString str;
                str = str.setNum(m_216.m_32 / 2 * i);
                painter.drawText(m_216.m_12 + (i * ((m_216.m_0 - m_216.m_12 - 15) / 2) - str.length() * 4),
                                 m_216.m_16 + 13, tr(str.latin1()));
            }
        } else {
            for (int i = 1; i <= n; i++) {
                painter.setPen(QPen(Qt::black, 1));
                painter.drawLine(m_216.m_12 + i * ((m_216.m_0 - m_216.m_12 - 15) / n), m_216.m_16,
                                 m_216.m_12 + i * ((m_216.m_0 - m_216.m_12 - 15) / n), m_216.m_16 - 5);
                QString str;
                str = str.setNum(m_216.m_32 / d * i);
                painter.drawText(m_216.m_12 + (i * ((m_216.m_0 - m_216.m_12 - 15) / n) - str.length() * 4),
                                 m_216.m_16 + 13, tr(str.latin1()));
            }
        }
        if (m_216.m_8 == 13 || m_216.m_8 == 15 || m_216.m_8 == 17 || m_216.m_8 == 18 || m_216.m_8 == 19 || m_216.m_8 == 20 || m_216.m_8 == 21 || m_216.m_8 == 22 || m_216.m_8 == 31) {
            for (int i = 1; i <= n; i++) {
                painter.drawLine(m_216.m_12 - i * ((m_216.m_0 - m_216.m_12 - 15) / n), m_216.m_16,
                                 m_216.m_12 - i * ((m_216.m_0 - m_216.m_12 - 15) / n), m_216.m_16 - 5);
                QString str;
                str = str.setNum(-(m_216.m_32 / n) * i);
                painter.drawText(m_216.m_12 - str.length() * 4 - i * ((m_216.m_0 - m_216.m_12 - 15) / n),
                                 m_216.m_16 + 13, tr(str.latin1()));
            }
        }
        painter.setPen(QPen(Qt::red, 1));
        painter.drawLine(m_216.m_12, 0, m_216.m_12, m_216.m_4);
        painter.drawLine(m_216.m_12 - 5, 10, m_216.m_12, 0);
        painter.drawLine(m_216.m_12 + 5, 10, m_216.m_12, 0);
        painter.drawText(m_216.m_12 + 10, 15, tr(m_216.m_52.latin1()));
        painter.drawText(m_216.m_12 - 8, m_216.m_16 + 13, tr("0"));
        for (int i = 1; i < 5; i++) {
            painter.setPen(QPen(Qt::black, 1));
            painter.drawLine(m_216.m_12 + 5, m_216.m_16 - i * ((m_216.m_16 - 15) / 4),
                             m_216.m_12, m_216.m_16 - i * ((m_216.m_16 - 15) / 4));
            QString str;
            str = str.setNum(m_216.m_40 / 4 * i);
            painter.drawText(m_216.m_12 - str.length() * 7, m_216.m_16 - i * ((m_216.m_16 - 15) / 4) + 5, tr(str.latin1()));
        }
        if (m_216.m_8 == 13 || m_216.m_8 == 15 || m_216.m_8 == 17 || m_216.m_8 == 18 || m_216.m_8 == 19 || m_216.m_8 == 20 || m_216.m_8 == 21 || m_216.m_8 == 22 || m_216.m_8 == 31) {
            for (int i = 1; i < 5; i++) {
                painter.drawLine(m_216.m_12 + 5, m_216.m_16 + i * ((m_216.m_16 - 15) / 4),
                                 m_216.m_12, m_216.m_16 + i * ((m_216.m_16 - 15) / 4));
                QString str;
                str = str.setNum(-(m_216.m_40 / 4) * i);
                painter.drawText(m_216.m_12 - str.length() * 7, m_216.m_16 + i * ((m_216.m_16 - 15) / 4) + 5, tr(str.latin1()));
            }
        }
        if (m_216.m_8 == 14 || m_216.m_8 == 16) {
            painter.setPen(QPen(Qt::blue, 1));
            painter.drawText(m_216.m_12 + (m_216.m_0 - m_216.m_12) / 2 - 50, m_216.m_16 + 25, tr(m_216.m_56.latin1()));
            if (m_216.m_8 == 14)
                painter.drawText(m_216.m_12 + (m_216.m_0 - m_216.m_12) / 2 - 50, 15, tr("泊松分布图"));
            else
                painter.drawText(m_216.m_12 + (m_216.m_0 - m_216.m_12) / 2 - 50, 15, tr("二项分布图"));
        }
    } else if (m_216.m_8 == 28) {
        painter.setPen(QPen(Qt::red, 1));
        painter.drawLine(0, m_216.m_16, m_216.m_0, m_216.m_16);
        for (int i = 0; i < 6; i++) {
            painter.setPen(QPen(Qt::black, 1));
            painter.drawLine(m_216.m_12 + i * ((m_216.m_0 - m_216.m_12 * 2) / 5), m_216.m_16,
                             m_216.m_12 + i * ((m_216.m_0 - m_216.m_12 * 2) / 5), m_216.m_16 + 5);
        }
    }
    if (m_216.m_8 == 16 || m_216.m_8 == 14) {
        for (int i = 0; i < m_216.m_24; i++)
            coordinateToPels(&painter, m_216.m_104[i], m_216.m_8104[i]);
    } else if (m_216.m_8 == 28) {
        if (m_216.m_72 != m_216.m_64) {
            QString str;
            str = str.setNum(m_216.m_72);
            painter.drawText(m_216.m_12 - str.length() * 4, m_216.m_16 + 20, tr(str.latin1()));
            QString str2;
            str2 = str2.setNum(m_216.m_64);
            painter.drawText(m_216.m_0 - m_216.m_12 - str.length() * 4, m_216.m_16 + 20, tr(str2.latin1()));
            painter.setPen(QPen(QColor(0, 128, 0), 2));
            painter.drawLine(m_216.m_12, m_216.m_16 - 25,
                             m_216.m_12, m_216.m_16 - 5);
            painter.setPen(QPen(QColor(0, 255, 255), 2));
            painter.drawLine(m_216.m_0 - m_216.m_12, m_216.m_16 - 25,
                             m_216.m_0 - m_216.m_12, m_216.m_16 - 5);
            painter.setPen(QPen(QColor(255, 128, 0), 2));
            painter.drawLine(dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_80 - m_216.m_72)), m_216.m_16 - 25,
                             dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_80 - m_216.m_72)), m_216.m_16 - 5);
            painter.setPen(QPen(QColor(128, 0, 255), 2));
            painter.drawLine(dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_88 - m_216.m_72)), m_216.m_16 - 25,
                             dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_88 - m_216.m_72)), m_216.m_16 - 5);
            painter.setPen(QPen(QColor(255, 0, 255), 2));
            painter.drawLine(dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_96 - m_216.m_72)), m_216.m_16 - 25,
                             dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_96 - m_216.m_72)), m_216.m_16 - 5);
            painter.setPen(QPen(Qt::blue, 1));
            painter.drawLine(m_216.m_12, m_216.m_16 - 15,
                             dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_88 - m_216.m_72)), m_216.m_16 - 15);
            painter.drawLine(m_216.m_0 - m_216.m_12, m_216.m_16 - 15,
                             dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_96 - m_216.m_72)), m_216.m_16 - 15);
            painter.drawLine(dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_88 - m_216.m_72)), m_216.m_16 - 25,
                             dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_96 - m_216.m_72)), m_216.m_16 - 25);
            painter.drawLine(dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_88 - m_216.m_72)), m_216.m_16 - 5,
                             dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 * 2) / (m_216.m_64 - m_216.m_72) * (m_216.m_96 - m_216.m_72)), m_216.m_16 - 5);
        } else {
            QString str;
            str = str.setNum(m_216.m_72 - 1);
            painter.drawText(m_216.m_12 - str.length() * 4, m_216.m_16 + 20, tr(str.latin1()));
            QString str2;
            str2 = str2.setNum(m_216.m_72 + 1);
            painter.drawText(m_216.m_0 - m_216.m_12 - str.length() * 4, m_216.m_16 + 20, tr(str2.latin1()));
            painter.setPen(QPen(QColor(0, 128, 0), 2));
            painter.drawLine(m_216.m_0 / 2, m_216.m_16 - 9, m_216.m_0 / 2, m_216.m_16 - 5);
            painter.setPen(QPen(QColor(0, 255, 255), 2));
            painter.drawLine(m_216.m_0 / 2, m_216.m_16 - 13, m_216.m_0 / 2, m_216.m_16 - 9);
            painter.setPen(QPen(QColor(255, 128, 0), 2));
            painter.drawLine(m_216.m_0 / 2, m_216.m_16 - 17, m_216.m_0 / 2, m_216.m_16 - 13);
            painter.setPen(QPen(QColor(128, 0, 255), 2));
            painter.drawLine(m_216.m_0 / 2, m_216.m_16 - 21, m_216.m_0 / 2, m_216.m_16 - 17);
            painter.setPen(QPen(QColor(255, 0, 255), 2));
            painter.drawLine(m_216.m_0 / 2, m_216.m_16 - 25, m_216.m_0 / 2, m_216.m_16 - 21);
        }
        painter.setPen(QPen(QColor(0, 128, 0), 8));
        painter.drawLine(m_216.m_12, m_216.m_16 - 125, m_216.m_12 + 10, m_216.m_16 - 125);
        painter.setPen(QPen(QColor(0, 255, 255), 8));
        painter.drawLine(m_216.m_12, m_216.m_16 - 45, m_216.m_12 + 10, m_216.m_16 - 45);
        painter.setPen(QPen(QColor(255, 128, 0), 8));
        painter.drawLine(m_216.m_12, m_216.m_16 - 85, m_216.m_12 + 10, m_216.m_16 - 85);
        painter.setPen(QPen(QColor(128, 0, 255), 8));
        painter.drawLine(m_216.m_12, m_216.m_16 - 105, m_216.m_12 + 10, m_216.m_16 - 105);
        painter.setPen(QPen(QColor(255, 0, 255), 8));
        painter.drawLine(m_216.m_12, m_216.m_16 - 65, m_216.m_12 + 10, m_216.m_16 - 65);
        painter.setPen(QPen(QColor(0, 0, 0), 1));
        painter.drawText(m_216.m_12 + 30, m_216.m_16 - 120, tr("最小值"));
        painter.drawText(m_216.m_12 + 30, m_216.m_16 - 100, tr("第一个四分位数"));
        painter.drawText(m_216.m_12 + 30, m_216.m_16 - 80, tr("中位数"));
        painter.drawText(m_216.m_12 + 30, m_216.m_16 - 60, tr("第三个四分位数"));
        painter.drawText(m_216.m_12 + 30, m_216.m_16 - 40, tr("最大值"));
    } else if (m_216.m_8 == 13 || m_216.m_8 == 15 || m_216.m_8 == 17 || m_216.m_8 == 18 || m_216.m_8 == 19 || m_216.m_8 == 20 || m_216.m_8 == 21 || m_216.m_8 == 22 || m_216.m_8 == 31) {
        for (int i = 0; i < m_216.m_24; i++) {
            painter.setPen(QPen(Qt::blue, 1));
            painter.drawLine(getPhysicsX(m_216.m_104[i]) + 2, getPhysicsY(m_216.m_8104[i]) + 2,
                             getPhysicsX(m_216.m_104[i]) - 2, getPhysicsY(m_216.m_8104[i]) - 2);
            painter.drawLine(getPhysicsX(m_216.m_104[i]) + 2, getPhysicsY(m_216.m_8104[i]) - 2,
                             getPhysicsX(m_216.m_104[i]) - 2, getPhysicsY(m_216.m_8104[i]) + 2);
        }
        if (m_216.m_8 == 13 || m_216.m_8 == 15 || m_216.m_8 == 19 || m_216.m_8 == 20 || m_216.m_8 == 21 || m_216.m_8 == 22) {
            double x[100];
            double y[100] HOST_ZERO;
            for (int i = 0; i < 50; i++) {
                x[i] = -(m_216.m_32 * 1.2 / 50) * (50 - i);
                x[i + 50] = m_216.m_32 * 1.2 / 50 * i;
                if (!m_216.m_16112.isNull()) {
                    char *str = new char[strlen(m_216.m_16112.latin1()) + 1];
                    HOST_COPY(str, m_216.m_16112.latin1(), strlen(m_216.m_16112.latin1()) + 1);
                    int ok;
                    int ok2;
                    double d = VariableFunctionValue(str, x[i], &ok);
                    if (ok == 1)
                        y[i] = d;
                    d = VariableFunctionValue(str, x[i + 50], &ok2);
                    if (ok2 == 1)
                        y[i + 50] = d;
                    HOST_DELETE str;
                }
            }
            if (m_216.m_8 == 13) {
                painter.setPen(QPen(QColor(0, 128, 0), 1));
                if (m_216.m_16108.find("x=") == -1) {
                    for (int i = 0; i < 99; i++) {
                        if (getPhysicsY(y[i]) >= 0 && getPhysicsY(y[i]) <= 240)
                            painter.drawLine(getPhysicsX(x[i]), getPhysicsY(y[i]), getPhysicsX(x[i + 1]), getPhysicsY(y[i + 1]));
                    }
                    painter.drawText(10, 20, tr(("线性方程: y=" + m_216.m_16108).latin1()));
                } else {
                    QString str(m_216.m_16108);
                    double d = str.replace(QRegExp("x="), "").toDouble();
                    painter.drawLine(getPhysicsX(d), 0, getPhysicsX(d), m_216.m_4);
                    painter.drawText(10, 20, tr(("线形方程: x=" + QString::number(d)).latin1()));
                }
            } else if (m_216.m_8 == 15) {
                painter.setPen(QPen(QColor(64, 0, 0), 1));
                for (int i = 0; i < 99; i++) {
                    if (getPhysicsY(y[i]) >= 0 && getPhysicsY(y[i]) <= 240)
                        painter.drawLine(getPhysicsX(x[i]), getPhysicsY(y[i]), getPhysicsX(x[i + 1]), getPhysicsY(y[i + 1]));
                }
                painter.drawText(10, 20, tr(("正态方程: y=" + m_216.m_16108).latin1()));
            } else if (m_216.m_8 == 20) {
                painter.setPen(QPen(QColor(0, 255, 255), 1));
                for (int i = 0; i < 99; i++) {
                    if (getPhysicsY(y[i]) >= 0 && getPhysicsY(y[i]) <= 240)
                        painter.drawLine(getPhysicsX(x[i]), getPhysicsY(y[i]), getPhysicsX(x[i + 1]), getPhysicsY(y[i + 1]));
                }
                painter.drawText(10, 20, tr(("幂方程: y=" + m_216.m_16108).latin1()));
            } else if (m_216.m_8 == 19) {
                painter.setPen(QPen(QColor(128, 0, 255), 1));
                for (int i = 0; i < 99; i++) {
                    if (getPhysicsY(y[i]) >= 0 && getPhysicsY(y[i]) <= 240)
                        painter.drawLine(getPhysicsX(x[i]), getPhysicsY(y[i]), getPhysicsX(x[i + 1]), getPhysicsY(y[i + 1]));
                }
                painter.drawText(10, 20, tr(("二次方程: y=" + m_216.m_16108).latin1()));
            } else if (m_216.m_8 == 21) {
                painter.setPen(QPen(QColor(128, 0, 0), 1));
                for (int i = 0; i < 99; i++) {
                    if (getPhysicsY(y[i]) >= 0 && getPhysicsY(y[i]) <= 240)
                        painter.drawLine(getPhysicsX(x[i]), getPhysicsY(y[i]), getPhysicsX(x[i + 1]), getPhysicsY(y[i + 1]));
                }
                painter.drawText(10, 20, tr(("三次方程: y=" + m_216.m_16108).latin1()));
            } else if (m_216.m_8 == 22) {
                painter.setPen(QPen(QColor(128, 128, 0), 1));
                for (int i = 0; i < 99; i++) {
                    if (getPhysicsY(y[i]) >= 0 && getPhysicsY(y[i]) <= 240)
                        painter.drawLine(getPhysicsX(x[i]), getPhysicsY(y[i]), getPhysicsX(x[i + 1]), getPhysicsY(y[i + 1]));
                }
                painter.drawText(10, 20, tr(("四次方程: y=" + m_216.m_16108).latin1()));
            }
        } else if (m_216.m_8 == 17) {
            double x[100];
            double y[100] HOST_ZERO;
            for (int i = 0; i < 100; i++) {
                x[i] = m_216.m_32 * 1.2 / 100 * (i + 1);
                if (!m_216.m_16112.isNull()) {
                    char *str = new char[strlen(m_216.m_16112.latin1()) + 1];
                    HOST_COPY(str, m_216.m_16112.latin1(), strlen(m_216.m_16112.latin1()) + 1);
                    int ok;
                    double d = VariableFunctionValue(str, x[i], &ok);
                    if (ok == 1)
                        y[i] = d;
                    HOST_DELETE str;
                }
            }
            painter.setPen(QPen(QColor(0, 0, 255), 1));
            for (int i = 0; i < 99; i++) {
                if (getPhysicsY(y[i]) >= 0 && getPhysicsY(y[i]) <= 240)
                    painter.drawLine(getPhysicsX(x[i]), getPhysicsY(y[i]), getPhysicsX(x[i + 1]), getPhysicsY(y[i + 1]));
            }
            painter.drawText(10, 20, tr(("对数方程: y=" + m_216.m_16108).latin1()));
        } else if (m_216.m_8 == 18) {
            int n = m_216.m_16112.find(QRegExp("|"));
            if (n != -1) {
                double a = m_216.m_16112.mid(0, n).toDouble();
                double b = m_216.m_16112.mid(n + 1, m_216.m_16112.length()).toDouble();
                double x[100];
                double y[100] HOST_ZERO;
                for (int i = 0; i < 50; i++) {
                    x[i] = -(m_216.m_32 * 1.2 / 50) * (50 - i);
                    y[i] = a * pow(b, x[i]);
                    x[i + 50] = m_216.m_32 * 1.2 / 50 * i;
                    y[i + 50] = a * pow(b, x[i + 50]);
                }
                painter.setPen(QPen(QColor(255, 0, 255), 1));
                for (int i = 0; i < 99; i++) {
                    if (getPhysicsY(y[i]) >= 0 && getPhysicsY(y[i]) <= 240)
                        painter.drawLine(getPhysicsX(x[i]), getPhysicsY(y[i]), getPhysicsX(x[i + 1]), getPhysicsY(y[i + 1]));
                }
                painter.drawText(10, 20, tr(("指数方程: y=" + m_216.m_16108).latin1()));
            }
        } else if (m_216.m_8 == 31) {
            painter.drawText(10, 20, tr(m_216.m_56.latin1()));
        }
    }
}

DMSStatPalettedlg::~DMSStatPalettedlg()
{
    if (m_216.m_8 == 28 && m_212)
        delete m_212;
}

DMSStatPalettedlg::DMSStatPalettedlg(tag_StatPalette statPalette, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true), m_216(statPalette)
{
    initUI();
}

void DMSStatPalettedlg::initUI()
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("统计作图"));
    setFont(QFont("times", 14, 50));
    if (m_216.m_8 == 28)
        m_212 = new QTextBrowser(this);
}

tag_StatPalette DMSStatPalettedlg::getSetPalette()
{
    return m_216;
}

void DMSStatPalettedlg::coordinateToPels(QPainter *painter, double x, double y)
{
    painter->setPen(QPen(Qt::black, 3));
    painter->drawLine(HOST_NEAR(getPhysicsX(x)) + 2, m_216.m_16, HOST_NEAR(getPhysicsX(x)) + 2, HOST_NEAR(getPhysicsY(y)));
}

int DMSStatPalettedlg::getPhysicsX(double d)
{
    return dmsPix(m_216.m_12 + (m_216.m_0 - m_216.m_12 - 18) / m_216.m_32 * d);
}

int DMSStatPalettedlg::getPhysicsY(double d)
{
    return dmsPix(m_216.m_16 - (m_216.m_16 - 18) / m_216.m_40 * d);
}
