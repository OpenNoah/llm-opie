#ifndef VLPBUBLE_H
#define VLPBUBLE_H

/* VLPBuble: the bubbles in a boiling liquid (vendor 0x570EC0..0x5729A4, the
 * TBuble of the chemistry laboratory). */

#include <qimage.h>
#include <qpainter.h>
#include <qpoint.h>
#include <qrect.h>

#define BUBLE_PARTICLE_MAX_NUM 200

/* A colour as a number or by its parts. */
union COLOR_RGB
{
    unsigned int rgb;
    struct
    {
        unsigned char b, g, r, a;
    };
};

class VLPBuble
{
public:
    VLPBuble(const QRect& rect);
    VLPBuble(const QRect& rect, unsigned int back, unsigned int color);     /* nobody calls it */
    ~VLPBuble();

    void init();
    void CreateParticle(int x, int w, int y, int num, int speed, int size, int fromx, int fromy, int type);
    void MoveParticle();
    void Draw_Particle(QPainter& p);
    void ChangeLiquidface(int y);

    /* Nobody calls these; the names are ours. */
    void ChangeColor(unsigned int back, unsigned int color);
    void Stop();
    void Start();
    bool MoveLiquidface(int dy);
    void SetBackImage(int rx, int ry, int x, int y, const QImage& img);
    void ChangeRect(const QRect& rect, int rx, int ry, int x, int y, const QImage& img);

    int count() const { return m_count; }       /* name ours */

private:
    struct PARTICLE
    {
        unsigned int color;
        int    size;
        int    no;          /* unused */
        double x, y;
        double angle;       /* direction of the movement */
        double speed;
        double turn;
        double life;        /* gone when <= 0 */
        double fade;        /* unused */
        double life0;
        double r;           /* unused */
        bool   fromtube;    /* still going down below the end of a tube */
    };

    int          m_count;
    QImage       m_image;
    QImage       m_image1;
    QImage       m_image2;
    PARTICLE     m_particle[BUBLE_PARTICLE_MAX_NUM];
    unsigned int m_backcolor;
    unsigned int m_color;
    QRect        m_rect;
    unsigned int* m_line[240];
    unsigned int* m_line1[240];
    unsigned int* m_line2[240];
    unsigned int m_color1;
    COLOR_RGB    m_c;
    bool         m_run;
    bool         m_b22129;          /* 22129..: unused; named by the vendor offset */
    int          m_w22132[3];
    int          m_liquidface;
    QImage       m_image3;
    QPoint       m_point;
    QPoint       m_point1;
    int          m_w22168[4];
    int          m_w22184;
    int          m_times;
    bool         m_bBackImage;  /* SetBackImage() was called */
    int          m_fromx;
    int          m_fromy;
};

#endif /* VLPBUBLE_H */
