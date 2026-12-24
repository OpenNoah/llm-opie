/* vlpalcoholburner.cpp -- VLPAlcoholBurner (vendor 0x4F78F0..0x507420).
 *
 * drawFlame() and drawFlameLine() are also in the chemistry lab (VLC). */

#include "vlpalcoholburner.h"
#include "vlphobdais.h"
#include "vlmath.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include "nk2pub.h"

/* A point's colour, by parts (memory order of little-endian QRgb). */
union COLOR_RGB {
    uint rgb;
    struct {
        unsigned char b, g, r, a;
    };
};


int     VLPAlcoholBurner::s_iNum = 0;
QImage* VLPAlcoholBurner::s_pImgBase = 0;
QImage* VLPAlcoholBurner::s_pImgCover = 0;

/* Without the flame. */
QRect VLPAlcoholBurner::baseRect()
{
    QRect r = m_rect;
    if (m_bBurning)
        r.rTop() += m_iFlameHeight;
    return r;
}

long VLPAlcoholBurner::containsPoint(int x, int y)
{
    QRect r = baseRect();
    return x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom();
}

void VLPAlcoholBurner::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgBase) {
        delete s_pImgBase;
        s_pImgBase = 0;
    }
    if (s_pImgCover) {
        delete s_pImgCover;
        s_pImgCover = 0;
    }
}

void VLPAlcoholBurner::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_pHeated = 0;
        return;
    }
    m_pHeated = findUtensil((long)m_pHeated);
}

VLPAlcoholBurner::~VLPAlcoholBurner()
{
    s_iNum--;
    freeOriginImages();
}

void VLPAlcoholBurner::loadOriginImages()
{
    if (!s_pImgBase) {
        s_pImgBase = new QImage;
        loadResImg(*s_pImgBase, "jiujd", 1);
    }
    if (!s_pImgCover) {
        s_pImgCover = new QImage;
        loadResImg(*s_pImgCover, "jiujd_g", 1);
    }
}

void VLPAlcoholBurner::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_rect.bottom()));
    list.append(QString::number(m_bBurning));
    list.append(QString::number(m_iFlameWidth));
    list.append(QString::number(m_iFlameHeight));
    list.append(QString::number(m_iFlameType));
    addUtensilToStringList(list, m_pHeated);
}

/* Softens the outline a[0..94] of a flame (0..n-1 the left side, the rest the right one) with two lines outside of
 * it, in c1 and c2. */
void VLPAlcoholBurner::drawFlameLine(QPainter* p, const QPointArray& a, int n, int c1, int c2)
{
    int i;
    p->setPen(QColor(c1));
    p->moveTo(a[0].x() - 1, a[0].y());
    for (i = 1; i < n; i++)
        p->lineTo(a[i].x() - 1, a[i].y());
    p->moveTo(a[n].x(), a[45].y());
    for (i = n; i < 95; i++)
        p->lineTo(a[i].x(), a[i].y());
    p->setPen(QColor(c2));
    p->moveTo(a[0].x() - 2, a[0].y());
    for (i = 1; i < n; i++)
        p->lineTo(a[i].x() - 2, a[i].y());
    p->moveTo(a[n].x() + 1, a[45].y());
    for (i = n; i < 95; i++)
        p->lineTo(a[i].x() + 1, a[i].y());
}

/* The flame of a spirit lamp in rect: outer part c3, middle c2, inner c1, mixed into the background back by k.
 * type: 0 blown from above (two tips), 1 standing, 2, 3 bent. The outlines are in hundredths of rect, 0..44 the
 * left side up, 45..94 the right side down, and flicker at each call. */
