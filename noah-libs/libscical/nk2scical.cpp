/*
 * NK2Scical -- the scientific-calculator page of SciCal (libscical.so).
 *
 * Reconstructed from the vendor disassembly (ctor 0x19da4, createAllPushButton 0x41858,
 * the mode functions 0x41564 .. 0x2daf8, the popup menus 0x18c7c / 0x19858, the picture
 * setters 0x37f40 / 0x2e608 / 0x241d8 / 0x1abb4). Button texts, geometry and the four picture
 * tables are the vendor values (see the tables below).
 *
 * RE (approximate, marked where used):
 *  - degreeScical and gradScical: the icon literal is taken from displayDegreeIcon (the same
 *    icon per trig mode); the vendor literal for these two was not read directly.
 *  - Picture tables: per mode, the normal and the clicked picture of each button (vendor
 *    pixmap calls in the order normal loop, update loop, clicked loop).
 */
#include "nk2scical.h"

#include <qpe/qpeapplication.h>
#include <qfont.h>
#include <qpixmap.h>
#include <qpopupmenu.h>
#include <qpoint.h>
#include <qsizepolicy.h>
#include <qmultilineedit.h>

// libsciparser globals: trig mode (iCalTm) and the number-base sort (iCalSort).
#include "../libsciparser/sciparser.h"

// Button table: geometry, text (tr() when the flag is set), in member order (+0xc8 + 4*i).
struct SciBtn {
    int x, y, w, h;
    const char *text;
    int trText;
};

// RE verified 2026-12-15 (fix pass round 2c): every x/y/w/h and every label below
// matches the vendor createAllPushButton (0x41858) — 44 NMTagButton ctors in this
// order (stores +0xc8..+0x174), the 5 mode labels (4,1/15/29/43/57,30,13 + icon
// pixmaps + QSizePolicy(Fixed,Fixed)=0; hyp/mem hidden via the VIRTUAL QWidget::hide,
// vtable slot 160), the display setup and the iMode=0 at entry (0x418a0
// sw zero,376(a0)).  The two tr() calls are exactly the \xa1\xcc / "2\xa1\xcc"
// (√ / 2√) labels.
static const SciBtn sciBtns[44] = {
    {  20,  74, 30, 23, "N!", 0 },   // +0x0c8
    {  20, 102, 30, 23, "MR", 0 },   // +0x0cc
    {  20, 130, 30, 23, "MC", 0 },   // +0x0d0
    {  20, 158, 30, 23, "M-", 0 },   // +0x0d4
    {  20, 186, 30, 23, "M+", 0 },   // +0x0d8
    {  54,  74, 30, 23, "rnd", 0 },   // +0x0dc
    {  54, 102, 30, 23, "10^x", 0 },   // +0x0e0
    {  54, 130, 30, 23, "e^x", 0 },   // +0x0e4
    {  54, 158, 30, 23, "x^y", 0 },   // +0x0e8
    {  54, 186, 30, 23, "x^2", 0 },   // +0x0ec
    {  86,  74, 30, 23, "2nd", 0 },   // +0x0f0
    {  86, 102, 30, 23, "log", 0 },   // +0x0f4
    {  86, 130, 30, 23, "ln", 0 },   // +0x0f8
    {  86, 158, 30, 23, "\xa1\xcc", 1 },   // +0x0fc  (GBK √, via tr)
    {  86, 186, 30, 23, "2\xa1\xcc", 1 },   // +0x100  (GBK 2√, via tr)
    { 118,  74, 30, 23, "EE", 0 },   // +0x104
    { 118, 102, 30, 23, "Hyp", 0 },   // +0x108
    { 118, 130, 30, 23, "sin", 0 },   // +0x10c
    { 118, 158, 30, 23, "cos", 0 },   // +0x110
    { 118, 186, 30, 23, "tan", 0 },   // +0x114
    { 149,  74, 30, 23, "pi", 0 },   // +0x118
    { 149, 102, 30, 23, "7", 0 },   // +0x11c
    { 149, 130, 30, 23, "4", 0 },   // +0x120
    { 149, 158, 30, 23, "1", 0 },   // +0x124
    { 149, 186, 30, 23, "0", 0 },   // +0x128
    { 181,  74, 30, 23, "(", 0 },   // +0x12c
    { 181, 102, 30, 23, "8", 0 },   // +0x130
    { 181, 130, 30, 23, "5", 0 },   // +0x134
    { 181, 158, 30, 23, "2", 0 },   // +0x138
    { 181, 186, 30, 23, ".", 0 },   // +0x13c
    { 213,  74, 30, 23, ")", 0 },   // +0x140
    { 213, 102, 30, 23, "9", 0 },   // +0x144
    { 213, 130, 30, 23, "6", 0 },   // +0x148
    { 213, 158, 30, 23, "3", 0 },   // +0x14c
    { 213, 186, 30, 23, "+/-", 0 },   // +0x150
    { 246,  74, 30, 23, "+", 0 },   // +0x154
    { 246, 102, 30, 23, "-", 0 },   // +0x158
    { 246, 130, 30, 23, "*", 0 },   // +0x15c
    { 246, 158, 30, 23, "/", 0 },   // +0x160
    { 246, 186, 30, 23, "%", 0 },   // +0x164
    { 278,  74, 30, 23, "<-", 0 },   // +0x168
    { 278, 102, 30, 23, "AC", 0 },   // +0x16c
    { 278, 130, 30, 23, "CE", 0 },   // +0x170
    { 278, 158, 30, 51, "=", 0 },   // +0x174
};

