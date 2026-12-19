/*
 * petprimp.cpp: small PetPrimp / MissionRes / ResPack accessors (vendor
 * 0x489be0..0x48a784). They open the ResPack TU (unit u04, which continues
 * at ResPack::get_primp_object 0x48a8f4; its <iostream> static-init
 * functions sit at 0x48a784..0x48a8f4, placed mid-TU by the compiler's
 * call-graph ordering). Merge into that TU; the classes are declared in
 * prov_u03.h until then.
 *
 * Functions without a .dynsym entry (never referenced) have guessed names.
 */
#include "prov_u03.h"

int PetPrimp::getPosition()
{
    return position;
}

void PetPrimp::setObverse_Width()
{
    obverse_width = obverse.size().width();
}

int PetPrimp::getObverse_Width()
{
    return obverse_width;
}

void PetPrimp::setObverse_Height()
{
    obverse_height = obverse.size().height();
}

int PetPrimp::getObverse_Height()
{
    return obverse_height;
}

void PetPrimp::setRear_Width()
{
    rear_width = rear.size().width();
}

int PetPrimp::getRear_Width()
{
    return rear_width;
}

void PetPrimp::setRear_Height()
{
    rear_height = rear.size().height();
}

int PetPrimp::getRear_Height()
{
    return rear_height;
}

void PetPrimp::setLeft_Width()
{
    left_width = left.size().width();
}

int PetPrimp::getLeft_Width()
{
    return left_width;
}

void PetPrimp::setLeft_Height()
{
    left_height = left.size().height();
}

int PetPrimp::getLeft_Height()
{
    return left_height;
}

void PetPrimp::setRight_Width()
{
    right_width = right.size().width();
}

int PetPrimp::getRight_Width()
{
    return right_width;
}

void PetPrimp::setRight_Height()
{
    right_height = right.size().height();
}

int PetPrimp::getRight_Height()
{
    return right_height;
}

void PetPrimp::setObverse_ID(int id)
{
    obverse_id = id;
}

int PetPrimp::getObverse_ID()
{
    return obverse_id;
}

void PetPrimp::setRear_ID(int id)
{
    rear_id = id;
}

int PetPrimp::getRear_ID()
{
    return rear_id;
}

void PetPrimp::setLeft_ID(int id)
{
    left_id = id;
}

int PetPrimp::getLeft_ID()
{
    return left_id;
}

void PetPrimp::setRight_ID(int id)
{
    right_id = id;
}

int PetPrimp::getRight_ID()
{
    return right_id;
}

void MissionRes::setTriggerID(int id)
{
    trigger_id = id;
}

int MissionRes::getTriggerID()
{
    return trigger_id;
}

std::list<ConsumeObject *> *ResPack::getConsumeList()
{
    return consume_list;
}

std::list<DecorateObject *> *ResPack::getDecorateList()
{
    return decorate_list;
}

std::list<DecorateObject *> *ResPack::get_DecorateList()
{
    return decorate_list2;
}

std::list<EquipmentObject *> *ResPack::getEquipmentList()
{
    return equipment_list;
}

std::list<PetPrimp *> *ResPack::getPrimpList()
{
    return primp_list;
}

std::list<MissionRes *> *ResPack::getMissList()
{
    return miss_list;
}

void ResPack::set_weapon_id(int id)
{
    weapon_id = id;
}

void ResPack::set_protect_tool_id(int id)
{
    protect_tool_id = id;
}

void ResPack::set_magic_tool_id(int id)
{
    magic_tool_id = id;
}

void ResPack::set_head_cosmetic_id(int id)
{
    head_cosmetic_id = id;
}

void ResPack::set_back_cosmetic_id(int id)
{
    back_cosmetic_id = id;
}

int ResPack::get_weapon_id()
{
    return weapon_id;
}

int ResPack::get_protect_tool_id()
{
    return protect_tool_id;
}

int ResPack::get_magic_tool_id()
{
    return magic_tool_id;
}

int ResPack::get_head_cosmetic_id()
{
    return head_cosmetic_id;
}

int ResPack::get_back_cosmetic_id()
{
    return back_cosmetic_id;
}

/* 0x48a760: an empty member function (it stores only "this"); never
 * referenced, so its class and name are unknown. */
void ResPack::unknown_48a760()
{
}