void VLPAlcoholBurner::drawFlame(const QRect& rect, int c1, int c2, int c3, int back, QPainter* p, double k, int type)
{
    if (p == 0)
        return;
    static QPointArray flame1(95);
    static QPointArray flame1s(95);
    static QPointArray inner(95);
    static QPointArray inners(95);
    static QPointArray middle(95);
    static QPointArray middles(95);
    static QPointArray flame0(95);
    static QPointArray flame0s(95);
    static QPointArray flame2(95);
    static QPointArray flame2s(95);
    static QPointArray flame3(95);
    static QPointArray flame3s(95);
    static QPointArray unused(95);

    flame1[0] = QPoint(42, 99);
    flame1[1] = QPoint(40, 97);
    flame1[2] = QPoint(38, 95);
    flame1[3] = QPoint(36, 93);
    flame1[4] = QPoint(36, 92);
    flame1[5] = QPoint(35, 91);
    flame1[6] = QPoint(34, 90);
    flame1[7] = QPoint(33, 89);
    flame1[8] = QPoint(33, 88);
    flame1[9] = QPoint(32, 87);
    flame1[10] = QPoint(32, 83);
    flame1[11] = QPoint(31, 82);
    flame1[12] = QPoint(31, 81);
    flame1[13] = QPoint(30, 80);
    flame1[14] = QPoint(30, 78);
    flame1[15] = QPoint(29, 78);
    flame1[16] = QPoint(29, 65);
    flame1[17] = QPoint(30, 64);
    flame1[18] = QPoint(30, 58);
    flame1[19] = QPoint(31, 57);
    flame1[20] = QPoint(31, 52);
    flame1[21] = QPoint(32, 51);
    flame1[22] = QPoint(32, 45);
    flame1[23] = QPoint(33, 44);
    flame1[24] = QPoint(33, 41);
    flame1[25] = QPoint(34, 40);
    flame1[26] = QPoint(34, 37);
    flame1[27] = QPoint(35, 37);
    flame1[28] = QPoint(35, 34);
    flame1[29] = QPoint(36, 33);
    flame1[30] = QPoint(36, 32);
    flame1[31] = QPoint(37, 31);
    flame1[32] = QPoint(37, 29);
    flame1[33] = QPoint(38, 28);
    flame1[34] = QPoint(38, 26);
    flame1[35] = QPoint(39, 25);
    flame1[36] = QPoint(40, 24);
    flame1[37] = QPoint(40, 23);
    flame1[38] = QPoint(41, 22);
    flame1[39] = QPoint(41, 20);
    flame1[40] = QPoint(42, 20);
    flame1[41] = QPoint(42, 18);
    flame1[42] = QPoint(43, 17);
    flame1[43] = QPoint(43, 16);
    flame1[44] = QPoint(44, 15);
    flame1[45] = QPoint(45, 14);
    flame1[46] = QPoint(45, 14);
    flame1[47] = QPoint(46, 15);
    flame1[48] = QPoint(46, 17);
    flame1[49] = QPoint(47, 18);
    flame1[50] = QPoint(47, 19);
    flame1[51] = QPoint(48, 20);
    flame1[52] = QPoint(48, 23);
    flame1[53] = QPoint(49, 24);
    flame1[54] = QPoint(49, 26);
    flame1[55] = QPoint(50, 27);
    flame1[56] = QPoint(51, 27);
    flame1[57] = QPoint(51, 28);
    flame1[58] = QPoint(52, 29);
    flame1[59] = QPoint(52, 31);
    flame1[60] = QPoint(53, 31);
    flame1[61] = QPoint(53, 33);
    flame1[62] = QPoint(54, 34);
    flame1[63] = QPoint(54, 35);
    flame1[64] = QPoint(55, 36);
    flame1[65] = QPoint(55, 39);
    flame1[66] = QPoint(56, 40);
    flame1[67] = QPoint(56, 42);
    flame1[68] = QPoint(57, 43);
    flame1[69] = QPoint(57, 46);
    flame1[70] = QPoint(58, 47);
    flame1[71] = QPoint(58, 51);
    flame1[72] = QPoint(59, 52);
    flame1[73] = QPoint(59, 57);
    flame1[74] = QPoint(60, 58);
    flame1[75] = QPoint(60, 66);
    flame1[76] = QPoint(61, 66);
    flame1[77] = QPoint(61, 79);
    flame1[78] = QPoint(60, 80);
    flame1[79] = QPoint(60, 83);
    flame1[80] = QPoint(59, 83);
    flame1[81] = QPoint(59, 87);
    flame1[82] = QPoint(58, 87);
    flame1[83] = QPoint(58, 90);
    flame1[84] = QPoint(57, 90);
    flame1[85] = QPoint(57, 92);
    flame1[86] = QPoint(56, 92);
    flame1[87] = QPoint(56, 93);
    flame1[88] = QPoint(55, 94);
    flame1[89] = QPoint(55, 95);
    flame1[90] = QPoint(54, 96);
    flame1[91] = QPoint(53, 97);
    flame1[92] = QPoint(52, 98);
    flame1[93] = QPoint(51, 99);
    flame1[94] = QPoint(42, 99);

    flame0[0] = QPoint(35, 99);
    flame0[1] = QPoint(35, 98);
    flame0[2] = QPoint(34, 97);
    flame0[3] = QPoint(33, 96);
    flame0[4] = QPoint(33, 94);
    flame0[5] = QPoint(32, 94);
    flame0[6] = QPoint(32, 92);
    flame0[7] = QPoint(31, 92);
    flame0[8] = QPoint(31, 90);
    flame0[9] = QPoint(30, 90);
    flame0[10] = QPoint(30, 87);
    flame0[11] = QPoint(29, 87);
    flame0[12] = QPoint(29, 83);
    flame0[13] = QPoint(28, 83);
    flame0[14] = QPoint(28, 77);
    flame0[15] = QPoint(27, 77);
    flame0[16] = QPoint(27, 73);
    flame0[17] = QPoint(26, 73);
    flame0[18] = QPoint(26, 70);
    flame0[19] = QPoint(25, 70);
    flame0[20] = QPoint(25, 67);
    flame0[21] = QPoint(24, 67);
    flame0[22] = QPoint(24, 65);
    flame0[23] = QPoint(23, 65);
    flame0[24] = QPoint(23, 64);
    flame0[25] = QPoint(22, 64);
    flame0[26] = QPoint(22, 63);
    flame0[27] = QPoint(22, 62);
    flame0[28] = QPoint(21, 62);
    flame0[29] = QPoint(21, 61);
    flame0[30] = QPoint(20, 61);
    flame0[31] = QPoint(20, 59);
    flame0[32] = QPoint(19, 59);
    flame0[33] = QPoint(19, 57);
    flame0[34] = QPoint(18, 57);
    flame0[35] = QPoint(18, 56);
    flame0[36] = QPoint(17, 55);
    flame0[37] = QPoint(17, 53);
    flame0[38] = QPoint(16, 53);
    flame0[39] = QPoint(15, 52);
    flame0[40] = QPoint(14, 51);
    flame0[41] = QPoint(13, 51);
    flame0[42] = QPoint(13, 50);
    flame0[43] = QPoint(12, 50);
    flame0[44] = QPoint(11, 50);
    flame0[45] = QPoint(10, 49);
    flame0[46] = QPoint(79, 49);
    flame0[47] = QPoint(78, 50);
    flame0[48] = QPoint(77, 50);
    flame0[49] = QPoint(77, 51);
    flame0[50] = QPoint(76, 52);
    flame0[51] = QPoint(76, 53);
    flame0[52] = QPoint(75, 53);
    flame0[53] = QPoint(75, 54);
    flame0[54] = QPoint(74, 55);
    flame0[55] = QPoint(74, 56);
    flame0[56] = QPoint(73, 57);
    flame0[57] = QPoint(73, 58);
    flame0[58] = QPoint(72, 59);
    flame0[59] = QPoint(71, 59);
    flame0[60] = QPoint(71, 60);
    flame0[61] = QPoint(70, 60);
    flame0[62] = QPoint(70, 62);
    flame0[63] = QPoint(69, 62);
    flame0[64] = QPoint(69, 63);
    flame0[65] = QPoint(68, 64);
    flame0[66] = QPoint(67, 65);
    flame0[67] = QPoint(67, 66);
    flame0[68] = QPoint(66, 66);
    flame0[69] = QPoint(66, 68);
    flame0[70] = QPoint(65, 68);
    flame0[71] = QPoint(65, 71);
    flame0[72] = QPoint(64, 71);
    flame0[73] = QPoint(64, 75);
    flame0[74] = QPoint(63, 75);
    flame0[75] = QPoint(63, 77);
    flame0[76] = QPoint(62, 77);
    flame0[77] = QPoint(62, 81);
    flame0[78] = QPoint(61, 81);
    flame0[79] = QPoint(61, 87);
    flame0[80] = QPoint(60, 87);
    flame0[81] = QPoint(60, 92);
    flame0[82] = QPoint(59, 92);
    flame0[83] = QPoint(59, 94);
    flame0[84] = QPoint(58, 95);
    flame0[85] = QPoint(58, 96);
    flame0[86] = QPoint(58, 97);
    flame0[87] = QPoint(57, 97);
    flame0[88] = QPoint(57, 98);
    flame0[89] = QPoint(57, 99);
    flame0[90] = QPoint(57, 99);
    flame0[91] = QPoint(57, 99);
    flame0[92] = QPoint(57, 99);
    flame0[93] = QPoint(57, 99);
    flame0[94] = QPoint(35, 99);

    flame2[0] = QPoint(35, 99);
    flame2[1] = QPoint(35, 98);
    flame2[2] = QPoint(34, 97);
    flame2[3] = QPoint(33, 96);
    flame2[4] = QPoint(33, 94);
    flame2[5] = QPoint(32, 94);
    flame2[6] = QPoint(32, 92);
    flame2[7] = QPoint(31, 92);
    flame2[8] = QPoint(31, 90);
    flame2[9] = QPoint(30, 90);
    flame2[10] = QPoint(30, 87);
    flame2[11] = QPoint(29, 87);
    flame2[12] = QPoint(29, 83);
    flame2[13] = QPoint(28, 83);
    flame2[14] = QPoint(28, 77);
    flame2[15] = QPoint(27, 77);
    flame2[16] = QPoint(27, 73);
    flame2[17] = QPoint(26, 73);
    flame2[18] = QPoint(26, 70);
    flame2[19] = QPoint(25, 70);
    flame2[20] = QPoint(25, 67);
    flame2[21] = QPoint(24, 67);
    flame2[22] = QPoint(24, 65);
    flame2[23] = QPoint(23, 65);
    flame2[24] = QPoint(23, 64);
    flame2[25] = QPoint(22, 64);
    flame2[26] = QPoint(22, 63);
    flame2[27] = QPoint(22, 62);
    flame2[28] = QPoint(21, 62);
    flame2[29] = QPoint(21, 61);
    flame2[30] = QPoint(20, 61);
    flame2[31] = QPoint(20, 59);
    flame2[32] = QPoint(19, 59);
    flame2[33] = QPoint(19, 57);
    flame2[34] = QPoint(18, 57);
    flame2[35] = QPoint(18, 56);
    flame2[36] = QPoint(17, 55);
    flame2[37] = QPoint(17, 53);
    flame2[38] = QPoint(16, 53);
    flame2[39] = QPoint(15, 52);
    flame2[40] = QPoint(14, 51);
    flame2[41] = QPoint(13, 51);
    flame2[42] = QPoint(13, 50);
    flame2[43] = QPoint(12, 50);
    flame2[44] = QPoint(11, 50);
    flame2[45] = QPoint(10, 49);
    flame2[46] = QPoint(79, 52);
    flame2[47] = QPoint(78, 52);
    flame2[48] = QPoint(77, 52);
    flame2[49] = QPoint(77, 52);
    flame2[50] = QPoint(76, 52);
    flame2[51] = QPoint(76, 53);
    flame2[52] = QPoint(75, 53);
    flame2[53] = QPoint(75, 54);
    flame2[54] = QPoint(74, 55);
    flame2[55] = QPoint(74, 56);
    flame2[56] = QPoint(73, 57);
    flame2[57] = QPoint(73, 58);
    flame2[58] = QPoint(72, 59);
    flame2[59] = QPoint(71, 59);
    flame2[60] = QPoint(71, 60);
    flame2[61] = QPoint(70, 60);
    flame2[62] = QPoint(70, 62);
    flame2[63] = QPoint(69, 62);
    flame2[64] = QPoint(69, 63);
    flame2[65] = QPoint(68, 64);
    flame2[66] = QPoint(67, 65);
    flame2[67] = QPoint(67, 66);
    flame2[68] = QPoint(66, 66);
    flame2[69] = QPoint(66, 68);
    flame2[70] = QPoint(65, 68);
    flame2[71] = QPoint(65, 71);
    flame2[72] = QPoint(64, 71);
    flame2[73] = QPoint(64, 75);
    flame2[74] = QPoint(63, 75);
    flame2[75] = QPoint(63, 77);
    flame2[76] = QPoint(62, 77);
    flame2[77] = QPoint(62, 81);
    flame2[78] = QPoint(61, 81);
    flame2[79] = QPoint(61, 87);
    flame2[80] = QPoint(60, 87);
    flame2[81] = QPoint(60, 92);
    flame2[82] = QPoint(59, 92);
    flame2[83] = QPoint(59, 94);
    flame2[84] = QPoint(58, 95);
    flame2[85] = QPoint(58, 96);
    flame2[86] = QPoint(58, 97);
    flame2[87] = QPoint(57, 97);
    flame2[88] = QPoint(57, 98);
    flame2[89] = QPoint(57, 99);
    flame2[90] = QPoint(57, 99);
    flame2[91] = QPoint(57, 99);
    flame2[92] = QPoint(57, 99);
    flame2[93] = QPoint(57, 99);
    flame2[94] = QPoint(35, 99);

    flame3[0] = QPoint(35, 99);
    flame3[1] = QPoint(35, 98);
    flame3[2] = QPoint(34, 97);
    flame3[3] = QPoint(33, 96);
    flame3[4] = QPoint(33, 94);
    flame3[5] = QPoint(32, 94);
    flame3[6] = QPoint(32, 92);
    flame3[7] = QPoint(31, 92);
    flame3[8] = QPoint(31, 90);
    flame3[9] = QPoint(30, 90);
    flame3[10] = QPoint(30, 87);
    flame3[11] = QPoint(29, 87);
    flame3[12] = QPoint(29, 83);
    flame3[13] = QPoint(28, 83);
    flame3[14] = QPoint(28, 77);
    flame3[15] = QPoint(27, 77);
    flame3[16] = QPoint(27, 73);
    flame3[17] = QPoint(26, 73);
    flame3[18] = QPoint(26, 70);
    flame3[19] = QPoint(25, 70);
    flame3[20] = QPoint(25, 67);
    flame3[21] = QPoint(25, 54);
    flame3[22] = QPoint(26, 53);
    flame3[23] = QPoint(27, 49);
    flame3[24] = QPoint(28, 46);
    flame3[25] = QPoint(29, 43);
    flame3[26] = QPoint(30, 54);
    flame3[27] = QPoint(31, 52);
    flame3[28] = QPoint(32, 54);
    flame3[29] = QPoint(36, 58);
    flame3[30] = QPoint(38, 59);
    flame3[31] = QPoint(41, 60);
    flame3[32] = QPoint(48, 60);
    flame3[33] = QPoint(49, 59);
    flame3[34] = QPoint(50, 59);
    flame3[35] = QPoint(53, 58);
    flame3[36] = QPoint(74, 36);
    flame3[37] = QPoint(77, 34);
    flame3[38] = QPoint(78, 33);
    flame3[39] = QPoint(81, 30);
    flame3[40] = QPoint(81, 37);
    flame3[41] = QPoint(81, 37);
    flame3[42] = QPoint(81, 37);
    flame3[43] = QPoint(81, 37);
    flame3[44] = QPoint(81, 37);
    flame3[45] = QPoint(81, 37);
    flame3[46] = QPoint(75, 52);
    flame3[47] = QPoint(75, 52);
    flame3[48] = QPoint(75, 52);
    flame3[49] = QPoint(75, 52);
    flame3[50] = QPoint(75, 52);
    flame3[51] = QPoint(75, 53);
    flame3[52] = QPoint(75, 53);
    flame3[53] = QPoint(75, 54);
    flame3[54] = QPoint(74, 55);
    flame3[55] = QPoint(74, 56);
    flame3[56] = QPoint(73, 57);
    flame3[57] = QPoint(73, 58);
    flame3[58] = QPoint(72, 59);
    flame3[59] = QPoint(71, 59);
    flame3[60] = QPoint(71, 60);
    flame3[61] = QPoint(70, 60);
    flame3[62] = QPoint(70, 62);
    flame3[63] = QPoint(69, 62);
    flame3[64] = QPoint(69, 63);
    flame3[65] = QPoint(68, 64);
    flame3[66] = QPoint(67, 65);
    flame3[67] = QPoint(67, 66);
    flame3[68] = QPoint(66, 66);
    flame3[69] = QPoint(66, 68);
    flame3[70] = QPoint(65, 68);
    flame3[71] = QPoint(65, 71);
    flame3[72] = QPoint(64, 71);
    flame3[73] = QPoint(64, 75);
    flame3[74] = QPoint(63, 75);
    flame3[75] = QPoint(63, 77);
    flame3[76] = QPoint(62, 77);
    flame3[77] = QPoint(62, 81);
    flame3[78] = QPoint(61, 81);
    flame3[79] = QPoint(61, 87);
    flame3[80] = QPoint(60, 87);
    flame3[81] = QPoint(60, 92);
    flame3[82] = QPoint(59, 92);
    flame3[83] = QPoint(59, 94);
    flame3[84] = QPoint(58, 95);
    flame3[85] = QPoint(58, 96);
    flame3[86] = QPoint(58, 97);
    flame3[87] = QPoint(57, 97);
    flame3[88] = QPoint(57, 98);
    flame3[89] = QPoint(57, 99);
    flame3[90] = QPoint(57, 99);
    flame3[91] = QPoint(57, 99);
    flame3[92] = QPoint(57, 99);
    flame3[93] = QPoint(57, 99);
    flame3[94] = QPoint(35, 99);

    int top = rect.top();
    int left = rect.left();
    int h = rect.height();
    int w = rect.width();
    double kx = w / 100.0;
    double ky = h / 100.0;
    int i;
    for (i = 0; i < 95; i++) {
        flame1[i].setX((int)(left + kx * flame1[i].x()));
        flame1[i].setY((int)(top + ky * flame1[i].y()));
        inner[i].setX(left + (flame1[i].x() - left) / 5 + w * 2 / 5);
        inner[i].setY(top + (flame1[i].y() - top) / 4 + h * 3 / 4);
        middle[i].setX(left + (flame1[i].x() - left) / 2 + w / 4);
        middle[i].setY(top + (flame1[i].y() - top) / 2 + (h / 2 + 5));
        flame0[i].setX((int)(left + kx * flame0[i].x()));
        flame0[i].setY((int)(top + ky * flame0[i].y()));
        flame2[i].setX((int)(left + kx * flame2[i].x()));
        flame2[i].setY((int)(top + ky * flame2[i].y()));
        flame3[i].setX((int)(left + kx * flame3[i].x()));
        flame3[i].setY((int)(top + ky * flame3[i].y()));
    }
    static double flicker;
    static int range;
    if (k > 0.8)
        range = 3;
    else
        range = 2;
    flicker = random(range) / 10.0;
    double k1 = k - flicker;
    COLOR_RGB s1, s2, s3, cb, col1, col2, col3;
    s1.rgb = c1;
    s2.rgb = c2;
    s3.rgb = c3;
    cb.rgb = back;
    col3 = s3;
    col3.r = (uint)(k1 * s3.r + (1.0 - k1) * cb.r);
    col3.g = (uint)(k1 * s3.g + (1.0 - k1) * cb.g);
    col3.b = (uint)(k1 * s3.b + (1.0 - k1) * cb.b);
    col2 = s2;
    col2.r = (uint)(k * s2.r + (1.0 - k) * col3.r);
    col2.g = (uint)(k * s2.g + (1.0 - k) * col3.g);
    col2.b = (uint)(k * s2.b + (1.0 - k) * col3.b);
    col1 = s1;
    col1.r = (uint)(k * s1.r + (1.0 - k) * col2.r);
    col1.g = (uint)(k * s1.g + (1.0 - k) * col2.g);
    col1.b = (uint)(k * s1.b + (1.0 - k) * col2.b);
    for (i = 0; i < 95; i++) {
        flame0s[i] = flame0[i];
        flame2s[i] = flame2[i];
        flame3s[i] = flame3[i];
        flame1s[i] = flame1[i];
        inners[i] = inner[i];
        middles[i] = middle[i];
    }
    static int dy, dx;
    dy = random(4);
    dx = random(1);
    for (i = 16; i < 21; i++) {
        flame2s[i].setY(flame2[i].y() + dy);
        flame2s[i].setX(flame2[i].x() + dx);
        flame3s[i].setY(flame3[i].y() + dy);
        flame3s[i].setX(flame3[i].x() + dx);
    }
    for (i = 68; i < 80; i++) {
        flame2s[i].setY(flame2[i].y() + dy);
        flame2s[i].setX(flame2[i].x() + dx);
    }
    for (i = 40; i < 80; i++) {
        flame3s[i].setY(flame3[i].y() + dy);
        flame3s[i].setX(flame3[i].x() + dx);
    }
    for (i = 16; i < 45; i++) {
        flame0s[i].setY(flame0[i].y() + dy);
        flame0s[i].setX(flame0[i].x() + dx);
    }
    for (i = 47; i < 77; i++) {
        flame0s[i].setY(flame0[i].y() + dy);
        flame0s[i].setX(flame0[i].x() + dx);
    }
    for (i = 16; i < 77; i++) {
        flame1s[i].setY(flame1s[i].y() + dy);
        inners[i].setY(inners[i].y() + dy);
        middles[i].setY(middles[i].y() + dy);
        flame1s[i].setX(flame1s[i].x() + dx);
        inners[i].setX(inners[i].x() + dx);
        middles[i].setX(middles[i].x() + dx);
    }
    p->setBrush(QBrush(QColor(col3.rgb), Qt::SolidPattern));
    p->setPen(Qt::NoPen);
    if (type == 0)
        p->drawPolygon(flame0s);
    else if (type == 1)
        p->drawPolygon(flame1s);
    else if (type == 2)
        p->drawPolygon(flame2s);
    else if (type == 3)
        p->drawPolygon(flame3s);
    p->setBrush(QBrush(QColor(col2.rgb), Qt::SolidPattern));
    p->drawPolygon(middles);
    p->setBrush(QBrush(QColor(col1.rgb), Qt::SolidPattern));
    p->drawPolygon(inners);
    int l1 = qRgb((int)(col3.r * 0.5 + cb.r * 0.5), (int)(col3.g * 0.5 + cb.g * 0.5), (int)(col3.b * 0.5 + cb.b * 0.5));
    int l2 = qRgb((int)(col3.r * 0.2 + cb.r * 0.8), (int)(col3.g * 0.2 + cb.g * 0.8), (int)(col3.b * 0.2 + cb.b * 0.8));
    if (type == 0)
        drawFlameLine(p, flame0s, 45, l1, l2);
    else if (type == 1)
        drawFlameLine(p, flame1s, 45, l1, l2);
    else if (type == 2)
        drawFlameLine(p, flame2s, 45, l1, l2);
    else if (type == 3)
        drawFlameLine(p, flame3s, 22, l1, l2);
    l1 = qRgb((int)(col3.r * 0.5 + col2.r * 0.5), (int)(col3.g * 0.5 + col2.g * 0.5), (int)(col3.b * 0.5 + col2.b * 0.5));
    l2 = qRgb((int)(col2.r * 0.2 + col3.r * 0.8), (int)(col2.g * 0.2 + col3.g * 0.8), (int)(col2.b * 0.2 + col3.b * 0.8));
    drawFlameLine(p, middles, 45, l1, l2);
    l1 = qRgb((int)(col2.r * 0.5 + col1.r * 0.5), (int)(col2.g * 0.5 + col1.g * 0.5), (int)(col2.b * 0.5 + col1.b * 0.5));
    l2 = qRgb((int)(col1.r * 0.2 + col2.r * 0.8), (int)(col1.g * 0.2 + col2.g * 0.8), (int)(col1.b * 0.2 + col2.b * 0.8));
    drawFlameLine(p, inners, 45, l1, l2);
}

