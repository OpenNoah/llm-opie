/*
 * wndfactory.h: WndFactory, creates the window of a T_WndFlag.
 *
 * Reconstructed from the vendor binary.
 */
#ifndef WNDFACTORY_H
#define WNDFACTORY_H

#include "wndglobal.h"

class AbstractWnd;

class WndFactory
{
public:
    static AbstractWnd *CreateWnd(T_WndFlag flag);
};

#endif
