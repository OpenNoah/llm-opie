/*
 * petrole.h: the pet property tables and the save-data check code, defined
 * in petrole.cpp (vendor TU 0x5ad1e0..0x5adf28; its classes T_smart_role,
 * T_upgrade_congratulation, T_pet_status and T_pet_status_shape are declared
 * elsewhere, see prov_u23.h). File name is a guess.
 */
#ifndef PETROLE_H
#define PETROLE_H

/* experience needed for each grade */
extern int experience_data[29];
/* per pet kind: [0] energy per grade, [1..3] initial values, [4] hunger per
 * grade, [6] friendly per grade, [7] cleanness per grade, ... */
extern int pet_property_init_data[3][11];

int pet_save_check_code_generate(const unsigned char *data, int len, unsigned char *code);
int pet_data_valid_check(unsigned char *data, int len, unsigned char code);

#endif
