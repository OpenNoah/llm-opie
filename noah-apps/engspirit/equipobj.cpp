/*
 * equipobj.cpp: EquipmentObject (vendor TU 0x4a1784..0x4a20e8), followed by
 * the hospital windows' dialog_scroll_end() / dialog_text_end() slots (the
 * vendor kept them in this TU).
 *
 * Functions marked "unreferenced" have no vendor .dynsym entry; their names
 * are guessed.
 */
#include <iostream>

#include "equipobj.h"
#include "hospital.h"
#include "prov_u05to09.h"

using namespace std;

/* unreferenced */
QPixmap EquipmentObject::getPicture() const
{
    return picture;
}

/* unreferenced */
void EquipmentObject::setPicture(QString file)
{
    /* An empty "then" branch: the vendor's code tests the saved load()
     * result after the temporary path is destroyed ("!" would be
     * evaluated before). */
    if (picture.load("/mnt/Data/pe/icons/equipment/" + file)) {
    } else {
        cout << " 装备图片装载失败 " << endl;
    }
}

EquipmentObject::~EquipmentObject()
{
}

EquipmentObject::EquipmentObject()
{
    x_coordinate = 0;
    y_coordinate = 0;
    put_length = 0;
    put_width = 0;
    charm = 0;
    strong = 0;
    brains = 0;
    blood_max = 0;
    dear = 0;
    mood_per_sec = 0;
    blood_per_sec = 0;
    picture_id = 0;
}

/* The nurse's text has been read: healthy -> close; otherwise hide the text
 * and show the medicine (paintEvent) until "next" brings up the menu. */
void T_hospital_dialog::dialog_scroll_end()
{
    if (medicine == 0) {
        delete this;
    } else {
        text_view->hide();
        show_medicine = true;
    }
}

void T_hospital_dialog::dialog_text_end()
{
}

void T_hospital_ok::dialog_scroll_end()
{
    delete this;
}

void T_hospital_fail::dialog_scroll_end()
{
    delete this;
}