// Picture pairs per mode (normal, clicked): index i is the button at +0xc8 + 4*i.
// RE verified 2026-12-15 (fix pass round 2c): all four tables match the vendor's
// setXxxButtonPicDisplay literals byte-for-byte (44 normals then 44 clicked per
// function — the vendor inlines qpeDir()+literal per button; we hoist the dir, a
// codegen-only difference).  The pic_oct +0x118 clicked = "pic_f_bs.png" oddity is
// IN the vendor (its oct clicked #20 literal is literally pic_f_bs.png) and is kept.
struct SciPicPair {
    const char *normal;
    const char *clk;
};

/* dec: index i is the button at this+0xc8+4*i (normal, clicked) */
static const SciPicPair pic_dec[44] = {
    { "pic_scical_ni.png", "pic_scical_nis.png" },  /* +0x0c8 */
    { "pic_scical_mr.png", "pic_scical_mrs.png" },  /* +0x0cc */
    { "pic_scical_mc.png", "pic_scical_mcs.png" },  /* +0x0d0 */
    { "pic_scical_msub.png", "pic_scical_msubs.png" },  /* +0x0d4 */
    { "pic_scical_madd.png", "pic_scical_madds.png" },  /* +0x0d8 */
    { "pic_scical_rnd.png", "pic_scical_rnds.png" },  /* +0x0dc */
    { "pic_scical_pow10x.png", "pic_scical_pow10xs.png" },  /* +0x0e0 */
    { "pic_scical_powex.png", "pic_scical_powexs.png" },  /* +0x0e4 */
    { "pic_scical_powxy.png", "pic_scical_powxys.png" },  /* +0x0e8 */
    { "pic_scical_powx2.png", "pic_scical_powx2s.png" },  /* +0x0ec */
    { "pic_scical_2nd.png", "pic_scical_2nds.png" },  /* +0x0f0 */
    { "pic_scical_log.png", "pic_scical_logs.png" },  /* +0x0f4 */
    { "pic_scical_ln.png", "pic_scical_lns.png" },  /* +0x0f8 */
    { "pic_scical_powx1y.png", "pic_scical_powx1ys.png" },  /* +0x0fc */
    { "pic_scical_powx12.png", "pic_scical_powx12s.png" },  /* +0x100 */
    { "pic_scical_ee.png", "pic_scical_ees.png" },  /* +0x104 */
    { "pic_scical_hyp.png", "pic_scical_hyps.png" },  /* +0x108 */
    { "pic_scical_sin.png", "pic_scical_sins.png" },  /* +0x10c */
    { "pic_scical_cos.png", "pic_scical_coss.png" },  /* +0x110 */
    { "pic_scical_tan.png", "pic_scical_tans.png" },  /* +0x114 */
    { "pic_scical_pi.png", "pic_scical_pis.png" },  /* +0x118 */
    { "pic_scical_7.png", "pic_scical_7s.png" },  /* +0x11c */
    { "pic_scical_4.png", "pic_scical_4s.png" },  /* +0x120 */
    { "pic_scical_1.png", "pic_scical_1s.png" },  /* +0x124 */
    { "pic_scical_0.png", "pic_scical_0s.png" },  /* +0x128 */
    { "pic_scical_leftcom.png", "pic_scical_leftcoms.png" },  /* +0x12c */
    { "pic_scical_8.png", "pic_scical_8s.png" },  /* +0x130 */
    { "pic_scical_5.png", "pic_scical_5s.png" },  /* +0x134 */
    { "pic_scical_2.png", "pic_scical_2s.png" },  /* +0x138 */
    { "pic_scical_point.png", "pic_scical_points.png" },  /* +0x13c */
    { "pic_scical_rightcom.png", "pic_scical_rightcoms.png" },  /* +0x140 */
    { "pic_scical_9.png", "pic_scical_9s.png" },  /* +0x144 */
    { "pic_scical_6.png", "pic_scical_6s.png" },  /* +0x148 */
    { "pic_scical_3.png", "pic_scical_3s.png" },  /* +0x14c */
    { "pic_scical_minus.png", "pic_scical_minuss.png" },  /* +0x150 */
    { "pic_scical_add.png", "pic_scical_adds.png" },  /* +0x154 */
    { "pic_scical_sub.png", "pic_scical_subs.png" },  /* +0x158 */
    { "pic_scical_mul.png", "pic_scical_muls.png" },  /* +0x15c */
    { "pic_scical_div.png", "pic_scical_divs.png" },  /* +0x160 */
    { "pic_scical_percent.png", "pic_scical_percents.png" },  /* +0x164 */
    { "pic_scical_del.png", "pic_scical_dels.png" },  /* +0x168 */
    { "pic_scical_ac.png", "pic_scical_acs.png" },  /* +0x16c */
    { "pic_scical_ce.png", "pic_scical_ces.png" },  /* +0x170 */
    { "pic_scical_equ.png", "pic_scical_equs.png" },  /* +0x174 */
};