void VLPAlcoholBurner::redraw()
{
    int w = s_pImgBase->width();
    int h = s_pImgBase->height();
    QImage* top;
    int topH;
    int x;
    if (m_bBurning) {
        QRect rect(0, 0, m_iFlameWidth, m_iFlameHeight);
        QPixmap pix(rect.size());
        QPainter p(&pix);
        drawFlame(rect, 0xff0000, 0xffff64, 0xc8c8ff, 0xffffff, &p, 0.5, m_iFlameType);
        p.end();
        m_imgFlame = pix;
        m_imgFlame.setAlphaBuffer(true);
        top = &m_imgFlame;
        topH = top->height();
        h += topH;
        x = (w - m_iFlameWidth) / 2 + 2;
    } else {
        top = s_pImgCover;
        topH = top->height() - 4;
        h += topH;
        x = (w - top->width()) / 2;
    }
    QPixmap pix(w, h);
    *m_pImage = pix;
    paintTransImage(*s_pImgBase, *m_pImage, 0, 0, topH, -1, -1);
    paintTransImage(*top, *m_pImage, 0.5, x, 0, -1, -1);
    mainImageChanged();
}

/* Looks for the lowest beaker or ring above the flame, which then burns up to
 * it and is spread. */
void VLPAlcoholBurner::resetBurningLink()
{
    m_pHeated = 0;
    if (!m_bBurning)
        return;
    int oldHeight = m_iFlameHeight;
    int oldType = m_iFlameType;
    m_iFlameType = 1;
    m_iFlameWidth = s_pImgBase->width() * 2 / 3;
    m_iFlameHeight = s_pImgBase->height() * 2 / 3;
    QRect rect((s_pImgBase->width() - m_iFlameWidth) / 2, 0, m_iFlameWidth, m_iFlameHeight);
    rect.moveBy(m_rect.left(), m_rect.bottom() - s_pImgBase->height() - m_iFlameHeight + 1);
    int cx = (rect.left() + rect.right()) / 2;
    int limit = rect.bottom() - rect.height() / 5;
    int bottom = 0;
    for (VLPUtensil* u = g_utensilList.first(); u; u = g_utensilList.next()) {
        QRect r;
        if (u->getType() == UT_BEAKER)
            r = u->getRect();
        else if (u->getType() == UT_HOB_DAIS)
            r = ((VLPHobDais*)u)->burningBottomRect();
        else
            continue;
        if (r.isNull())
            continue;
        if (r.left() < cx && cx < r.right() && rect.top() < r.bottom() && r.bottom() < limit
            && bottom < r.bottom()) {
            bottom = r.bottom();
            m_pHeated = u;
        }
    }
    if (m_pHeated) {
        m_iFlameType = 0;
        m_iFlameHeight = (rect.bottom() - bottom) * 2;
    }
    if (oldHeight != m_iFlameHeight || oldType != m_iFlameType)
        redraw();
}

