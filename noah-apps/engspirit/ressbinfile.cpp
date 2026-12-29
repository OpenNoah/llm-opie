/*
 * ressbinfile.cpp: readers of the resource .bin files
 * (vendor TU 0x4f6310..0x4f7860; the QArray<char> weak functions at its end
 * are instantiated here).
 *
 * Vendor quirks kept:
 * - get*ItemFromBinFile(hdr, index, item) have no return statement after
 *   read(); the value returned is whatever read() left in v0.
 * - loadRessBinFile reads the picture table into a fixed 0x1800-byte buffer
 *   (512 entries) without checking pic_count.
 * - getDecorateItemFromBinFile prints "DecorateItemFromBinFile" when the
 *   picture is not found; the other kinds are silent.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <qcstring.h>

#include "ressbinfile.h"

int getConsumeItemFromBinFile(RessFileHeader *hdr, int index, CONSUME_TYPE *item)
{
    if (hdr->fd < 0)
        return 0;
    int offset = hdr->item_offset + index * sizeof(CONSUME_TYPE);
    lseek(hdr->fd, offset, SEEK_SET);
/* Newer g++ emits no return at all without the statement. */
#if __GNUC__ > 4 || defined(__clang__)
    return read(hdr->fd, item, sizeof(CONSUME_TYPE));
#else
    read(hdr->fd, item, sizeof(CONSUME_TYPE));
#endif
    /* Vendor quirk: no return statement (see above). */
}

int getDecorateItemFromBinFile(RessFileHeader *hdr, int index, DECORATE_TYPE *item)
{
    if (hdr->fd < 0)
        return 0;
    int offset = hdr->item_offset + index * sizeof(DECORATE_TYPE);
    lseek(hdr->fd, offset, SEEK_SET);
/* Newer g++ emits no return at all without the statement. */
#if __GNUC__ > 4 || defined(__clang__)
    return read(hdr->fd, item, sizeof(DECORATE_TYPE));
#else
    read(hdr->fd, item, sizeof(DECORATE_TYPE));
#endif
    /* Vendor quirk: no return statement (see above). */
}

int getEquipmentItemFromBinFile(RessFileHeader *hdr, int index, EQUIPMENT_TYPE *item)
{
    if (hdr->fd < 0)
        return 0;
    int offset = hdr->item_offset + index * sizeof(EQUIPMENT_TYPE);
    lseek(hdr->fd, offset, SEEK_SET);
/* Newer g++ emits no return at all without the statement. */
#if __GNUC__ > 4 || defined(__clang__)
    return read(hdr->fd, item, sizeof(EQUIPMENT_TYPE));
#else
    read(hdr->fd, item, sizeof(EQUIPMENT_TYPE));
#endif
    /* Vendor quirk: no return statement (see above). */
}

int getPrimpItemFromBinFile(RessFileHeader *hdr, int index, PRIMP_TYPE *item)
{
    if (hdr->fd < 0)
        return 0;
    int offset = hdr->item_offset + index * sizeof(PRIMP_TYPE);
    lseek(hdr->fd, offset, SEEK_SET);
/* Newer g++ emits no return at all without the statement. */
#if __GNUC__ > 4 || defined(__clang__)
    return read(hdr->fd, item, sizeof(PRIMP_TYPE));
#else
    read(hdr->fd, item, sizeof(PRIMP_TYPE));
#endif
    /* Vendor quirk: no return statement (see above). */
}

QPixmap getConsumeItemFromBinFile(RessFileHeader *hdr, int pic_id)
{
    QPixmap pix;
    _RESS_PIC_ENTRY_ *tab = hdr->pic_table;
    int i;

    if (hdr->fd >= 0) {
        for (i = 0; i < hdr->pic_count; i++) {
            if (tab[i].id == pic_id) {
                QByteArray buf(tab[i].size);
                lseek(hdr->fd, tab[i].offset, SEEK_SET);
                read(hdr->fd, buf.data(), tab[i].size);
                pix.loadFromData(buf);
                return pix;
            }
        }
    }
    return pix;
}

