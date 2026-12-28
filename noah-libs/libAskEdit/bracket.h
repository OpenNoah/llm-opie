// The brackets (libAskEdit.so).
#ifndef BRACKET_H
#define BRACKET_H

#include "symbolbox.h"

class Bracket : public SymbolBox
{
public:
    Bracket(InputHandle *handle);
    bool isBracket();
    static BBox *createTrigonometricFunction1(InputHandle *handle);
    static BBox *createBrackets(InputHandle *handle, Bracket *left, Bracket *right);
    static BBox *createBrackets(int type, InputHandle *handle);
    void resize();
};

class LeftBigBracket : public Bracket
{
public:
    LeftBigBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class LeftMiddleBracket : public Bracket
{
public:
    LeftMiddleBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class LeftSmallBracket : public Bracket
{
public:
    LeftSmallBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class RightBigBracket : public Bracket
{
public:
    RightBigBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class RightMiddleBracket : public Bracket
{
public:
    RightMiddleBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class RightSmallBracket : public Bracket
{
public:
    RightSmallBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class VerticalBracket : public Bracket
{
public:
    VerticalBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class LeftAngleBracket : public Bracket
{
public:
    LeftAngleBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class LeftCeilBracket : public Bracket
{
public:
    LeftCeilBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class LeftFloorBracket : public Bracket
{
public:
    LeftFloorBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class RightAngleBracket : public Bracket
{
public:
    RightAngleBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class RightCeilBracket : public Bracket
{
public:
    RightCeilBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class RightFloorBracket : public Bracket
{
public:
    RightFloorBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class VerbarBracket : public Bracket
{
public:
    VerbarBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class LeftLineSquareBracket : public Bracket
{
public:
    LeftLineSquareBracket(InputHandle *handle);
    void paint(QPainter &p);
};

class RightLineSquareBracket : public Bracket
{
public:
    RightLineSquareBracket(InputHandle *handle);
    void paint(QPainter &p);
};

#endif
