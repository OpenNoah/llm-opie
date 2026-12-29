/* libserialnum.so and libregisternum.so: the serial number and the registration data in the flash. np1501/notes/67-system-tools.md */
#ifndef SERIALNUM_H
#define SERIALNUM_H

#define SERIALNUM_SIZE          16      /* 12 digits, the rest is 0 */
#define REGISTERNUM_SIZE        4096

#ifdef __cplusplus
extern "C" {
#endif

extern int registernumlen;
extern int serialnumlen;

/*
 * All return 0, on the device also after an error. The buffers must have the full size: getserialnum() writes 16 bytes
 * without a final 0, and setserialnum() reads 16 on the device.
 * WARNING: the two set functions erase a block of /dev/mtd1 and write 8 KB. The rest of the block is lost.
 */
int setserialnum(const char *serial);
int getserialnum(char *serial);
int setregisternum(const char *data);
int getregisternum(char *data);

/* WARNING: writes 8 KB of 0x55 to /dev/mtd1, without erasing. Nobody calls it. */
void test(void);

/* The vendor's test for a genuine device, by two system calls of the vendor's kernel. 0: genuine */
int chk(int len, char *buf, char *buf2);
int check_keys(int len);
void create_keys(int len);

#ifdef __cplusplus
}
#endif

#endif
