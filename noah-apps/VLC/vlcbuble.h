/* vlcbuble.h: the particle effects in a container: rising gas bubbles and settling solids. */
#ifndef VLCBUBLE_H
#define VLCBUBLE_H

#include "vlpainter.h"
#include <qrect.h>

class TBuble
{
public:
    TBuble(QRect& rect, uint color, uint);
    ~TBuble();

    void CreateParticle(int, int, int, int, int, int, int, int, int);
    void MoveParticle();
    void Draw_Particle(VLPainter&);
    void ChangeLiquidface(int);

private:
    int m_w0[5552];   /* 22208 B; not reconstructed yet */
};

class TDeposit
{
public:
    TDeposit(QRect& rect);
    ~TDeposit();

    void CreateParticle(uint*, double*, int, int, int);
    void MoveParticle();
    void Draw_Particle(VLPainter&);
    void Disappear_Particle(VLPainter&, double);
    void ChangeRect(QRect&);
    void ChangeBackColor(uint);
    void PrepareChange();
    void MixColor(int*, int*);
    void ClearParticle();

private:
    int m_w0[9666];   /* 38664 B; not reconstructed yet */
};

extern TBuble* myrq_buble[100];
extern TDeposit* myrq_deposit[100];

#endif /* VLCBUBLE_H */