void VLPAlcoholBurner::positionChanged(int, int)
{
    resetBurningLink();
}

long VLPAlcoholBurner::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this)
        return 0;
    if (u->getType() == UT_HOB_DAIS || u->getType() == UT_BEAKER)
        resetBurningLink();
    return 0;
}

/* u is still in the list. */
void VLPAlcoholBurner::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (!u || u == this)
        return;
    if (u->getType() == UT_HOB_DAIS || u->getType() == UT_BEAKER)
        resetBurningLink();
}

void VLPAlcoholBurner::readDataOK()
{
    redraw();
}

void VLPAlcoholBurner::timeChanged(long)
{
    if (m_bBurning)
        redraw();
}

void VLPAlcoholBurner::setBurning(bool b)
{
    m_bBurning = b;
    resetBurningLink();
    redraw();
}

VLPAlcoholBurner::VLPAlcoholBurner(int x, int y)
    : VLPUtensil(UT_ALCOHOL_BURNER, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_iFlameType = 1;
    m_bBurning = 0;
    m_pHeated = 0;
    m_iFlameWidth = 0;
    m_iFlameHeight = 0;
    redraw();
}

void VLPAlcoholBurner::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_rect.rBottom() = list[n++].toInt();
    m_bBurning = list[n++].toInt();
    m_iFlameWidth = list[n++].toInt();
    m_iFlameHeight = list[n++].toInt();
    m_iFlameType = list[n++].toInt();
    m_pHeated = (VLPUtensil*)list[n++].toULong();
}
