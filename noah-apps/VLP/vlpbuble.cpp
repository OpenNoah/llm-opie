/* vlpbuble.cpp -- VLPBuble, the bubbles in a boiling liquid (vendor
 * 0x570EC0..0x5729A4). */

#include "vlpbuble.h"
#include "vlpdefs.h"
#include "vlmath.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "nk2pub.h"


void VLPBuble::ChangeLiquidface(int y)
{
    m_liquidface = y;
}

void VLPBuble::ChangeColor(unsigned int back, unsigned int color)
{
    m_backcolor = back;
    m_color = color;
    m_color1 = color;
}

void VLPBuble::Stop()
{
    m_run = false;
}

void VLPBuble::Start()
{
    m_run = true;
}

bool VLPBuble::MoveLiquidface(int dy)
{
    int y = m_liquidface + dy;
    if (y > m_rect.bottom() - m_rect.top() - 15)
        return false;
    m_liquidface = y;
    return true;
}

VLPBuble::~VLPBuble()
{
}

void VLPBuble::Draw_Particle(QPainter& p)
{
    int w = m_image.width();
    int h = m_image.height();
    for (int i = 0; i < m_count; i++) {
        if (m_particle[i].life <= 0)
            continue;
        p.setPen(QColor(m_particle[i].color));
        if (m_particle[i].x - 1.0 < w && m_particle[i].y - 1.0 < h &&
            m_particle[i].x + 1.0 > 0 && m_particle[i].y + 1.0 > 0) {
            if (m_particle[i].size < 4) {
                m_c.rgb = m_particle[i].color;
                if (m_c.r + 30 > 255)
                    m_c.r = 255;
                else
                    m_c.r += 30;
                if (m_c.g + 30 > 255)
                    m_c.g = 255;
                else
                    m_c.g += 30;
                if (m_c.b + 30 > 255)
                    m_c.b = 255;
                else
                    m_c.b += 30;
                p.setPen(QColor(m_c.rgb));
            }
            if (m_particle[i].size == 1.0) {
                p.setPen(QColor(m_c.rgb));
                p.drawPoint((int)m_particle[i].x, (int)m_particle[i].y);
            } else {
                int d = (int)(m_particle[i].size * 1.5 + 1.0);
                double r = m_particle[i].size / 2.0;
                p.setBrush(QBrush(Qt::white));
                p.drawEllipse((int)(m_particle[i].x - r), (int)(m_particle[i].y - r), d, d);
            }
        }
    }
}

void VLPBuble::MoveParticle()
{
    int i;
    for (i = 0; i < m_count; i++) {
        if (m_particle[i].life <= 0) {
            for (int j = i; j < m_count - 1; j++)
                m_particle[j] = m_particle[j + 1];
            m_count--;
        }
    }
    for (i = 0; i < m_count; i++) {
        m_particle[i].x += cos(m_particle[i].angle) * m_particle[i].speed;
        if (!m_particle[i].fromtube) {
            m_particle[i].y -= m_particle[i].speed;
        } else if (m_particle[i].y > m_fromy - 1 && m_particle[i].y < m_fromy + 12) {
            m_particle[i].y += m_particle[i].speed;
        } else {
            m_particle[i].fromtube = false;
            m_particle[i].y -= m_particle[i].speed;
        }
        m_particle[i].angle += m_particle[i].turn * random(2);
        if (m_particle[i].y - 2.0 <= m_liquidface)
            m_particle[i].life = -1.0;
        if (m_particle[i].x - m_particle[i].size / 2 < 0)
            m_particle[i].angle = PI - m_particle[i].angle;
        if (m_particle[i].x + m_particle[i].size > m_rect.right() - m_rect.left())
            m_particle[i].angle = PI - m_particle[i].angle;
    }
}

/* Every third call adds num bubbles, at a random place above y or at the end
 * of a tube (fromx, fromy). */
