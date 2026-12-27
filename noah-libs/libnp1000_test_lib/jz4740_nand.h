/* The NAND part of Ingenic's jz4740.h, and nandflash_4740.c. The register pages are mapped by the caller. */
#ifndef JZ4740_NAND_H
#define JZ4740_NAND_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG8(addr)      *((volatile u8 *)(addr))
#define REG16(addr)     *((volatile u16 *)(addr))
#define REG32(addr)     *((volatile u32 *)(addr))

#define GPIO_BASE       gpiobase
#define EMC_BASE        emcbase

#define GPIO_PXPIN(n)   (GPIO_BASE + (0x00 + (n)*0x100))
#define GPIO_PXPES(n)   (GPIO_BASE + (0x34 + (n)*0x100))
#define GPIO_PXFUNS(n)  (GPIO_BASE + (0x44 + (n)*0x100))
#define GPIO_PXFUNC(n)  (GPIO_BASE + (0x48 + (n)*0x100))
#define GPIO_PXSELC(n)  (GPIO_BASE + (0x58 + (n)*0x100))
#define GPIO_PXDIRC(n)  (GPIO_BASE + (0x68 + (n)*0x100))
#define REG_GPIO_PXPIN(n)       REG32(GPIO_PXPIN((n)))
#define REG_GPIO_PXPES(n)       REG32(GPIO_PXPES((n)))
#define REG_GPIO_PXFUNS(n)      REG32(GPIO_PXFUNS((n)))
#define REG_GPIO_PXFUNC(n)      REG32(GPIO_PXFUNC((n)))
#define REG_GPIO_PXSELC(n)      REG32(GPIO_PXSELC((n)))
#define REG_GPIO_PXDIRC(n)      REG32(GPIO_PXDIRC((n)))

/* CS1#, CLE, ALE, CS2#..CS4#, FRE#, FWE#, FRB# */
#define __gpio_as_nand()                        \
do {                                            \
    REG_GPIO_PXFUNS(1) = 0x02018000;            \
    REG_GPIO_PXSELC(1) = 0x02018000;            \
    REG_GPIO_PXPES(1) = 0x02018000;             \
    REG_GPIO_PXFUNS(2) = 0x30000000;            \
    REG_GPIO_PXSELC(2) = 0x30000000;            \
    REG_GPIO_PXPES(2) = 0x30000000;             \
    REG_GPIO_PXFUNC(2) = 0x40000000;            \
    REG_GPIO_PXSELC(2) = 0x40000000;            \
    REG_GPIO_PXDIRC(2) = 0x40000000;            \
    REG_GPIO_PXPES(2) = 0x40000000;             \
    REG_GPIO_PXFUNS(1) = 0x00400000;            \
    REG_GPIO_PXSELC(1) = 0x00400000;            \
} while (0)

#define EMC_SMCR1       (EMC_BASE + 0x14)
#define EMC_NFCSR       (EMC_BASE + 0x050)
#define EMC_NFECR       (EMC_BASE + 0x100)
#define EMC_NFPAR0      (EMC_BASE + 0x108)
#define EMC_NFINTS      (EMC_BASE + 0x114)
#define EMC_NFERR0      (EMC_BASE + 0x11c)
#define EMC_NFERR1      (EMC_BASE + 0x120)
#define EMC_NFERR2      (EMC_BASE + 0x124)
#define EMC_NFERR3      (EMC_BASE + 0x128)
#define REG_EMC_SMCR1   REG32(EMC_SMCR1)
#define REG_EMC_NFCSR   REG32(EMC_NFCSR)
#define REG_EMC_NFECR   REG32(EMC_NFECR)
#define REG_EMC_NFINTS  REG32(EMC_NFINTS)
#define REG_EMC_NFERR0  REG32(EMC_NFERR0)
#define REG_EMC_NFERR1  REG32(EMC_NFERR1)
#define REG_EMC_NFERR2  REG32(EMC_NFERR2)
#define REG_EMC_NFERR3  REG32(EMC_NFERR3)

#define EMC_NFCSR_NFCE1         (1 << 1)
#define EMC_NFCSR_NFE1          (1 << 0)
#define EMC_NFECR_PRDY          (1 << 4)
#define EMC_NFECR_RS_DECODING   (0 << 3)
#define EMC_NFECR_RS_ENCODING   (1 << 3)
#define EMC_NFECR_RS            (1 << 2)
#define EMC_NFECR_ERST          (1 << 1)
#define EMC_NFECR_ECCE          (1 << 0)
#define EMC_NFINTS_ERRCNT_BIT   29
#define EMC_NFINTS_ERRCNT_MASK  (0x7 << EMC_NFINTS_ERRCNT_BIT)
#define EMC_NFINTS_DECF         (1 << 3)
#define EMC_NFINTS_ENCF         (1 << 2)
#define EMC_NFINTS_UNCOR        (1 << 1)
#define EMC_NFINTS_ERR          (1 << 0)
#define EMC_NFERR_INDEX_BIT     16
#define EMC_NFERR_INDEX_MASK    (0x1ff << EMC_NFERR_INDEX_BIT)
#define EMC_NFERR_MASK_BIT      0
#define EMC_NFERR_MASK_MASK     (0x1ff << EMC_NFERR_MASK_BIT)

/* The library of the root file system is for the older boards with the smaller flash. */
#ifdef TEST_LIB_ROOTFS
#define NAND_PAGE       2048    /* the flash of this board */
#define NAND_PAGE_OLD   512     /* the other size it accepts */
#define NAND_OOB_BUF    128
#else
#define NAND_PAGE       4096
#define NAND_PAGE_OLD   2048
#define NAND_OOB_BUF    256
#endif

/* Values of option */
#define OOB_ECC         1       /* the buffer holds data and oob */
#define OOB_NO_ECC      2       /* nothing is written or copied */
#define NO_OOB          3       /* the buffer holds data only */

struct upgrade_para;

unsigned int nand_query_4740(void);
int nand_init_4740(int bus_width, int row_cycle, int page_size, int page_per_block,
    unsigned long gbase, unsigned long ebase, unsigned long aport, unsigned long dport, unsigned long cport);
int nand_fini_4740(void);
int nand_read_oob_4740(void *buf, u32 startpage, u32 pagenum);
int nand_read_raw_4740(void *buf, u32 startpage, u32 pagenum);
int nand_erase_4740(int blk_num, int sblk, int force, void (*notify)(int));
int nand_read_4740(void *buf, u32 startpage, u32 pagenum, int option, u32 *curr_page);
int nand_program_4740(struct upgrade_para *para, void *context, int spage, int pages, void (*notify)(int), int option);
u32 nand_read_page_4740(void *context, u32 pg);

#endif