/* hex: index i is the button at this+0xc8+4*i (normal, clicked) */
static const SciPicPair pic_hex[44] = {
    { "pic_scical_ni.png", "pic_scical_nis.png" },  /* +0x0c8 */
    { "pic_scical_mr.png", "pic_scical_mrs.png" },  /* +0x0cc */
    { "pic_scical_mc.png", "pic_scical_mcs.png" },  /* +0x0d0 */
    { "pic_scical_msub.png", "pic_scical_msubs.png" },  /* +0x0d4 */
    { "pic_scical_madd.png", "pic_scical_madds.png" },  /* +0x0d8 */
    { "pic_scical_rnd.png", "pic_scical_rnds.png" },  /* +0x0dc */
    { "pic_pow10x_b.png", "pic_pow10x_bs.png" },  /* +0x0e0 */
    { "pic_powex_b.png", "pic_powex_bs.png" },  /* +0x0e4 */
    { "pic_scical_powxy.png", "pic_scical_powxys.png" },  /* +0x0e8 */
    { "pic_scical_powx2.png", "pic_scical_powx2s.png" },  /* +0x0ec */
    { "pic_scical_2ndb.png", "pic_scical_2ndbs.png" },  /* +0x0f0 */
    { "pic_scical_log.png", "pic_scical_logs.png" },  /* +0x0f4 */
    { "pic_scical_ln.png", "pic_scical_lns.png" },  /* +0x0f8 */
    { "pic_scical_powx1y.png", "pic_scical_powx1ys.png" },  /* +0x0fc */
    { "pic_scical_powx12.png", "pic_scical_powx12s.png" },  /* +0x100 */
    { "pic_scical_e.png", "pic_scical_es.png" },  /* +0x104 */
    { "pic_scical_d.png", "pic_scical_ds.png" },  /* +0x108 */
    { "pic_scical_c.png", "pic_scical_cs.png" },  /* +0x10c */
    { "pic_scical_b.png", "pic_scical_bs.png" },  /* +0x110 */
    { "pic_scical_a.png", "pic_scical_as.png" },  /* +0x114 */
    { "pic_scical_f.png", "pic_scical_fs.png" },  /* +0x118 */
    { "pic_scical_7.png", "pic_scical_7s.png" },  /* +0x11c */
    { "pic_scical_4.png", "pic_scical_4s.png" },  /* +0x120 */
    { "pic_scical_1.png", "pic_scical_1s.png" },  /* +0x124 */
    { "pic_scical_0.png", "pic_scical_0s.png" },  /* +0x128 */
    { "pic_scical_leftcom.png", "pic_scical_leftcoms.png" },  /* +0x12c */
    { "pic_scical_8.png", "pic_scical_8s.png" },  /* +0x130 */
    { "pic_scical_5.png", "pic_scical_5s.png" },  /* +0x134 */
    { "pic_scical_2.png", "pic_scical_2s.png" },  /* +0x138 */
    { "pic_point_b.png", "pic_point_bs.png" },  /* +0x13c */
    { "pic_scical_rightcom.png", "pic_scical_rightcoms.png" },  /* +0x140 */
    { "pic_scical_9.png", "pic_scical_9s.png" },  /* +0x144 */
    { "pic_scical_6.png", "pic_scical_6s.png" },  /* +0x148 */
    { "pic_scical_3.png", "pic_scical_3s.png" },  /* +0x14c */
    { "pic_scical_minus.png", "pic_scical_minuss.png" },  /* +0x150 */
    { "pic_scical_add.png", "pic_scical_adds.png" },  /* +0x154 */
    { "pic_scical_sub.png", "pic_scical_subs.png" },  /* +0x158 */
    { "pic_scical_mul.png", "pic_scical_muls.png" },  /* +0x15c */
    { "pic_scical_div.png", "pic_scical_divs.png" },  /* +0x160 */
    { "pic_scical_percent.png", "pic_scical_percents.png" },  /* +0x164 */
    { "pic_scical_del.png", "pic_scical_dels.png" },  /* +0x168 */
    { "pic_scical_ac.png", "pic_scical_acs.png" },  /* +0x16c */
    { "pic_scical_ce.png", "pic_scical_ces.png" },  /* +0x170 */
    { "pic_scical_equ.png", "pic_scical_equs.png" },  /* +0x174 */
};