void VLPBuble::CreateParticle(int x, int, int y, int num, int speed, int size, int fromx, int fromy, int type)
{
    m_fromx = fromx;
    m_fromy = fromy;
    if (num < 0)
        num = 1;
    m_times++;
    if (m_count > BUBLE_PARTICLE_MAX_NUM || m_count + num > BUBLE_PARTICLE_MAX_NUM) {
        qWarning("CreateParticle000, range over BUBLE_PARTICLE_MAX_NUM");
        return;
    }
    if (m_run && m_times % 3 == 0) {
        int end = m_count + num;
        if (size > 4)
            size = 4;
        for (int i = m_count; i < end; i++) {
            if (m_fromx || m_fromy) {
                m_particle[i].fromtube = true;
                m_particle[i].x = m_fromx + random(2) - random(2);
                m_particle[i].y = m_fromy + random(2) - random(2);
            } else {
                m_particle[i].fromtube = false;
                m_particle[i].x = x + random(m_rect.right() - m_rect.left() - x - 10);
                m_particle[i].y = m_rect.bottom() - m_rect.top() - y;
            }
            if (type == 1)
                m_particle[i].fromtube = false;
            m_particle[i].angle = random(3) * (10.0 / 180.0) * PI + 80.0 / 180.0 * PI;
            m_particle[i].turn = random(3) * (2.0 / 180.0) * PI + 358.0 / 180.0 * PI;
            m_particle[i].life = 1.0;
            m_particle[i].color = m_color;
            m_particle[i].life0 = 1.0;
            if (size > 0) {
                if (size < 4)
                    size = 2;
                m_particle[i].size = random(size) + 1;
                if (m_particle[i].size == 2)
                    m_particle[i].speed = speed / 2;
                if (m_particle[i].size > 2)
                    m_particle[i].speed = speed / m_particle[i].size;
                if (m_particle[i].size == 1)
                    m_particle[i].speed = speed;
                if (m_particle[i].speed == 0)
                    m_particle[i].speed = 1.0;
            } else {
                m_particle[i].size = 1;
                m_particle[i].speed = random(speed - 5) + 1;
            }
            m_count++;
        }
    }
}

/* The part of img behind the liquid: (rx, ry) is img's own position. */
void VLPBuble::SetBackImage(int rx, int ry, int x, int y, const QImage& img)
{
    if (img != QImage((const char**)0))
        m_image2 = img.copy(x - rx, y - ry, m_image2.width(), m_image2.height());
    m_bBackImage = true;
    for (int i = 0; i < m_image2.height(); i++)
        m_line2[i] = (unsigned int*)m_image2.scanLine(i);
}

void VLPBuble::ChangeRect(const QRect& rect, int rx, int ry, int x, int y, const QImage& img)
{
    m_rect = rect;
    if (!m_bBackImage)
        return;
    if (img != QImage((const char**)0))
        m_image2 = img.copy(x - rx, y - ry, m_image2.width(), m_image2.height());
    for (int i = 0; i < m_image2.height(); i++)
        m_line2[i] = (unsigned int*)m_image2.scanLine(i);
}

void VLPBuble::init()
{
    int i;
    m_liquidface = 0;
    m_times = 0;
    memset(m_line, 0, sizeof(m_line));
    memset(m_line1, 0, sizeof(m_line1));
    m_count = 0;
    m_run = true;
    m_b22129 = false;
    m_image.create(m_rect.size(), IMG_DEPTH);
    m_image.setAlphaBuffer(false);
    m_image.fill(0xffffff);
    m_image1 = m_image.copy();
    m_image2 = m_image.copy();
    for (i = 0; i < m_image.height(); i++)
        m_line[i] = (unsigned int*)m_image.scanLine(i);
    for (i = 0; i < m_image1.height(); i++)
        m_line1[i] = (unsigned int*)m_image1.scanLine(i);
    m_color1 = m_color;
    m_w22184 = 0;
    m_w22168[0] = 0;
}

VLPBuble::VLPBuble(const QRect& rect, unsigned int back, unsigned int color)
    : m_backcolor(back), m_color(color), m_rect(rect)
{
    init();
}

VLPBuble::VLPBuble(const QRect& rect)
    : m_backcolor(0xffffff), m_color(0), m_rect(rect)
{
    init();
}
