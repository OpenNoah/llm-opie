/*
 * WndFactory.h: WndFactory, which creates ebook's windows.
 *
 * Reconstructed from the vendor binary.
 */
#ifndef WNDFACTORY_H
#define WNDFACTORY_H

#include "AbstractWnd.h"

class WndFactory
{
public:
    static AbstractWnd *CreateWnd(E_WndFlag flag);
};

#endif