/* oct: index i is the button at this+0xc8+4*i (normal, clicked) */
static const SciPicPair pic_oct[44] = {
    { "pic_scical_ni.png", "pic_scical_nis.png" },  /* +0x0c8 */
    { "pic_scical_mr.png", "pic_scical_mrs.png" },  /* +0x0cc */
    { "pic_scical_mc.png", "pic_scical_mcs.png" },  /* +0x0d0 */
    { "pic_scical_msub.png", "pic_scical_msubs.png" },  /* +0x0d4 */
    { "pic_scical_madd.png", "pic_scical_madds.png" },  /* +0x0d8 */
    { "pic_scical_rnd.png", "pic_scical_rnds.png" },  /* +0x0dc */
    { "pic_pow10x_b.png", "pic_pow10x_bs.png" },  /* +0x0e0 */
    { "pic_powex_b.png", "pic_powex_bs.png" },  /* +0x0e4 */
    { "pic_scical_powxy.png", "pic_scical_powxys.png" },  /* +0x0e8 */
    { "pic_scical_powx2.png", "pic_scical_powx2s.png" },  /* +0x0ec */
    { "pic_scical_2ndb.png", "pic_scical_2ndbs.png" },  /* +0x0f0 */
    { "pic_scical_log.png", "pic_scical_logs.png" },  /* +0x0f4 */
    { "pic_scical_ln.png", "pic_scical_lns.png" },  /* +0x0f8 */
    { "pic_scical_powx1y.png", "pic_scical_powx1ys.png" },  /* +0x0fc */
    { "pic_scical_powx12.png", "pic_scical_powx12s.png" },  /* +0x100 */
    { "pic_scical_eeb.png", "pic_scical_eebs.png" },  /* +0x104 */
    { "pic_scical_hypb.png", "pic_scical_hypbs.png" },  /* +0x108 */
    { "pic_scical_sinb.png", "pic_scical_sinbs.png" },  /* +0x10c */
    { "pic_scical_cosb.png", "pic_scical_cosbs.png" },  /* +0x110 */
    { "pic_scical_tanb.png", "pic_scical_tanbs.png" },  /* +0x114 */
    { "pic_scical_pib.png", "pic_f_bs.png" },  /* +0x118 */
    { "pic_scical_7.png", "pic_scical_7s.png" },  /* +0x11c */
    { "pic_scical_4.png", "pic_scical_4s.png" },  /* +0x120 */
    { "pic_scical_1.png", "pic_scical_1s.png" },  /* +0x124 */
    { "pic_scical_0.png", "pic_scical_0s.png" },  /* +0x128 */
    { "pic_scical_leftcom.png", "pic_scical_leftcoms.png" },  /* +0x12c */
    { "pic_8_b.png", "pic_8_bs.png" },  /* +0x130 */
    { "pic_scical_5.png", "pic_scical_5s.png" },  /* +0x134 */
    { "pic_scical_2.png", "pic_scical_2s.png" },  /* +0x138 */
    { "pic_point_b.png", "pic_point_bs.png" },  /* +0x13c */
    { "pic_scical_rightcom.png", "pic_scical_rightcoms.png" },  /* +0x140 */
    { "pic_9_b.png", "pic_9_bs.png" },  /* +0x144 */
    { "pic_scical_6.png", "pic_scical_6s.png" },  /* +0x148 */
    { "pic_scical_3.png", "pic_scical_3s.png" },  /* +0x14c */
    { "pic_scical_minus.png", "pic_scical_minuss.png" },  /* +0x150 */
    { "pic_scical_add.png", "pic_scical_adds.png" },  /* +0x154 */
    { "pic_scical_sub.png", "pic_scical_subs.png" },  /* +0x158 */
    { "pic_scical_mul.png", "pic_scical_muls.png" },  /* +0x15c */
    { "pic_scical_div.png", "pic_scical_divs.png" },  /* +0x160 */
    { "pic_scical_percent.png", "pic_scical_percents.png" },  /* +0x164 */
    { "pic_scical_del.png", "pic_scical_dels.png" },  /* +0x168 */
    { "pic_scical_ac.png", "pic_scical_acs.png" },  /* +0x16c */
    { "pic_scical_ce.png", "pic_scical_ces.png" },  /* +0x170 */
    { "pic_scical_equ.png", "pic_scical_equs.png" },  /* +0x174 */
};

