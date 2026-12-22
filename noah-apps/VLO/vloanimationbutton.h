#ifndef VLOANIMATIONBUTTON_H
#define VLOANIMATIONBUTTON_H

/* VLOAnimationButton: the 动画按钮 (animation button) utensil (vendor
 * TU 0x4F2170..0x4F6240). A labelled button at m_point2; pressing it
 * in play mode moves (along a line segment) or rotates the utensils
 * named in its 器件 lists. Edited in VLODongHuaPro / DHPWidget.
 *
 * Object layout (192 B; VLOUtensil ends at +132):
 *   +132 int     m_iWidth            button width (40, or the label's + 3)
 *   +136 QString m_lineText          the label
 *   +140 QString m_moveQiJian        utensils to move
 *   +144 QString m_partMoveQiJian    utensils to move part of
 *   +148 QString m_alongQiJian       the segment to move along
 *   +152 int     m_iMoveWay
 *   +156 int     m_iSpeedtoMove
 *   +160 QString m_rotateQiJian      utensils to rotate
 *   +164 int     m_iRotateWay
 *   +168 double  m_dRotateStartAngle
 *   +176 double  m_dRotateEndAngle
 *   +184 int     m_iSpeedtoRotate
 *   +188 QString m_tsButton */

#include "vloutensil.h"
#include <qstring.h>

class VLOAnimationButton : public VLOUtensil
{
public:
    VLOAnimationButton();
    ~VLOAnimationButton();

    void    emptyHook();
    void    endMoveSelectedPart(int dx, int dy);
    long    getMoveWaytoMove();
    void    setMoveWaytoMove(long l);
    long    getSpeedtoMove();
    void    setSpeedtoMove(long l);
    long    getRotateWaytoMove();
    void    setRotateWaytoMove(long l);
    double  getRotateStartAngle();
    void    setRotateStartAngle(double d);
    double  getRotateEndAngle();
    void    setRotateEndAngle(double d);
    long    getSpeedtoRotate();
    void    setSpeedtoRotate(long l);
    QString getTSButton();
    QString getRotateQiJian();
    QString getAlongQiJian();
    QString getPartMoveQiJian();
    QString getMoveQiJian();
    QString getLineText();
    void    setTSButton(QString& s);
    void    setRotateQiJian(QString& s);
    void    setAlongQiJian(QString& s);
    void    setPartMoveQiJian(QString& s);
    void    setMoveQiJian(QString& s);
    void    setShowLineEditText(QString& s);
    void    drawControlPoints(QPainter& p);
    QRect   tryToMoveSelectedPart(int dx, int dy);
    int     selectPart(int x, int y);
    bool    containsPoint(int x, int y);
    void    readDataFromStringList(QStringList& list, int& n);
    void    saveDataToStringList(QStringList& list);
    void    redraw();
    void    saveDataToImageList(QValueList<QImage>& list);
    void    readDataFromImageList(QValueList<QImage>& list, int& n);

    static int s_iNum;

    int     m_iWidth;               /* +132 */
    QString m_lineText;             /* +136 */
    QString m_moveQiJian;           /* +140 */
    QString m_partMoveQiJian;       /* +144 */
    QString m_alongQiJian;          /* +148 */
    int     m_iMoveWay;             /* +152 */
    int     m_iSpeedtoMove;         /* +156 */
    QString m_rotateQiJian;         /* +160 */
    int     m_iRotateWay;           /* +164 */
    double  m_dRotateStartAngle;    /* +168 */
    double  m_dRotateEndAngle;      /* +176 */
    int     m_iSpeedtoRotate;       /* +184 */
    QString m_tsButton;             /* +188 */
};

#endif /* VLOANIMATIONBUTTON_H */
