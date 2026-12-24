/* vlcbuble.h: the particle effects in a container: rising gas bubbles and settling solids. */
#ifndef VLCBUBLE_H
#define VLCBUBLE_H

#include "vlpainter.h"
#include <qrect.h>
#include <qpoint.h>
#include <qimage.h>

/* A colour as a number or by its parts. */
union COLOR_RGB {
    uint rgb;
    struct {
        uchar b, g, r, a;
    };
};

class TBuble
{
public:
    TBuble(QRect& rect, uint back, uint color);
    ~TBuble();

    void CreateParticle(int x, int w, int y, int num, int speed, int size, int fromx, int fromy, int type);
    void MoveParticle();
    void Draw_Particle(VLPainter& p);
    void ChangeLiquidface(int y);
    void ChangeColor(uint back, uint color);
    void Stop();
    void Start();
    bool MoveLiquidface(int dy);
    void SetBackImage(int rx, int ry, int x, int y, const QImage& img);
    void ChangeRect(const QRect& rect, int rx, int ry, int x, int y, const QImage& img);

private:
    struct PARTICLE {
        double x, y;
        double angle;       /* direction of the movement */
        double speed;
        double turn;
        double life;        /* gone when <= 0 */
        double fade;
        uint   color;
        double life0;
        int    size;
        bool   fromtube;    /* still going down below the end of a tube */
        double r;
        int    no;
    };

    QImage    m_image;
    QImage    m_image1;
    QImage    m_image2;
    PARTICLE  m_particle[200];
    uint      m_color;
    uint      m_backcolor;
    QRect     m_rect;
    uint*     m_line[240];
    uint*     m_line1[240];
    uint*     m_line2[240];
    uint      m_color1;
    COLOR_RGB m_c;
    bool      m_run;
    bool      m_b22129;
    int       m_w22132[3];
    int       m_liquidface;
    QImage    m_image3;
    QPoint    m_point;
    QPoint    m_point1;
    int       m_w22168[4];
    int       m_w22184;
    int       m_times;
    bool      m_bBackImage;     /* +22192 */
    int       m_fromx;
    int       m_fromy;
    int       m_count;
};

class TDeposit
{
public:
    TDeposit(QRect& rect);
    ~TDeposit();

    void CreateParticle(uint* color, double* size, int n, int x, int y);
    void MoveParticle();
    void Draw_Particle(VLPainter& p);
    void Disappear_Particle(VLPainter& p, double k);
    void ChangeRect(QRect& rect);
    void ChangeBackColor(uint color);
    void PrepareChange();
    void MixColor(int* c1, int* c2);
    void ClearParticle();

private:
    struct PARTICLE {
        double x, y;
        double angle;
        double speed;
        double turn;
        double life;        /* gone when <= 0 */
        double fade;
        uint   color;
        double life0;
        int    size;
        double r;
        int    no;          /* number of its colour, 0..99 */
    };

    PARTICLE m_particle[400];
    uint     m_color[50];
    int      m_w38600;
    uint     m_backcolor;
    uint     m_oldcolor;    /* the background m_image1 still has */
    QRect    m_rect;
    int      m_w38628[4];
    QImage   m_image;       /* the particles */
    QImage   m_image1;      /* what is shown: the particles mixed into the liquid */
    bool     m_stop;
    int      m_count;
    bool     m_clear;
    bool     m_active;
};

extern TBuble* myrq_buble[100];
extern TDeposit* myrq_deposit[100];

#endif /* VLCBUBLE_H */