/* bin: index i is the button at this+0xc8+4*i (normal, clicked) */
static const SciPicPair pic_bin[44] = {
    { "pic_scical_ni.png", "pic_scical_nis.png" },  /* +0x0c8 */
    { "pic_scical_mr.png", "pic_scical_mrs.png" },  /* +0x0cc */
    { "pic_scical_mc.png", "pic_scical_mcs.png" },  /* +0x0d0 */
    { "pic_scical_msub.png", "pic_scical_msubs.png" },  /* +0x0d4 */
    { "pic_scical_madd.png", "pic_scical_madds.png" },  /* +0x0d8 */
    { "pic_scical_rnd.png", "pic_scical_rnds.png" },  /* +0x0dc */
    { "pic_pow10x_b.png", "pic_pow10x_bs.png" },  /* +0x0e0 */
    { "pic_powex_b.png", "pic_powex_bs.png" },  /* +0x0e4 */
    { "pic_scical_powxy.png", "pic_scical_powxys.png" },  /* +0x0e8 */
    { "pic_scical_powx2.png", "pic_scical_powx2s.png" },  /* +0x0ec */
    { "pic_scical_2ndb.png", "pic_scical_2ndbs.png" },  /* +0x0f0 */
    { "pic_scical_log.png", "pic_scical_logs.png" },  /* +0x0f4 */
    { "pic_scical_ln.png", "pic_scical_lns.png" },  /* +0x0f8 */
    { "pic_scical_powx1y.png", "pic_scical_powx1ys.png" },  /* +0x0fc */
    { "pic_scical_powx12.png", "pic_scical_powx12s.png" },  /* +0x100 */
    { "pic_scical_eeb.png", "pic_scical_eebs.png" },  /* +0x104 */
    { "pic_scical_hypb.png", "pic_scical_hypbs.png" },  /* +0x108 */
    { "pic_scical_sinb.png", "pic_scical_sinbs.png" },  /* +0x10c */
    { "pic_scical_cosb.png", "pic_scical_cosbs.png" },  /* +0x110 */
    { "pic_scical_tanb.png", "pic_scical_tanbs.png" },  /* +0x114 */
    { "pic_scical_pib.png", "pic_scical_pibs.png" },  /* +0x118 */
    { "pic_7_b.png", "pic_7_bs.png" },  /* +0x11c */
    { "pic_4_b.png", "pic_4_bs.png" },  /* +0x120 */
    { "pic_scical_1.png", "pic_scical_1s.png" },  /* +0x124 */
    { "pic_scical_0.png", "pic_scical_0s.png" },  /* +0x128 */
    { "pic_scical_leftcom.png", "pic_scical_leftcoms.png" },  /* +0x12c */
    { "pic_8_b.png", "pic_8_bs.png" },  /* +0x130 */
    { "pic_5_b.png", "pic_5_bs.png" },  /* +0x134 */
    { "pic_2_b.png", "pic_2_bs.png" },  /* +0x138 */
    { "pic_point_b.png", "pic_point_bs.png" },  /* +0x13c */
    { "pic_scical_rightcom.png", "pic_scical_rightcoms.png" },  /* +0x140 */
    { "pic_9_b.png", "pic_9_bs.png" },  /* +0x144 */
    { "pic_6_b.png", "pic_6_bs.png" },  /* +0x148 */
    { "pic_3_b.png", "pic_3_bs.png" },  /* +0x14c */
    { "pic_scical_minus.png", "pic_scical_minuss.png" },  /* +0x150 */
    { "pic_scical_add.png", "pic_scical_adds.png" },  /* +0x154 */
    { "pic_scical_sub.png", "pic_scical_subs.png" },  /* +0x158 */
    { "pic_scical_mul.png", "pic_scical_muls.png" },  /* +0x15c */
    { "pic_scical_div.png", "pic_scical_divs.png" },  /* +0x160 */
    { "pic_scical_percent.png", "pic_scical_percents.png" },  /* +0x164 */
    { "pic_scical_del.png", "pic_scical_dels.png" },  /* +0x168 */
    { "pic_scical_ac.png", "pic_scical_acs.png" },  /* +0x16c */
    { "pic_scical_ce.png", "pic_scical_ces.png" },  /* +0x170 */
    { "pic_scical_equ.png", "pic_scical_equs.png" },  /* +0x174 */
};

static QString sciPicDir()
{
    return QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/";
}

static void applyPicTable( NMTagButton **btn, const SciPicPair *t )
{
    QString dir = sciPicDir();
    for ( int i = 0; i < 44; i++ )
        btn[i]->setPixmapData( QPixmap( dir + t[i].normal, 0, QPixmap::Auto ) );
    for ( int i = 0; i < 44; i++ )
        btn[i]->update();
    for ( int i = 0; i < 44; i++ )
        btn[i]->setClkPixmapData( QPixmap( dir + t[i].clk, 0, QPixmap::Auto ) );
}

// Menu item texts (GBK, as the vendor).
static const char kMenuBin[] = "\xb6\xfe \xbd\xf8 \xd6\xc6";      // binary
static const char kMenuOct[] = "\xb0\xcb \xbd\xf8 \xd6\xc6";      // octal
static const char kMenuDec[] = "\xca\xae \xbd\xf8 \xd6\xc6";      // decimal
static const char kMenuHex[] = "\xca\xae\xc1\xf9\xbd\xf8\xd6\xc6"; // hexadecimal
static const char kMenuDeg[] = "\xbd\xc7\xb6\xc8";                // angle (degree)
static const char kMenuRad[] = "\xbb\xa1\xb6\xc8";                // radian
static const char kMenuGrad[] = "\xcc\xdd\xb6\xc8";               // gradian

NK2Scical::NK2Scical( QWidget *parent, const char *name, WFlags f, bool hasTaskBar )
    : NMQWidget( parent, name, f, hasTaskBar )
{
    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/SCICAL_DECBACKGROUND_PIC.png", 0, QPixmap::Auto ) );
    connect( this, SIGNAL( singalCreatePushButton() ), this, SLOT( createAllPushButton() ) );
    singalCreatePushButton();
}

NK2Scical::~NK2Scical()
{
    /* Audit 2026-12-15 F3: the vendor dtor (0x18b14/0x18b8c/0x18bec) calls
     * wm_delete_process() after the vptr init and before ~NMQWidget, freeing
     * the display/temp buffers (pCalDspBuf/pCalBufTmp) that
     * scical_wm_create_without_clrMr mallocs on each create. Without it those
     * buffers leak on every page switch. */
    wm_delete_process();
}

