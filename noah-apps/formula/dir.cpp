// A directory of the data file. Reconstructed from the vendor's binary.
#include <iostream>
#include "dir.h"

NK2Dir::NK2Dir()
{
    m_upperDirAddr = 0;
    m_itemSum = 0;
    m_level = 0;
    m_index = 0;
    m_dataAddr = 0;
}

NK2Dir::~NK2Dir()
{
}

void NK2Dir::setUpperDirAddr(int value)
{
    m_upperDirAddr = value;
}

int NK2Dir::getUpperDirAddr()
{
    return m_upperDirAddr;
}

void NK2Dir::setCurrDirItemSum(int value)
{
    m_itemSum = value;
}

int NK2Dir::getCurrDirItemSum()
{
    return m_itemSum;
}

void NK2Dir::setLevel(int value)
{
    m_level = value;
}

int NK2Dir::getLevel()
{
    return m_level;
}

void NK2Dir::setSelectCurrIndex(int value)
{
    m_index = value;
}

int NK2Dir::getSelectCurrIndex()
{
    return m_index;
}

void NK2Dir::setCurrDirDataAddr(int value)
{
    m_dataAddr = value;
}

int NK2Dir::getCurrDirDataAddr()
{
    return m_dataAddr;
}

void NK2Dir::addNextDirMarker(int marker)
{
    m_markers.push_back(marker);
}

int NK2Dir::getNextDirMarker()
{
#ifndef __mips__
    if (m_index < 0 || m_index >= (int)m_markers.size())    // no data file
        return -1;
#endif
    return m_markers.at(m_index);
}

void NK2Dir::addNextDirAddr(int addr)
{
    m_addrs.push_back(addr);
}

int NK2Dir::getNextDirAddr()
{
#ifndef __mips__
    if (m_index < 0 || m_index >= (int)m_addrs.size())
        return 0;
#endif
    return m_addrs.at(m_index);
}
