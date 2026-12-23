/*
 * engine.h: the association lookups. The vendor's library has its own, older copy of
 * libnmime_pinyin's second object, with other names; nmime_pinyin.c is compiled here with
 * this header and NMIME_OLD_ENGINE.
 */
#ifndef ENGINE_H
#define ENGINE_H

#define NMIME_OLD_ENGINE
#define NMIME_InitAllBuff           InitAllBuff
#define NMIME_InitDataEngine        InitDataEngine
#define NMIME_UninitDataEngine      UninitDataEngine
#define NMIME_LianXiangImeApp       LianXiangImeApp
#define NMIME_PLianXiangImeKeyApp   PLianXiangImeKeyApp

#include "nmime_pinyin.h"

#endif