// Creates the mode labels, the display and the 44 keys, then the decimal picture set.
void NK2Scical::createAllPushButton()
{
    iMode = 0;
    QString dir = sciPicDir();

    lblDec = new QLabel( QString( "dec" ), this, 0, 0 );
    lblDec->setGeometry( 4, 1, 30, 13 );
    lblDec->setPixmap( QPixmap( dir + "pic_scical_decicon.png", 0, QPixmap::Auto ) );
    lblDec->setSizePolicy( QSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed ) );

    lblDeg = new QLabel( QString( "deg" ), this, 0, 0 );
    lblDeg->setGeometry( 4, 15, 30, 13 );
    lblDeg->setPixmap( QPixmap( dir + "pic_scical_degicon.png", 0, QPixmap::Auto ) );
    lblDeg->setSizePolicy( QSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed ) );

    lbl2nd = new QLabel( QString( "2nd" ), this, 0, 0 );
    lbl2nd->setGeometry( 4, 29, 30, 13 );
    lbl2nd->setPixmap( QPixmap( dir + "pic_scical_2ndicon.png", 0, QPixmap::Auto ) );
    lbl2nd->setSizePolicy( QSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed ) );

    lblHyp = new QLabel( QString( "hyp" ), this, 0, 0 );
    lblHyp->setGeometry( 4, 43, 30, 13 );
    lblHyp->setPixmap( QPixmap( dir + "pic_scical_hypicon.png", 0, QPixmap::Auto ) );
    lblHyp->setSizePolicy( QSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed ) );
    lblHyp->hide();

    lblMem = new QLabel( QString( "mem" ), this, 0, 0 );
    lblMem->setGeometry( 4, 57, 30, 13 );
    lblMem->setPixmap( QPixmap( dir + "pic_scical_memicon.png", 0, QPixmap::Auto ) );
    lblMem->setSizePolicy( QSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed ) );
    lblMem->hide();

    // Display: multi-line edit, read-only, word wrap (vendor values).
    display = new NK2MultiLineEdit( this, 0 );
    display->setGeometry( 42, 4, 268, 62 );
    display->setFocus();
    display->setFrameStyle( 0 );
    display->setMaxLength( 1024 );
    display->setWordWrap( (QMultiLineEdit::WordWrap)1 );
    display->setWrapPolicy( (QMultiLineEdit::WrapPolicy)1 );
    display->setFont( QFont( QString( "Helvetica" ), 18, 75, FALSE ) );
    display->setEdited( FALSE );
    display->setMaxLineLength( 35 );
    display->setWordWrap( (QMultiLineEdit::WordWrap)1 );
    display->setReadOnly( TRUE );

    // The 44 keys, in member order.
    for ( int i = 0; i < 44; i++ ) {
        const SciBtn &b = sciBtns[i];
        QString text = b.trText ? tr( b.text ) : QString( b.text );
        btn[i] = new NMTagButton( text, this, 0 );
        btn[i]->setGeometry( b.x, b.y, b.w, b.h );
    }

    setDecButtonPicDisplay();
    scical_wm_create_init();
    iCalTm = 0;
    scical_set_TrigMode();
}

// Enable/disable groups (vendor button sets, by member offset).
void NK2Scical::hexOctEnableBtn()
{
    btn[26]->setEnabled( TRUE );  // +0x130
    btn[31]->setEnabled( TRUE );  // +0x144
    btn[19]->setEnabled( TRUE );  // +0x114
    btn[18]->setEnabled( TRUE );  // +0x110
    btn[17]->setEnabled( TRUE );  // +0x10c
    btn[16]->setEnabled( TRUE );  // +0x108
    btn[15]->setEnabled( TRUE );  // +0x104
    btn[20]->setEnabled( TRUE );  // +0x118
}

void NK2Scical::octBinEnableBtn()
{
    btn[28]->setEnabled( TRUE );  // +0x138
    btn[33]->setEnabled( TRUE );  // +0x14c
    btn[22]->setEnabled( TRUE );  // +0x120
    btn[27]->setEnabled( TRUE );  // +0x134
    btn[32]->setEnabled( TRUE );  // +0x148
    btn[21]->setEnabled( TRUE );  // +0x11c
}

void NK2Scical::hexOctDisableBtn()
{
    btn[26]->setDisabled( TRUE );
    btn[31]->setDisabled( TRUE );
    btn[19]->setDisabled( TRUE );
    btn[18]->setDisabled( TRUE );
    btn[17]->setDisabled( TRUE );
    btn[16]->setDisabled( TRUE );
    btn[15]->setDisabled( TRUE );
    btn[20]->setDisabled( TRUE );
}

void NK2Scical::octBinDisableBtn()
{
    btn[28]->setDisabled( TRUE );
    btn[33]->setDisabled( TRUE );
    btn[22]->setDisabled( TRUE );
    btn[27]->setDisabled( TRUE );
    btn[32]->setDisabled( TRUE );
    btn[21]->setDisabled( TRUE );
}

// Hex letters (A..F) and the decimal function names share the same six keys.
void NK2Scical::decHexEnableBtn()
{
    btn[6]->setEnabled( TRUE );   // +0xe0
    btn[7]->setEnabled( TRUE );   // +0xe4
    btn[29]->setEnabled( TRUE );  // +0x13c
    btn[10]->setEnabled( TRUE );  // +0xf0
    btn[15]->setText( QString( "EE" ) );
    btn[16]->setText( QString( "Hyp" ) );
    btn[17]->setText( QString( "sin" ) );
    btn[18]->setText( QString( "cos" ) );
    btn[19]->setText( QString( "tan" ) );
    btn[20]->setText( QString( "n" ) );
}

