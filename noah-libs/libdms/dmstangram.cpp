// Tangram: silhouettes to lay with the pieces, and turning or mirroring of the chosen piece.

#include <qmessagebox.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "dmathview.h"
#include "dmspoint.h"
#include "dmsregion.h"
#include "dmstangram.h"
#include "dmstranslate.h"
#include "mainwindow.h"

#include "dmshostinit.h"

double DMSTangram::defaultAng = 45;

DMSTangram::DMSTangram(QCanvas *canvas)
{
    m_48 = canvas;
    m_36 = 0;
    m_52 = new QCanvasPolygon(m_48);
    m_52->setZ(9);
    m_52->show();
}

DMSTangram::~DMSTangram()
{
    m_56.setAutoDelete(true);
    m_56.clear();
    if (m_52)
        delete m_52;
}

void DMSTangram::RotateRegionSelf()
{
    DMSRegion *region = *m_36;
    if (region) {
        if (region->dms80() == 0) {
            QMessageBox::warning(0, tr("信息"), tr("该区域不能移动。"));
            return;
        }
    } else {
        QMessageBox::information(0, tr("信息"), tr("旋转前请选择一区域。"));
        return;
    }
    DMSPoint *center = region->points().at(0);
    region->Peel();
    DMSTranslate translate;
    for (int i = 1; i < (int)region->points().count(); i++)
        translate.FixItem(region->points().at(i), translate.Rotate(region->points().at(i), defaultAng, center));
    if (m_48)
        m_48->update();
}

void DMSTangram::ReverseRotateRegionSelf()
{
    DMSRegion *region = *m_36;
    if (region) {
        if (region->dms80() == 0) {
            QMessageBox::warning(0, tr("信息"), tr("该区域不能移动。"));
            return;
        }
    } else {
        QMessageBox::information(0, tr("信息"), tr("旋转前请选择一区域。"));
        return;
    }
    DMSPoint *center = region->points().at(0);
    region->Peel();
    DMSTranslate translate;
    for (int i = 1; i < (int)region->points().count(); i++)
        translate.FixItem(region->points().at(i), translate.Rotate(region->points().at(i), -defaultAng, center));
    if (m_48)
        m_48->update();
}

// Mirrors the piece at the vertical line through its first point
void DMSTangram::MirrorRegionSelf()
{
    DMSRegion *region = *m_36;
    if (region) {
        if (region->dms80() == 0) {
            QMessageBox::warning(0, tr("信息"), tr("该区域不能移动。"));
            return;
        }
    } else {
        QMessageBox::information(0, tr("信息"), tr("翻转前请选择一区域。"));
        return;
    }
    region->Peel();
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = region->points().at(0)->m_368;
    line.y1 = region->points().at(0)->m_368;        // vendor: x again, any y does for this line
    line.x2 = line.x1;
    line.y2 = line.y1 + 100;
    DMSTranslate translate;
    for (int i = 1; i < (int)region->points().count(); i++) {
        tag_CDMSPOINT p;
        translate.FillStruct(region->points().at(i), &p);
        translate.FixItem(region->points().at(i), GetLineMirrorPoint(p, line));
    }
    if (m_48)
        m_48->update();
}

void DMSTangram::DrawFish()
{
    QPoint points[7] = {
        QPoint(0, 0), QPoint(0, -70), QPoint(35, -35), QPoint(70, -70), QPoint(140, -70), QPoint(175, -35),
        QPoint(140, 0),
    };
    QPointArray a(7);
    m_40 = QPoint(130, 120);
    for (int i = 0; i < 7; i++)
        a.setPoint(i, points[i].x() + m_40.x(), points[i].y() + m_40.y());
    m_52->setPoints(a);
    m_52->setBrush(QBrush(Qt::red, Qt::Dense3Pattern));
    m_52->show();
    if (m_48)
        m_48->update();
}

void DMSTangram::DrawRabbit()
{
    QPoint points[17] = {
        QPoint(0, 0), QPoint(0, -70), QPoint(70, -140), QPoint(35, -140), QPoint(10, -165), QPoint(65, -165),
        QPoint(90, -140), QPoint(105, -140), QPoint(105, -105), QPoint(70, -105), QPoint(70, -95), QPoint(95, -70),
        QPoint(70, -45), QPoint(70, -70), QPoint(50, -50), QPoint(75, -25), QPoint(50, 0),
    };
    QPointArray a(17);
    m_40 = QPoint(150, 180);
    for (int i = 0; i < 17; i++)
        a.setPoint(i, points[i].x() + m_40.x(), points[i].y() + m_40.y());
    m_52->setPoints(a);
    m_52->setBrush(QBrush(Qt::green, Qt::Dense3Pattern));
    m_52->show();
    if (m_48)
        m_48->update();
}

void DMSTangram::DrawFox()
{
    QPoint points[15] = {
        QPoint(0, 0), QPoint(-35, -35), QPoint(-35, -70), QPoint(0, -35), QPoint(0, -70), QPoint(60, -130),
        QPoint(35, -155), QPoint(35, -205), QPoint(60, -180), QPoint(85, -205), QPoint(85, -155), QPoint(70, -140),
        QPoint(70, -70), QPoint(35, -35), QPoint(70, 0),
    };
    QPointArray a(15);
    m_40 = QPoint(150, 205);
    for (int i = 0; i < 15; i++)
        a.setPoint(i, points[i].x() + m_40.x(), points[i].y() + m_40.y());
    m_52->setPoints(a);
    m_52->setBrush(QBrush(QColor(153, 50, 204), Qt::Dense3Pattern));
    m_52->show();
    if (m_48)
        m_48->update();
}

void DMSTangram::DrawBoat()
{
    QPoint points[11] = {
        QPoint(0, 0), QPoint(-25, 0), QPoint(40, -65), QPoint(40, -135), QPoint(75, -100), QPoint(75, -70),
        QPoint(110, -35), QPoint(110, 0), QPoint(100, 0), QPoint(75, 25), QPoint(25, 25),
    };
    QPointArray a(11);
    m_40 = QPoint(140, 150);
    for (int i = 0; i < 11; i++)
        a.setPoint(i, points[i].x() + m_40.x(), points[i].y() + m_40.y());
    m_52->setPoints(a);
    m_52->setBrush(QBrush(Qt::darkCyan, Qt::Dense3Pattern));
    m_52->show();
    if (m_48)
        m_48->update();
}

void DMSTangram::Clear()
{
    m_52->hide();
    if (m_48)
        m_48->update();
}

void DMSTangram::Exit()
{
    if (m_pMainWin)
        m_pMainWin->m_208->show();
    if (m_phandle)
        m_phandle->setAxes(true);
    if (m_pDMathView)
        m_pDMathView->initialize();
    delete this;
}

void DMSTangram::Close()
{
    delete this;
}