QPixmap getEquipmentItemFromBinFile(RessFileHeader *hdr, int pic_id)
{
    QPixmap pix;
    _RESS_PIC_ENTRY_ *tab = hdr->pic_table;
    int i;

    if (hdr->fd >= 0) {
        for (i = 0; i < hdr->pic_count; i++) {
            if (tab[i].id == pic_id) {
                QByteArray buf(tab[i].size);
                lseek(hdr->fd, tab[i].offset, SEEK_SET);
                read(hdr->fd, buf.data(), tab[i].size);
                pix.loadFromData(buf);
                return pix;
            }
        }
    }
    return pix;
}

QPixmap getPrimpItemFromBinFile(RessFileHeader *hdr, int pic_id)
{
    QPixmap pix;
    _RESS_PIC_ENTRY_ *tab = hdr->pic_table;
    int i;

    if (hdr->fd >= 0) {
        for (i = 0; i < hdr->pic_count; i++) {
            if (tab[i].id == pic_id) {
                QByteArray buf(tab[i].size);
                lseek(hdr->fd, tab[i].offset, SEEK_SET);
                read(hdr->fd, buf.data(), tab[i].size);
                pix.loadFromData(buf);
                return pix;
            }
        }
    }
    return pix;
}

QPixmap getDecorateItemFromBinFile(RessFileHeader *hdr, int pic_id)
{
    QPixmap pix;
    _RESS_PIC_ENTRY_ *tab = hdr->pic_table;
    int i;

    if (hdr->fd >= 0) {
        for (i = 0; i < hdr->pic_count; i++) {
            if (tab[i].id == pic_id) {
                QByteArray buf(tab[i].size);
                lseek(hdr->fd, tab[i].offset, SEEK_SET);
                read(hdr->fd, buf.data(), tab[i].size);
                pix.loadFromData(buf);
                return pix;
            }
        }
        puts("DecorateItemFromBinFile");
    }
    return pix;
}

bool loadRessBinFile(const char *file, RessFileHeader *hdr)
{
    int fd = open(file, O_RDONLY);
    hdr->fd = fd;
    if (fd < 0)
        return false;
    read(fd, hdr, sizeof(RessFileHeader));
    hdr->fd = fd;
    puts("Bin File Info:");
    printf("Id Count:%d\n", hdr->item_count);
    printf("PIC Id Count:%d\n", hdr->pic_count);
#ifdef __mips__
    hdr->pic_table = (_RESS_PIC_ENTRY_ *)malloc(0x1800);
#else
    if (hdr->pic_count < 0)
        hdr->pic_count = 0;
    hdr->pic_table = (_RESS_PIC_ENTRY_ *)calloc(hdr->pic_count + 1, sizeof(_RESS_PIC_ENTRY_));
    if (hdr->pic_table == NULL)
        hdr->pic_count = 0;
#endif
    int offset = hdr->pic_table_offset;
    lseek(hdr->fd, offset, SEEK_SET);
    read(hdr->fd, hdr->pic_table, hdr->pic_count * sizeof(_RESS_PIC_ENTRY_));
    return true;
}

QPixmap getOtherItemFromBinFile(RessFileHeader *hdr, int pic_id)
{
    QPixmap pix;
    _RESS_PIC_ENTRY_ *tab = hdr->pic_table;
    int i;

    if (hdr->fd >= 0) {
        for (i = 0; i < hdr->pic_count; i++) {
            if (tab[i].id == pic_id) {
                QByteArray buf(tab[i].size);
                lseek(hdr->fd, tab[i].offset, SEEK_SET);
                read(hdr->fd, buf.data(), tab[i].size);
                pix.loadFromData(buf);
                return pix;
            }
        }
    }
    return pix;
}

int getOtherItemFromBinFile(RessFileHeader *hdr, int index, MISSION_TYPE *item)
{
    if (hdr->fd < 0)
        return 0;
    int offset = hdr->item_offset + index * sizeof(MISSION_TYPE);
    lseek(hdr->fd, offset, SEEK_SET);
/* Newer g++ emits no return at all without the statement. */
#if __GNUC__ > 4 || defined(__clang__)
    return read(hdr->fd, item, sizeof(MISSION_TYPE));
#else
    read(hdr->fd, item, sizeof(MISSION_TYPE));
#endif
    /* Vendor quirk: no return statement; the caller gets read()'s result
       only because it is still in v0. */
}

void unloadRessBinFile(RessFileHeader *hdr)
{
    if (hdr->fd >= 0) {
        free(hdr->pic_table);
        close(hdr->fd);
    }
}