void NK2Scical::decHexDisableBtn()
{
    btn[6]->setDisabled( TRUE );
    btn[7]->setDisabled( TRUE );
    btn[29]->setDisabled( TRUE );
    btn[10]->setDisabled( TRUE );
    btn[15]->setText( QString( "E" ) );
    btn[16]->setText( QString( "D" ) );
    btn[17]->setText( QString( "C" ) );
    btn[18]->setText( QString( "B" ) );
    btn[19]->setText( QString( "A" ) );
    btn[20]->setText( QString( "F" ) );
}

// Number-base modes. iMode: 0 decimal, 1 hex, 2 binary, 3 octal.
void NK2Scical::decimalScical()
{
    if ( iMode == 3 ) {
        hexOctEnableBtn();
        decHexEnableBtn();
    } else if ( iMode == 1 ) {
        decHexEnableBtn();
    } else if ( iMode == 2 ) {
        octBinEnableBtn();
        hexOctEnableBtn();
        decHexEnableBtn();
    }
    iMode = 0;
    lblDec->setPixmap( QPixmap( sciPicDir() + "pic_scical_decicon.png", 0, QPixmap::Auto ) );
    lblDec->show();
    lblDeg->show();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM( 1 );
    setDecButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

void NK2Scical::hexScical()
{
    if ( iMode != 3 ) {
        if ( iMode == 0 ) {
            decHexDisableBtn();
        } else if ( iMode == 2 ) {
            octBinEnableBtn();
            hexOctEnableBtn();
        } else if ( iMode == 3 ) {
            hexOctEnableBtn();
        }
    } else {
        hexOctEnableBtn();
    }
    iMode = 1;
    lblDec->setPixmap( QPixmap( sciPicDir() + "pic_scical_hexicon.png", 0, QPixmap::Auto ) );
    scical_key_process_program( 0x58 );
    lblDec->show();
    lblDeg->hide();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM( 0 );
    setHexButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

void NK2Scical::binaryScical()
{
    if ( iMode != 3 ) {
        if ( iMode == 1 ) {
            hexOctDisableBtn();
            octBinDisableBtn();
        } else if ( iMode == 0 ) {
            decHexDisableBtn();
            hexOctDisableBtn();
            octBinDisableBtn();
        }
    } else {
        octBinDisableBtn();
    }
    iMode = 2;
    lblDec->setPixmap( QPixmap( sciPicDir() + "pic_scical_binicon.png", 0, QPixmap::Auto ) );
    lblDec->show();
    lblDeg->hide();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM( 3 );
    setBinButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

void NK2Scical::octavoScical()
{
    if ( iMode != 3 ) {
        if ( iMode == 2 ) {
            octBinEnableBtn();
        } else {
            if ( iMode == 0 )
                decHexDisableBtn();
            hexOctDisableBtn();
        }
    }
    iMode = 3;
    lblDec->setPixmap( QPixmap( sciPicDir() + "pic_scical_octicon.png", 0, QPixmap::Auto ) );
    lblDec->show();
    lblDeg->hide();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM( 2 );
    setOctButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

// Angle modes: the trig mode iCalTm (0 degree, 1 radian, 2 gradian) and its icon.
void NK2Scical::degreeScical()
{
    iCalTm = 0;
    lblDeg->setPixmap( QPixmap( sciPicDir() + "pic_scical_degicon.png", 0, QPixmap::Auto ) );
    scical_set_TrigMode();
}

void NK2Scical::radianScical()
{
    iCalTm = 1;
    lblDeg->setPixmap( QPixmap( sciPicDir() + "pic_scical_radicon.png", 0, QPixmap::Auto ) );
    scical_set_TrigMode();
}

void NK2Scical::gradScical()
{
    iCalTm = 2;
    lblDeg->setPixmap( QPixmap( sciPicDir() + "pic_scical_gradicon.png", 0, QPixmap::Auto ) );
    scical_set_TrigMode();
}

// Icon of the trig mode in the angle label (0 degree, 1 radian, 2 gradian, 3 hidden).
void NK2Scical::displayDegreeIcon()
{
    if ( iCalTm == 1 ) {
        lblDeg->setPixmap( QPixmap( sciPicDir() + "pic_scical_radicon.png", 0, QPixmap::Auto ) );
        lblDeg->show();
    } else if ( iCalTm == 0 ) {
        lblDeg->setPixmap( QPixmap( sciPicDir() + "pic_scical_degicon.png", 0, QPixmap::Auto ) );
        lblDeg->show();
    } else if ( iCalTm == 2 ) {
        lblDeg->setPixmap( QPixmap( sciPicDir() + "pic_scical_gradicon.png", 0, QPixmap::Auto ) );
        lblDeg->show();
    } else if ( iCalTm == 3 ) {
        lblDeg->hide();
    }
}

// Menu item of the number base for the sort iCalSort (vendor mapping).
void NK2Scical::setjinzhiPopMenuItemno()
{
    switch ( iCalSort ) {
    case 1: iJinziItemNo = 2; break;
    case 0: iJinziItemNo = 3; break;
    case 2: iJinziItemNo = 1; break;
    case 3: iJinziItemNo = 0; break;
    default: break;
    }
}

// Menu item of the angle for the trig mode iCalTm (3 maps to 0, as the vendor).
void NK2Scical::setDegreePopMenuItemno()
{
    switch ( iCalTm ) {
    case 0: iDegreeItemNo = 0; break;
    case 1: iDegreeItemNo = 1; break;
    case 2: iDegreeItemNo = 2; break;
    case 3: iDegreeItemNo = 0; break;
    default: break;
    }
}

// Number-base icon in the mode label (0 hex, 1 decimal, 2 octal, 3 binary by iCalSort).
void NK2Scical::displayJinziIcon()
{
    switch ( iCalSort ) {
    case 1:
        lblDec->setPixmap( QPixmap( sciPicDir() + "pic_scical_decicon.png", 0, QPixmap::Auto ) );
        iJinziItemNo = 2;
        setDegreePopMenuItemno();
        break;
    case 0:
        lblDec->setPixmap( QPixmap( sciPicDir() + "pic_scical_hexicon.png", 0, QPixmap::Auto ) );
        iJinziItemNo = 3;
        setDegreePopMenuItemno();
        break;
    case 2:
        lblDec->setPixmap( QPixmap( sciPicDir() + "pic_scical_octicon.png", 0, QPixmap::Auto ) );
        iJinziItemNo = 1;
        setDegreePopMenuItemno();
        break;
    case 3:
        lblDec->setPixmap( QPixmap( sciPicDir() + "pic_scical_binicon.png", 0, QPixmap::Auto ) );
        iJinziItemNo = 0;
        setDegreePopMenuItemno();
        break;
    default:
        break;
    }
}

// Number-base menu: four modes, the current one checked; the selection sets iJinziItemNo.
void NK2Scical::jinzhiPopupMenu()
{
    QPopupMenu *menu = new QPopupMenu( this, 0 );
    setjinzhiPopMenuItemno();
    menu->insertItem( tr( kMenuBin ), this, "1binaryScical()", 0, 0 );
    menu->insertItem( tr( kMenuOct ), this, "1octavoScical()", 0, 1 );
    menu->insertItem( tr( kMenuDec ), this, "1decimalScical()", 0, 2 );
    menu->insertItem( tr( kMenuHex ), this, "1hexScical()", 0, 3 );
    menu->setCheckable( TRUE );
    menu->setItemChecked( iJinziItemNo, TRUE );
    menu->setActiveItem( iJinziItemNo );
    connect( menu, SIGNAL( activated(int) ), this, SLOT( setMenuJinziItemChecked(int) ) );
    QPoint pos = mapToGlobal( QPoint( 200, 0 ) );
    menu->popup( pos, 0 );
    menu->setFocus();
    menu->exec();
    delete menu;
}

// Angle menu: degree, radian, gradian; the current one checked.
void NK2Scical::anglePopupMenu()
{
    setDegreePopMenuItemno();
    // RE vendor 0x197ec (decoded, libscical fix pass round 2): the angle menu
    // exists only in decimal mode -- iMode (+0x178) is read right after
    // setDegreePopMenuItemno() and a non-zero mode returns before the menu is
    // built (0x19824 lw/0x1982c beqz -> epilogue).  The old code had no guard.
    if ( iMode != 0 )
        return;
    QPopupMenu *menu = new QPopupMenu( this, 0 );
    menu->insertItem( tr( kMenuDeg ), this, "1degreeScical()", 0, 0 );
    menu->insertItem( tr( kMenuRad ), this, "1radianScical()", 0, 1 );
    menu->insertItem( tr( kMenuGrad ), this, "1gradScical()", 0, 2 );
    menu->setCheckable( TRUE );
    menu->setItemChecked( iDegreeItemNo, TRUE );
    menu->setActiveItem( iDegreeItemNo );
    connect( menu, SIGNAL( activated(int) ), this, SLOT( setMenuJiaoDuItemChecked(int) ) );
    QPoint pos = mapToGlobal( QPoint( 200, 0 ) );
    menu->popup( pos, 0 );
    // RE vendor 0x19ae4-0x19afc: popup goes STRAIGHT to exec -- there is no
    // setFocus() (vtable slot 136) in the vendor; the old call was ours (the
    // audit's "one extra virtual call").
    menu->exec();
    delete menu;
}

void NK2Scical::setMenuJinziItemChecked( int item )
{
    iJinziItemNo = item;
}

void NK2Scical::setMenuJiaoDuItemChecked( int item )
{
    iDegreeItemNo = item;
}

// Picture sets of the four modes (one table per mode, as the vendor functions).
void NK2Scical::setDecButtonPicDisplay()
{
    applyPicTable( btn, pic_dec );
}

void NK2Scical::setHexButtonPicDisplay()
{
    applyPicTable( btn, pic_hex );
}

void NK2Scical::setOctButtonPicDisplay()
{
    applyPicTable( btn, pic_oct );
}

void NK2Scical::setBinButtonPicDisplay()
{
    applyPicTable( btn, pic_bin );
}

#include "nk2scical.moc"
