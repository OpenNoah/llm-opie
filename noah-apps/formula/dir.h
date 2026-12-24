#ifndef DIR_H
#define DIR_H

#include <iostream>
#include <vector>
#include <qobject.h>

// A directory of the data file.
class NK2Dir : public QObject
{
public:
    NK2Dir();
    ~NK2Dir();

    void setUpperDirAddr(int addr);
    int getUpperDirAddr();
    void setCurrDirItemSum(int sum);
    int getCurrDirItemSum();
    void setLevel(int level);
    int getLevel();
    void setSelectCurrIndex(int index);
    int getSelectCurrIndex();
    void setCurrDirDataAddr(int addr);
    int getCurrDirDataAddr();
    void addNextDirMarker(int marker);
    int getNextDirMarker();
    void addNextDirAddr(int addr);
    int getNextDirAddr();

private:
    int m_upperDirAddr;
    int m_itemSum;
    int m_level;
    int m_index;
    int m_dataAddr;
    std::vector<int> m_markers;         // 0: directory, 1: formulas, 2: picture, 3: text
    std::vector<int> m_addrs;
};

#endif
