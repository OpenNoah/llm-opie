/* vlecanvasview.cpp — VLECanvasView (the electrical-lab canvas) — round
 * 8fB (§38el, 2026-12-17). See vlecanvasview.h for the class map, the
 * layout, the decoded methods and the stub blueprints. The eight decoded
 * methods: C1, D1, run, stop, paintEvent, setBackgroundColor, stepRepaint,
 * adjustObject (+ the moc surface). initGlobalVar/initUI/redraw/setKey/
 * doing/newProject/procLongPress/procObjectAttribute/loadOriginalImage/
 * toCreateObject/mouse×3 = stubs (the following rounds). */

#include "vlallbl.h"
#include "vlecanvasview.h"
#include "vledraw.h"
#include <qpixmap.h>
#include <qtimer.h>
#include <qpaintdevice.h>   /* bitBlt */
#include <qpaintevent.h>
#include <qmouseevent.h>
#include <qstringlist.h>  /* QStringList (saveToFile/openFromFile's lists) */
#include <qimage.h>       /* QImage (the blob load/save) */
#include <qpopupmenu.h>   /* QPopupMenu (procLongPress's long-press menu — 8fp) */
#include "vlpainter.h"    /* VLPainter : QPainter (do_found_lian1's wire) */
#include <qpen.h>         /* QPen (the wire pen) */
#include "nk2messagebox.h" /* NK2MessageBox::warning (createQuXian's full path) */
#include "vleprogramwnd.h"  /* VLEProgramWnd::error (doing) */
#include "vleheihezi.h"      /* toCreateHeiHeZi */
#include "vleinputpassword.h" /* openHeiHeZi */
#include "vlecellset.h"      /* procObjectAttribute's dialogs */
#include "vledianzu.h"
#include "vleyibiao.h"
#include "vleoutwin.h"
#include "vlebaoxiansi.h"
#include "vlejidianqi.h"
#include "vlexianquancitie.h"
#include "vleqiegecilixian.h"
#include "vlefadianji.h"
#include "vlenoteedit.h"
#include "vlebulbchoice.h"     /* createDengPao */
#include "vleyibiaopan.h"      /* the meter create* */
#include "vlnmfilebrowser.h"   /* createTuPian */
#include <string.h>   /* memset (initGlobalVar) */
#include <stdio.h>    /* fopen/fread/fwrite/fclose/fseek/ftell/remove */
#include <stdlib.h>   /* malloc/free */
#include <math.h>     /* sqrt (find_obj_to_move's phase-2 collinearity — 8gW) */
#include <time.h>     /* clock (update_t) */

/* free_all_data — @0x58D420 (284 B) — the vendor's free function (the
 * canvas data model cleanup — D1 + newProject call it). The 8fh REAL
 * implementation lives in the post-globals block (it reads
 * fun_graph_map/bmp_fact_two_obj/pic); the stub name-matches
 * (_Z13free_all_datav — the 13-char name + void ✓). */

/* new_all_data — @0x5912D4 (2976 B): REAL since 2026-12-18 (defined
 * after fact_dcjdq; np1501 notes 16 §48). The old 8fy blueprint that
 * stood here had five errors, all corrected in the code:
 * - the hdbzq +156 zero is unconditional (beqz delay slot);
 * - the 3_15vbiao/06_3abiao "float quads" are the doubles 990.0/4000.0
 *   and 0.025/-0.000189…; fun_graph +0/+8 are the double 0.00856…;
 * - fun_graph: `if (flag68 == 1) fun_graph_map[i] = 0` is live (the
 *   taken path's delay slot); +40 = 0x00FF0000; +148+4k also gets
 *   tr("无变量");
 * - the note "L2 dance" is QStringList::clear() inlined;
 * - the "dead cluster" @0x591E74/0x592128/0x592148 is this vendor TU's
 *   static init/fini (0x592148 is in .ctors) for its file-scope
 *   s_nk2PicDir = $OPIEDIR + "/pics/np1000/nk2pub/" — the same static
 *   our dialog TUs define. */
void new_all_data();   /* defined after fact_dcjdq (below) */

/* auto_make_dotxy — @0x5C5998 (348 B) — the vendor's free function (the
 * dot/point xy symmetry generator — toCreateObject's doing-path +
 * turnObject's paths + newProject's tail + procLongPress's ID 3 +
 * setKey's -1 path call it). The 8fg REAL implementation lives in the
 * post-globals block (it reads fact_two_obj); the stub name-matches
 * (_Z15auto_make_dotxyv — the 15-char name + void ✓). */

/* make_fact_two_obj_pic — the 8fr CORRECTION: the mangled name
 * _Z21make_fact_two_obj_pici = the 21-char name "make_fact_two_obj_pic"
 * + the int PARAM "i" (the 8fe c++filt rule — the old "VOID(void) /
 * dead-setup" reading was the same misparse). The REAL implementation
 * lives in the post-globals block (it reads fact_two_obj/
 * bmp_fact_two_obj/show_sign). */

/* ================= THE GOT-SLOT RESOLUTION KEY (8gBC §38ka) ==========
 * THE DISCOVERY (the custom-ABI key that unlocks EVERY .got slot): every
 * vendor .got slot resolves to a function through the stub chain
 *     .got[slot]  ->  a .MIPS.stubs entry (0x5C8730-0x5CB2C0)
 *                  ->  the stub's 4th instr `li t8,SELECTOR`
 *                  ->  .dynsym[SELECTOR]  =  THE SYMBOL.
 * THE SELECTOR *IS* THE .dynsym INDEX (verified across the board:
 * sel 708 = QImage::QImage(), sel 534 = QString::number(int,int), sel
 * 2535 = QString::number(double,char,int), sel 614 = QString::toFloat,
 * sel 145 = QString::arg, sel 1303 = QImage::~QImage(), ...). The stub
 * itself is `lw t9,[gp-32752]; move t7,ra; jalr t9; li t8,sel` — GOT0
 * ([gp-32752]) is the run-time dispatcher (0 in the file), sel picks the
 * function. TWO SLOT KINDS: (1) STUB-DISPATCH (the .got target is in
 * 0x5C8730-0x5CB2C0) = an IMPORTED function (.dynsym UND); (2) DIRECT
 * POINTER (the target is elsewhere — e.g. [gp-25492] = 0x55A340) = an
 * INTERNAL binary function (resolve the address -> the symtab).
 * THE IMAGE-ROTATION SLOTS (8gBC — all QImage): [gp-29568] =
 * QImage::QImage(); [gp-28840] = QImage::copy(); [gp-30180] =
 * QImage::operator=(QImage const&); [gp-27188] = QImage::~QImage();
 * [gp-27152] = QImage::setAlphaBuffer(bool); [gp-20276] =
 * QImage::warningIndexRange(char const*, int); [gp-30920] =
 * _Unwind_Resume; [gp-26176] = QImage::create(int,int,int,int,Endian).
 * DATA SLOTS: [gp-23524] = bmp_fact_two_obj (0x6485C0); [gp-32736] = the
 * de pool (0x5D0000). This key retires the "unresolved .got slot" blocker
 * class for good. */

extern int bmp_fact_two_obj[];   /* @0x6485C0 — the 200-QImage* array; the
                                  * globals-block definition (int[200]) is
                                  * BELOW — the image-turn functions (which
                                  * predate the globals block) need it here
                                  * (the array decays to int* for the
                                  * subscript — the incomplete type is OK). */

/* makeFactImageTurn_90 — @0x5905B8 (632 B — DECODED + TRANSCRIBED 8gBD —
 * the 8gBC GOT-key resolved every slot: [gp−29568]=QImage::QImage(),
 * [gp−28840]=QImage::copy(), [gp−30180]=QImage::operator=, [gp−27188]=
 * QImage::~QImage(), [gp−26176]=QImage::create(), [gp−27152]=QImage::
 * setAlphaBuffer(), [gp−20276]=QImage::warningIndexRange(), [gp−30920]=
 * _Unwind_Resume). THE MACHINE:
 * 1. q1 = bmp_fact_two_obj[i]->copy() — the deep snapshot (the copy +
 *    operator= + ~QImage = the compiler's QImage q1 = X.copy() temp).
 * 2. THE GUARD: if (q1.width() <= 0) skip to 4 (the empty image —
 *    loadFactImage is a STUB so the images are empty → the guard fires).
 * 3. dst->create(q1.height(), q1.width(), 32, 0, IgnoreEndian) — the
 *    SWAPPED-DIMENSION recreate (a1=q1.h=width, a2=q1.w=height, a3=32=
 *    depth, numColors=0, bitOrder=IgnoreEndian=0) + THE TRANSPOSE: for
 *    s2 in [0,q1.width()): for a1 in [0,q1.height()):
 *    dst->scanLine(s2)[a1] = q1.scanLine(a1)[s2] (the 4-byte pixels —
 *    dst(r,c) = q1(c,r)).
 * 4. dst->setAlphaBuffer(true).
 * THE scanLine bounds-check (warningIndexRange) + the exception cleanup
 * (_Unwind_Resume) = Qt-internal (scanLine calls warningIndexRange itself
 * — qimage.h:371). */
void makeFactImageTurn_90(int i)
{
    QImage* dst = (QImage*)bmp_fact_two_obj[i];
    QImage q1 = dst->copy();
    if (q1.width() > 0) {
        dst->create(q1.height(), q1.width(), 32, 0, QImage::IgnoreEndian);
        for (int s2 = 0; s2 < q1.width(); s2++) {
            uint* dst_row = (uint*)dst->scanLine(s2);
            for (int a1 = 0; a1 < q1.height(); a1++) {
                const uint* q1_row = (const uint*)q1.scanLine(a1);
                dst_row[a1] = q1_row[s2];
            }
        }
    }
    dst->setAlphaBuffer(true);
}

/* makeFactImageTurn_180 — @0x59031C (668 B — DECODED + TRANSCRIBED 8gBD).
 * THE MACHINE:
 * 1. q1 = bmp_fact_two_obj[i]->copy() — the deep snapshot.
 * 2. THE GUARD: if (dst->data->h <= 0) skip to 4 (the empty image).
 * 3. THE VERTICAL FLIP (IN-PLACE — NO create, unlike turn_90): for r in
 *    [0, q1.height()): dst->scanLine(h-1-r)[c] = q1.scanLine(r)[c] for c
 *    in [0, q1.width()) (the 4-byte pixels — src(h-1-r,c) = q1(r,c) — THE
 *    ROW REVERSAL, the columns KEPT — the vertical flip that IS the
 *    vendor's "180").
 * 4. dst->setAlphaBuffer(true).
 * NO create (the flip is in-place) — the 4-byte pixels assume the 32-depth
 * a prior turn_90 set (the turnObject PATH-A triple is 90+180+90 —
 * makeFactImageTurn @0x590A2C, the 8fr REAL). */
void makeFactImageTurn_180(int i)
{
    QImage* dst = (QImage*)bmp_fact_two_obj[i];
    QImage q1 = dst->copy();
    if (q1.height() > 0) {
        int h = q1.height();
        int w = q1.width();
        for (int r = 0; r < h; r++) {
            uint* dst_row = (uint*)dst->scanLine(h - 1 - r);
            const uint* q1_row = (const uint*)q1.scanLine(r);
            for (int c = 0; c < w; c++)
                dst_row[c] = q1_row[c];
        }
    }
    dst->setAlphaBuffer(true);
}

/* dingyibl — @0x5927EC (91592 B): REAL since 2026-12-18, in vlcal.cpp
 * (the vendor's interpreter TU). The callers ignore its result. */
void dingyibl(int i, int type);   /* vlcal.cpp */

/* ================= THE DATA-MODEL GLOBALS (8fC §38em) ================
 * The vendor's named .bss globals (GLOBAL OBJECTs in the symtab — the
 * declarations below name-match them). The control block @0x7656E0..: */
int now_file;        /* @0x7656E0 (4 B) */
int show_sign;       /* @0x7656E4 (4 B) */
int creat_key;       /* @0x7656E8 (4 B) — the createObject/setKey key (the
                        vendor's typo "creat" — KEPT (the symbol name)) */
int adjust_key;      /* @0x7656EC (4 B) */
int jie_dot_no;      /* @0x7656F0 (4 B) — do_found_lian2's counter */
int just_obj_no;     /* @0x7656F4 (4 B) — the dianxian[] index */
int heihezi[700];    /* @0x7656F8 (2800 B = 100 × 28) — the black-box object
                        array: {flag@0, x@4, y@8, w@12, h@16, QString name@24}
                        per object (findHeiHeZi's hit test; openHeiHeZi's
                        name check — 8fD) */
int fact_two_obj[15600];  /* @0x7677C8 (62400 B = 200 × 312) — the two-object
                             fact array (repairObject/turnObject's — the
                             per-entry fields: state@8, ?@16 — the model round) */
int fact_hdbzq[2800];     /* @0x779A68 (11200 B = 50 × 224) — the 滑动变阻器
                             (slide rheostat) object array — createBianZhuQi's
                             claim array (8fa; ALSO one of judge_name's six
                             scan arrays — the decl lives HERE (not in the
                             judge_name block) so the create-family above
                             it can use it): flag@+12, +4/+8 = raw584/588,
                             name@+0, jd fields @+80..156, floats @+24..44;
                             deleteObject/saveDataList read the same layout
                             (224*just_obj_no indexing, +96/+124/+128/+156,
                             the +12 flag clear) */
int fact_3_15vbiao[7200]; /* @0x7EDAA8 (28800 B = 200 × 144) — the 伏特表
                             (voltmeter) object array — createPuTongFuTeBiao's
                             claim array (8fg; ALSO one of judge_name's six
                             scan arrays — moved HERE in 8fg so the
                             create-family + initPuTongFuTeBiaoJieXianZhu can
                             use it): flag@+32, +4/+8 = raw584/588, name@+0,
                             jd fields @+40..124, +36 = 4 (the success path) */
int fact_06_3abiao[7200]; /* @0x7F4B28 (28800 B = 200 × 144) — the sibling
                             144-B array (the 0.6-3A 表 family — createPuTongAnPeiBiao's
                             claim target per the vendor @0x550060 — NOT a
                             skeleton method yet; ALSO a judge_name scan array
                             — moved HERE in 8fg for symmetry) */
int fact_ddszkg[1300];    /* @0x776B88 (5200 B = 50 × 104) — the 电磁继电器-family
                             104-B array (a judge_name scan array — MOVED UP in
                             8fp so procLongPress's ID 5/6/7 cases can use it:
                             +20 = the state field (1/2/0); haveAdjustedObject's
                             == 71 case reads +4/+8) */
int dianxian[106016];     /* @0x77C628 (424064 B — the stride-848 wire array —
                             the §38eg HLS blueprint's; do_found_lian2's
                             marker fields: +4, +820, +824 = the counter) */
int dianxian_lian1;       /* @0x648378 (4 B) — zeroed by do_found_lian2 +
                             newProject's tail + openFromFile */
int dianzu[10000];        /* the vendor symbol name (was anon40000, 2026-12-18) @0x7E3E68 (40000 B = 500 × 80) — the JIE-action
                             ( Junction? ) array — found_first_jie's +
                             make_dlk_link's (the 8gM): +0 = the active
                             flag/terminator, +4 = the VISITED flag
                             (make_dlk_link's inner clear resets it;
                             found_first_jie checks == 1 → early exit +
                             sets it to 1), +24 = the endpoint value
                             (the wire's end1/end2 source) */
int pic[800];             /* @0x648934 (3200 B) — the PICTURE entry array:
                             200 × 16-B entries {A@0 (12 B — the QImage-like
                             image), B@12 (4 B — the ptr — NULL-checked)} —
                             saveToFile's loop (entries @pic+12..pic+3196,
                             the end = pic+3212) */
int zhu_shi_s[1400];     /* @0x7661E8 (5600 B = 100 × 56) — the NOTE
                             array (vleNoteEdit::createData's — the 8gW
                             find_obj_to_move phase 3 + new_all_data's
                             L2 note-list): flag@+0, x1@+4, y1@+8,
                             w@+12, h@+16, the list header@+48, byte@+52 */
extern int fact_dcjdq[];   /* the 8fL definition below — the fwd for
                              find_obj_to_move's phase 8 (8gW) */
int first_do;             /* @0x648354 (4 B) — openFromFile sets 1 */
/* The obj/ path globals (the 8fz initUI decode — the two .bss QStrings): */
extern QString PICS_PATH;   /* vlfile.cpp @0x648498 — the vendor's single
                             global. Ours had a SECOND, never-written
                             QString here (PICS_PATH) for the same
                             address, so bitmap_path was just "obj/"
                             (2026-12-18). Readers: initUI (below),
                             vleXiangLabel::vlDrawBianZuXiang, vleYiBiao::C1,
                             vleYiBiaoPan::choiceType. */
QString bitmap_path;           /* .bss @0x6483B0 (4 B — PICS_PATH + "obj/"
                             (initUI step 3); loadOriginalImage's object-dir
                             prefix — the 0x5549EC+ region reads it) */
/* The wire/move global pair-set (the 8fG names — the neighbors:
 * ddszkg_station @0x64835C, d_x @0x648370, d_y @0x648374, moving
 * @0x64837C — the move family declares the rest): */
int ddszkg_station;       /* @0x64835C (4 B) — the ddszkg (单刀三掷?)
                             station position — find_obj_to_move's phase-
                             9 hit sets it (y < oy−10 → 0; x < ox → 1;
                             else → 2 — the 8gW); haveAdjustedObject's
                             G3 reads it */
int dot_x;                /* @0x648360 (4 B) — the wire's first point */
int dot_y;                /* @0x648364 (4 B) */
int old_x;                /* @0x648368 (4 B) — the previous point */
int old_y;                /* @0x64836C (4 B) */
int d_x;                  /* @0x648370 (4 B) — the drag delta x (haveAdjustedObject's G1: the case paths store raw584 - d_x; the move family shares it) */
int d_y;                  /* @0x648374 (4 B) — the drag delta y (G2 — raw588 - d_y) */
int moving;               /* @0x64837C (4 B) — the move-family flag (haveAdjustedObject CLEARS it first — the 8fm entry store) */
int fun_graph[960];       /* @0x7FBBA8 (3840 B = 10 × 384) — the function-
                             graph entries: {+24 float(-60.0 init), +28
                             float(60.0), +68 flag, +72 int, +76 int — the
                             createQuXian claim writes them} */
int fun_graph_map[10];    /* @0x6488E0 (40 B = 10 ptrs) — the QImage* map
                             (createQuXian: fun_graph_map[i] = new QImage) */
int make_heihezi;         /* @0x648380 (4 B) — createHeiHeZi's claim flag */
int heihezi_x1;           /* @0x648384 (4 B) — createHeiHeZi's point (raw584) */
int heihezi_y1;           /* @0x648388 (4 B) — (raw588) */
/* The move-family flags (the 8gA names — the mousePress zero-set + the
 * findObject/mouseMove/mouseRelease/find_obj_to_move users): */
int moving_huapian;        /* @0x64838C (4 B) — mousePress zeroes; the
                             mouseMove/findObject/mouseRelease users;
                             mousePress's post-findObject timer gate
                             (nonzero → no timer) */
int moving_yemian;        /* @0x648394 (4 B) — same trio + mouseRelease */
int moving_citie;        /* @0x64839C (4 B) — same trio + mouseRelease */
int adjust_dianxian_key;        /* @0x6484C4 (4 B) — mousePress + find_obj_to_move
                             (the 0x6484C8/need_redo neighborhood) */
int adjust_dianxian_no;        /* @0x6484C8 (4 B) — same pair */
int adjust_yemian;         /* @0x648398 (4 B) — findObject's selected-object
                             index (the 8gC: mouseMove's moving_yemian path
                             reads fact_two_obj[adjust_yemian].type@+4 —
                             84 → moveShuiWeiJiYeMian, 85 →
                             moveWenDuJiYeMian; the findObject round sets
                             it) */
/* The findObject scan-output globals (the 8gD names): */
int adjust_huapian;            /* @0x648390 (4 B) — the hdbzq scan's found
                             index (the just_obj_no twin; the type-12
                             滑动变阻器) */
int adjust_citie;            /* @0x6483A0 (4 B) — the type-91 (线圈与磁铁)
                             scan's found index */
int adjust_citie_y;              /* @0x6483A4 (4 B) — the type-91 scan's found y */
int dianxian_x;                 /* @0x6483A8 (4 B) — the wire-anchor X (the
                             8gK: find_dianxian_xy's OUTPUT — the
                             [gp-32344] slot → here; find_obj_to_move's
                             phase-1 distance test reads it via the slot) */
int dianxian_y;                 /* @0x6483AC (4 B) — the wire-anchor Y (the
                             [gp-24432] slot → here) */
/* AUDIT 2026-12-18 — THE "DEAD COLOUR SLOTS" WERE A MISREAD. 8gC (§38gq)
 * and 8gBM read [gp-22480] (0x646F10) and [gp-20928] (0x647520) as "0 IN
 * THE FILE, no reloc, no writer → NULL deref → dead-in-practice" and
 * mirrored them as null globals g_color_ptr/g_color_ptr2. Both are GLOBAL
 * .got entries (index >= DT_MIPS_LOCAL_GOTNO = 101; dynsym index = GOTSYM
 * 13 + idx − 101) which ld.so binds at load time WITHOUT relocations:
 *   0x646F10 → dynsym[2480] = _ZN2Qt5blackE (UND OBJECT) = Qt::black
 *   0x647520 → dynsym[2868] = _ZN2Qt3redE   (UND OBJECT) = Qt::red
 * (`QT_STATIC_CONST QColor & black/red` — qnamespace.h:54/59; the slot
 * holds &Qt::black, the `lw sX,0(v0)` loads the reference's QColor*.)
 * The same resolution was already made in 8eQ for vlColorLabel /
 * ColorPanelButton (Qt::black) and nk2skinbutton (Qt::gray). The users
 * (mouseMove's hhz preview, Draw_heihezi → Qt::black; Draw_pic /
 * Draw_xianquan_and_citie highlight + the rest of the drawing family →
 * Qt::red) now use the real colours, and the redraw family is LIVE, not
 * dead. The null-mirror globals are removed. */
int need_redo;            /* @0x6484CC (4 B) — the redraw-request flag (8fp:
                             procLongPress's case tails set 1; the readers
                             are the update/move family) */
int bmp_fact_two_obj[200]; /* @0x6485C0 (800 B = 200 QImage* ptrs) — the
                              fact_two_obj image map (createJiuLiuFaDianJi/
                              createQuXian-family + the 79 referencing sites) */

/* The source images (0x6484D0..0x6485BC, one QImage each; the
 * dynsym names). loadOriginalImage fills them at start-up from the
 * picture files (not reconstructed yet), so here they stay
 * default-constructed (null). objmap is the blank image that
 * makeFactImageTurn2 copies; the bmp_* are the component pictures. */
QImage objmap;                  /* @0x6484D0 */
QImage bmp_dianzu;              /* @0x6484D4 */
QImage bmp_hdbzq;               /* @0x6484D8 */
QImage bmp_hk;                  /* @0x6484DC */
QImage bmp_dianzusi;            /* @0x6484E0 */
QImage bmp_bianzuxiang;         /* @0x6484E4 */
QImage bmp_gandianchi;          /* @0x6484E8 */
QImage bmp_xudianchi;           /* @0x6484EC */
QImage bmp_gandianchizu;        /* @0x6484F0 */
QImage bmp_xudianchizu;         /* @0x6484F4 */
QImage bmp_9vdianchi;           /* @0x6484F8 */
QImage bmp_dianyuan;            /* @0x6484FC */
QImage bmp_3_15ya;              /* @0x648500 */
QImage bmp_3_15ya2;             /* @0x648504 */
QImage bmp_06_3liu;             /* @0x648508 */
QImage bmp_06_3liu2;            /* @0x64850C */
QImage bmp_dianliuji;           /* @0x648510 */
QImage bmp_dianliuji2;          /* @0x648514 */
QImage bmp_dianyabiao;          /* @0x648518 */
QImage bmp_dianyabiao2;         /* @0x64851C */
QImage bmp_dianliubiao;         /* @0x648520 */
QImage bmp_dianliubiao2;        /* @0x648524 */
QImage bmp_oumubiao;            /* @0x648528 */
QImage bmp_wanyongbiao;         /* @0x64852C */
QImage bmp_haoanbiao;           /* @0x648530 */
QImage bmp_haoanbiao2;          /* @0x648534 */
QImage bmp_ddkg0;               /* @0x648538 */
QImage bmp_ddkg1;               /* @0x64853C */
QImage bmp_shdkg0;              /* @0x648540 */
QImage bmp_shdkg1;              /* @0x648544 */
QImage bmp_shdkg2;              /* @0x648548 */
QImage bmp_diandeng;            /* @0x64854C */
QImage bmp_xinhaodeng;          /* @0x648550 */
QImage bmp_xinhaodeng_hong;     /* @0x648554 */
QImage bmp_xinhaodeng_cheng;    /* @0x648558 */
QImage bmp_xinhaodeng_huang;    /* @0x64855C */
QImage bmp_xinhaodeng_lan;      /* @0x648560 */
QImage bmp_xinhaodeng_lv;       /* @0x648564 */
QImage bmp_xinhaodeng_qing;     /* @0x648568 */
QImage bmp_xinhaodeng_zi;       /* @0x64856C */
QImage bmp_dianling;            /* @0x648570 */
QImage bmp_dianling1;           /* @0x648574 */
QImage bmp_baoxiansi0;          /* @0x648578 */
QImage bmp_baoxiansi1;          /* @0x64857C */
QImage bmp_erjiguan;            /* @0x648580 */
QImage bmp_dcjdq0;              /* @0x648584 */
QImage bmp_dcjdq1;              /* @0x648588 */
QImage bmp_yinchuxian;          /* @0x64858C */
QImage bmp_shuiweiji;           /* @0x648590 */
QImage bmp_swjyemian;           /* @0x648594 */
QImage bmp_wenduji;             /* @0x648598 */
QImage bmp_xianquan0;           /* @0x64859C */
QImage bmp_xianquan1;           /* @0x6485A0 */
QImage bmp_citie0;              /* @0x6485A4 */
QImage bmp_citie1;              /* @0x6485A8 */
QImage bmp_qiege0;              /* @0x6485AC */
QImage bmp_qiege1;              /* @0x6485B0 */
QImage bmp_jinshugan;           /* @0x6485B4 */
QImage bmp_djctn;               /* @0x6485B8 */
QImage bmp_djcts;               /* @0x6485BC */
/* @0x648908 (44 B): the 电灯 bulb images (11 QImages); [0] is the
 * default bulb createDengPao copies. Filled by loadOriginalImage. */
QImage bmp_deng[11];

/* initWeiAnBiaoJieXianZhu — @0x58BF88 (148 B — DECODED REAL 8fe). THE
 * MACHINE ("微安表接线柱" init — the microammeter connection-POST palette;
 * the vendor's mangled name _Z23initWeiAnBiaoJieXianZhui = the 23-char
 * name + the int param "i" — c++filt-verified 8fe; the first attempt
 * mis-parsed the trailing i as part of the name):
 * e = &fact_two_obj[i]; t = e[2] (+8 — the meter type createWeiAnBiao's
 * getType() wrote there); the per-type palette: t == 2 → +40=17, +44=25,
 * +48=17, +52=25, +104=-18, +108=25, +112=-18, +116=25; else → +40=-18,
 * +44=25, +48=-18, +52=25, +104=17, +108=25, +112=17, +116=25. The
 * DianLiuJi palette-A/B shape — DianLiuJi INLINES its palettes, WeiAnBiao
 * factors them out into this free function (which READS the +8 type). */
void initWeiAnBiaoJieXianZhu(int i)
{
    int* e = (int*)((char*)fact_two_obj + i * 312);
    if (e[2] == 2) {
        e[10] = 17;  e[11] = 25;  e[12] = 17;  e[13] = 25;   /* +40..52 */
        e[26] = -18; e[27] = 25;  e[28] = -18; e[29] = 25;   /* +104..116 */
    } else {
        e[10] = -18; e[11] = 25;  e[12] = -18; e[13] = 25;   /* +40..52 */
        e[26] = 17;  e[27] = 25;  e[28] = 17;  e[29] = 25;   /* +104..116 */
    }
}

/* initPuTongFuTeBiaoJieXianZhu — @0x58BE80 (132 B — DECODED REAL 8fg;
 * the mangled name _Z28initPuTongFuTeBiaoJieXianZhui = the 28-char name
 * + the int param "i" — the 8fe c++filt rule applied up front). THE
 * MACHINE ("普通伏特表接线柱" init — the voltmeter connection-post
 * palette): e = &fact_3_15vbiao[i] (the 144-B stride); t = e[8] (+32 —
 * the type createPuTongFuTeBiao's getType() wrote there); the per-type
 * palette: t == 1 → +44=-18, +48=25, +68=3, +72=25, +80=16, +84=25;
 * else → +44=18, +48=25, +68=-3, +72=25, +80=-18, +84=25. The
 * initWeiAnBiaoJieXianZhu shape (branch on the +32/+8 type, write the
 * terminal palette) — for the 144-B entry array. */
void initPuTongFuTeBiaoJieXianZhu(int i)
{
    int* e = (int*)((char*)fact_3_15vbiao + i * 144);
    if (e[8] == 1) {           /* +32 — the type getType() wrote */
        e[11] = -18; e[12] = 25;              /* +44/+48 */
        e[17] = 3;    e[18] = 25;             /* +68/+72 */
        e[20] = 16;   e[21] = 25;             /* +80/+84 */
    } else {
        e[11] = 18;  e[12] = 25;              /* +44/+48 */
        e[17] = -3;   e[18] = 25;             /* +68/+72 */
        e[20] = -18;  e[21] = 25;             /* +80/+84 */
    }
}

/* initPuTongAnPeiBiaoJieXianZhu — @0x58BF04 (132 B — DECODED REAL 8fy;
 * the mangled name _Z29initPuTongAnPeiBiaoJieXianZhui = the 29-char
 * name "initPuTongAnPeiBiaoJieXianZhu" + the int param "i" — the 8fr
 * mangled-name rule). THE MIRROR of initPuTongFuTeBiaoJieXianZhu (8fg
 * — the same 132-B shape, verified instruction-for-instruction) with
 * the AMMETER's own palette (the per-component-literal rule — NOT a
 * copy-paste): e = &fact_06_3abiao[i] (the 144-B stride — the
 * [gp-22064] slot → 0x7F4B28 ✓); t = e[8] (+32 — the type):
 * t == 1 → +44=−18, +48=25, +68=16, +72=25, +80=3, +84=25; else →
 * +44=18, +48=25, +68=−18, +72=25, +80=−4, +84=25. (FuTe's (+68,+80)
 * pair = (3,16)/(−3,−18); AnPei's = (16,3)/(−18,−4) — the vendor's
 * per-component constants DIFFER. new_all_data's step-9 loop calls it
 * ×200 AFTER zeroing +32 → the else path always wins there; the
 * function itself is type-general.) */
void initPuTongAnPeiBiaoJieXianZhu(int i)
{
    int* e = (int*)((char*)fact_06_3abiao + i * 144);
    if (e[8] == 1) {           /* +32 — the type */
        e[11] = -18; e[12] = 25;              /* +44/+48 */
        e[17] = 16;   e[18] = 25;             /* +68/+72 */
        e[20] = 3;    e[21] = 25;             /* +80/+84 */
    } else {
        e[11] = 18;  e[12] = 25;              /* +44/+48 */
        e[17] = -18; e[18] = 25;              /* +68/+72 */
        e[20] = -4;  e[21] = 25;              /* +80/+84 */
    }
}

/* A typed view of one fact_two_obj record (312 B) for the create
 * functions rebuilt at the dialog standard (notes 16 §75). The doubles
 * are real doubles; GCC copies double constants as two words, which
 * the older notes read as "type-confused float words". */
struct FtoObj {
    QString name;       /* +0 */
    int     type;       /* +4 */
    int     flag;       /* +8 the in-use flag */
    int     show;       /* +12 */
    int     w16;        /* +16 */
    int     x, y;       /* +20/+24 */
    int     jd[3];      /* +28/+32/+36 the junction ids */
    int     pal[48];    /* +40..+228 the terminal/size palette */
    double  d232, d240, d248, d256, d264, d272;
    char    p1[32];
};
#define FOBJ(i)     ((*(FtoObj (*)[200])fact_two_obj)[i])

/* loadFactImage — @0x58DC40 (2044 B). Resets the record's picture to a
 * fresh copy of its component's source image (by type; the meters with
 * two terminal directions pick by the +8 state). Other types keep their
 * picture. The case order is the vendor's: each case's temporary has
 * its own stack slot, allocated in source order. Notes 16 §79. */
void loadFactImage(int i)
{
    switch (FOBJ(i).type) {     /* +4 the type */
    case 1:
        *(QImage*)bmp_fact_two_obj[i] = bmp_dianzu.copy();
        break;
    case 13:
        *(QImage*)bmp_fact_two_obj[i] = bmp_dianzusi.copy();
        break;
    case 14:
        *(QImage*)bmp_fact_two_obj[i] = bmp_bianzuxiang.copy();
        break;
    case 2:
        *(QImage*)bmp_fact_two_obj[i] = bmp_dianyuan.copy();
        break;
    case 21:
        *(QImage*)bmp_fact_two_obj[i] = bmp_gandianchi.copy();
        break;
    case 22:
        *(QImage*)bmp_fact_two_obj[i] = bmp_xudianchi.copy();
        break;
    case 23:
        *(QImage*)bmp_fact_two_obj[i] = bmp_gandianchizu.copy();
        break;
    case 24:
        *(QImage*)bmp_fact_two_obj[i] = bmp_xudianchizu.copy();
        break;
    case 25:
        *(QImage*)bmp_fact_two_obj[i] = bmp_9vdianchi.copy();
        break;
    case 4:
        if (FOBJ(i).flag == 1)          /* +8 the terminal direction */
            *(QImage*)bmp_fact_two_obj[i] = bmp_dianyabiao.copy();
        else if (FOBJ(i).flag == 2)
            *(QImage*)bmp_fact_two_obj[i] = bmp_dianyabiao2.copy();
        break;
    case 5:
        if (FOBJ(i).flag == 1)          /* +8 the terminal direction */
            *(QImage*)bmp_fact_two_obj[i] = bmp_dianliubiao.copy();
        else if (FOBJ(i).flag == 2)
            *(QImage*)bmp_fact_two_obj[i] = bmp_dianliubiao2.copy();
        break;
    case 53:
        *(QImage*)bmp_fact_two_obj[i] = bmp_oumubiao.copy();
        break;
    case 54:
        *(QImage*)bmp_fact_two_obj[i] = bmp_wanyongbiao.copy();
        break;
    case 55:
        if (FOBJ(i).flag == 1)          /* +8 the terminal direction */
            *(QImage*)bmp_fact_two_obj[i] = bmp_haoanbiao.copy();
        else if (FOBJ(i).flag == 2)
            *(QImage*)bmp_fact_two_obj[i] = bmp_haoanbiao2.copy();
        break;
    case 61:
        *(QImage*)bmp_fact_two_obj[i] = bmp_xinhaodeng.copy();
        break;
    case 62:
        *(QImage*)bmp_fact_two_obj[i] = bmp_dianling.copy();
        break;
    case 82:
        *(QImage*)bmp_fact_two_obj[i] = bmp_erjiguan.copy();
        break;
    case 83:
        *(QImage*)bmp_fact_two_obj[i] = bmp_yinchuxian.copy();
        break;
    case 84:
        *(QImage*)bmp_fact_two_obj[i] = bmp_shuiweiji.copy();
        break;
    case 85:
        *(QImage*)bmp_fact_two_obj[i] = bmp_wenduji.copy();
        break;
    }
}

/* makeFactImageSymbol — @0x58E43C (6880 B). Redraws the record's
 * picture as its circuit symbol (show_sign mode) for the 13 component
 * types that have one; other types get a blank picture of the same size.
 * Coordinates are relative to the symbol centre (+176/+180, pal[34]/[35])
 * and the terminal offsets (pal[0]/[16], pal[2]/[18], pal[6]/[22]). The
 * picture is drawn on a QPixmap and converted back with an alpha
 * buffer. The cross-jumped tails in the vendor are written out per case.
 * Notes 16 §79. */
void makeFactImageSymbol(int i)
{
    QPixmap pm(((QImage*)bmp_fact_two_obj[i])->size(), -1, QPixmap::DefaultOptim);
    VLPainter p(&pm);
    p.setPen(QPen(Qt::black, 1, Qt::SolidLine));
    p.setBrush(Qt::NoBrush);
    switch (FOBJ(i).type) {
    case 62:     /* 电铃 bell */
        p.moveTo(FOBJ(i).pal[34] - 5, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 5, FOBJ(i).pal[35] - 3);
        p.moveTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35] - 3);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] - 3);
        p.Arc(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] - 8, FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] + 1,
              FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] - 3, FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] - 3);
        p.moveTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 12, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 5, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 12, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] - 1);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] + 1);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] - 1);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] + 1);
        break;
    case 1:     /* 电阻 resistor */
        p.Rectangle(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35] - 4, FOBJ(i).pal[34] + 11, FOBJ(i).pal[35] + 4);
        p.moveTo(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 20, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + 11, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 20, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    case 2:     /* 电源 cell */
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] + 4);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 15, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 15, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] + 2);
        break;
    case 6:     /* 电灯 lamp */
        p.Ellipse(FOBJ(i).pal[34] - 6, FOBJ(i).pal[35] - 6, FOBJ(i).pal[34] + 6, FOBJ(i).pal[35] + 6);
        p.moveTo(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] - 4);
        p.lineTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] + 4);
        p.moveTo(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] + 4);
        p.lineTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] - 4);
        p.moveTo(FOBJ(i).pal[34] + 6, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 14, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 6, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 14, FOBJ(i).pal[35]);
        p.moveTo(0, FOBJ(i).pal[35] - 2);
        p.lineTo(0, FOBJ(i).pal[35] + 2);
        p.moveTo(((QImage*)bmp_fact_two_obj[i])->width() - 1, FOBJ(i).pal[35] - 2);
        p.lineTo(((QImage*)bmp_fact_two_obj[i])->width() - 1, FOBJ(i).pal[35] + 2);
        break;
    case 13:     /* 电阻丝 resistance wire */
        p.moveTo(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 8, FOBJ(i).pal[35] - 4);
        p.lineTo(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] + 4);
        p.lineTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] - 4);
        p.lineTo(FOBJ(i).pal[34] + 2, FOBJ(i).pal[35] + 4);
        p.lineTo(FOBJ(i).pal[34] + 6, FOBJ(i).pal[35] - 4);
        p.lineTo(FOBJ(i).pal[34] + 8, FOBJ(i).pal[35] + 4);
        p.lineTo(FOBJ(i).pal[34] + 11, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 11, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 19, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + 11, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 19, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    case 14:     /* 变阻箱 */
        p.Rectangle(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] - 11, FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] + 11);
        p.moveTo(FOBJ(i).pal[34], FOBJ(i).pal[35] - 11);
        p.lineTo(FOBJ(i).pal[34], FOBJ(i).pal[35] - 17);
        p.moveTo(FOBJ(i).pal[34], FOBJ(i).pal[35] + 11);
        p.lineTo(FOBJ(i).pal[34], FOBJ(i).pal[35] + 17);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] - 15);
        p.lineTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] - 15);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] + 15);
        p.lineTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] + 15);
        break;
    case 21:     /* 干电池 */
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] - 10);
        p.lineTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] + 10);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] + 5);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 45, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 45, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    case 22:     /* 蓄电池 */
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] - 13);
        p.lineTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] + 7);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] - 8);
        p.lineTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] + 2);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] + 20, FOBJ(i).pal[35] - 3);
        p.moveTo(FOBJ(i).pal[34] - 3, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] - 20, FOBJ(i).pal[35] - 3);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] - 1);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] - 1);
        break;
    case 23:     /* 干电池组 */
        p.moveTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] + 4);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35] + 4);
        p.setPenWidth(1);
        p.setPen(Qt::DotLine);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] + 1);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] + 1);
        p.setPen(Qt::SolidLine);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 25, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 25, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    case 24:     /* 蓄电池组 */
        p.moveTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] + 4);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35] + 4);
        p.setPenWidth(1);
        p.setPen(Qt::DotLine);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 7, FOBJ(i).pal[35] + 1);
        p.lineTo(FOBJ(i).pal[34] + 7, FOBJ(i).pal[35] + 1);
        p.setPen(Qt::SolidLine);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 13, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 20, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 13, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 20, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[6], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[6], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[22], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[22], FOBJ(i).pal[35] + 2);
        break;
    case 25:     /* 9V 电池 */
        p.moveTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] - 5);
        p.lineTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] + 5);
        p.setPenWidth(2);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] + 2);
        p.setPenWidth(1);
        p.moveTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 9, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 9, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    case 61:     /* 信号灯 */
        p.Ellipse(FOBJ(i).pal[34] - 6, FOBJ(i).pal[35] - 6, FOBJ(i).pal[34] + 6, FOBJ(i).pal[35] + 6);
        p.moveTo(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] - 4);
        p.lineTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] + 4);
        p.moveTo(FOBJ(i).pal[34] - 4, FOBJ(i).pal[35] + 4);
        p.lineTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] - 4);
        p.moveTo(FOBJ(i).pal[34] + 6, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 15, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] - 6, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 15, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[2], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[18], FOBJ(i).pal[35] + 2);
        break;
    case 82:     /* 二极管 */
        p.moveTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35] + 3);
        p.moveTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35] - 1);
        p.lineTo(FOBJ(i).pal[34] + 5, FOBJ(i).pal[35] + 1);
        p.moveTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + 4, FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] - 1);
        p.lineTo(FOBJ(i).pal[34] + 3, FOBJ(i).pal[35] + 1);
        p.moveTo(FOBJ(i).pal[34] + 2, FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + 2, FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + 1, FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34], FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34], FOBJ(i).pal[35] + 3);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] - 3);
        p.lineTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35] + 3);
        p.moveTo(FOBJ(i).pal[34] - 1, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] - 16, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + 6, FOBJ(i).pal[35]);
        p.lineTo(FOBJ(i).pal[34] + 16, FOBJ(i).pal[35]);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[0], FOBJ(i).pal[35] + 2);
        p.moveTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] - 2);
        p.lineTo(FOBJ(i).pal[34] + FOBJ(i).pal[16], FOBJ(i).pal[35] + 2);
        break;
    }
    p.end();
    *(QImage*)bmp_fact_two_obj[i] = pm;
    ((QImage*)bmp_fact_two_obj[i])->setAlphaBuffer(TRUE);
}

/* makeImageTransparent — @0x58FF1C (436 B). Converts img to 32 bpp with
 * an alpha buffer and makes every pixel of the given colour fully
 * transparent (the component bitmaps use white, 0xffffff). Notes 16 §80. */
void makeImageTransparent(QImage& img, int color)
{
    int w = img.width();
    int h = img.height();
    QColor c(color, 0xffffffff);
    uchar r = c.red();
    uchar g = c.green();
    uchar b = c.blue();
    img.setAlphaBuffer(TRUE);
    img = img.convertDepth(32);
    uchar* p = img.bits();             /* 32 bpp: B, G, R, A per pixel */
    for (int y = 0; y < h; y++) {
        uchar* line = p + y * w * 4;
        for (int x = 0; x < w; x++) {
            if (line[x * 4] == b && line[x * 4 + 1] == g && line[x * 4 + 2] == r)
                line[x * 4 + 3] = 0;
        }
    }
}


/* makeFactImageTurn2 — @0x590830 (508 B). With b, first reset the
 * record's picture to a copy of objmap. Then rotate it for the record's
 * state (+8): 3 → 90+180, 5 → twice 90+180, 7 → 180+90, anything else
 * unchanged. Notes 16 §79. */
void makeFactImageTurn2(int i, bool b)
{
    if (b)
        *(QImage*)bmp_fact_two_obj[i] = objmap.copy();
    switch (fact_two_obj[i * 78 + 2]) {
    case 3:
        makeFactImageTurn_90(i);
        makeFactImageTurn_180(i);
        break;
    case 5:
        makeFactImageTurn_90(i);
        makeFactImageTurn_180(i);
        makeFactImageTurn_90(i);
        makeFactImageTurn_180(i);
        break;
    case 7:
        makeFactImageTurn_180(i);
        makeFactImageTurn_90(i);
        break;
    }
}

void makeFactImageTurn(int i)
{
    int* e = (int*)((char*)fact_two_obj + i * 312);
    int type = e[1];                   /* +4 */
    if (type == 22 || type == 24) {
        if (e[2] == 3) {               /* +8 — the state == 3 check */
            makeFactImageTurn_90(i);   /* the STUB free functions */
            makeFactImageTurn_180(i);
            makeFactImageTurn_90(i);
        }
        return;
    }
    makeFactImageTurn2(i, 0);          /* the vendor's tail call */
}

/* make_fact_two_obj_pic — @0x590AF4 (360 B). Makes sure the record has
 * a QImage, reloads its picture (loadFactImage), draws the circuit
 * symbol instead when show_sign is on and the type has one, then
 * applies the record's rotation (makeFactImageTurn).
 *
 * The type switch is a jump table at 0x5D2EE4 (83 entries). Its 13
 * symbol types match makeFactImageSymbol's cases. The old reading
 * (0x5D2EF4, "types 79..82 jump into dingyibl") was 16 bytes off; the
 * types and the early return built from it were wrong until §79.
 * The pointer-typed null test gives the vendor's block layout (the
 * vendor array is presumably QImage*[200]). Notes 16 §79. */
void make_fact_two_obj_pic(int i)
{
    if (((QImage**)bmp_fact_two_obj)[i] == 0)
        bmp_fact_two_obj[i] = (int)new QImage;
    loadFactImage(i);
    switch (FOBJ(i).type) {
    case 1: case 2: case 6: case 13: case 14: case 21: case 22:
    case 23: case 24: case 25: case 61: case 62: case 82:
        if (show_sign == 1)            /* the types makeFactImageSymbol draws */
            makeFactImageSymbol(i);
        break;
    }
    makeFactImageTurn(i);
}

/* free_all_data — @0x58D420 (284 B — DECODED REAL 8fs — the canvas data
 * model image cleanup). THE MACHINE: TWO free loops. LOOP 1: the 10
 * fun_graph_map slots ([gp-31260] = slot 0x644CC4 → 0x6488E0 — 40 B =
 * 10 ptrs ✓): for i in 0..9: if (fun_graph_map[i]) → ~QImage +
 * operator delete + slot = 0. LOOP 2 (FUSED): bmp_fact_two_obj[200]
 * ([gp-23524] → 0x6485C0, the 800-B end = s3) AND pic[200] (the 16-B
 * stride — [gp-21540] → 0x648934, s2 += 16/iter): for i in 0..199:
 * if (bmp[i]) → ~QImage + delete + bmp[i] = 0; THEN if (pic[i]+0) →
 * ~QImage + delete + pic[i]+0 = 0 (the pic entry's +0 field — the
 * QImage* — freed; the +12 field untouched here — saveToFile's
 * domain). The delete = ~QImage(s0) then operator delete(s0) (the C++
 * delete does both). D1 + newProject call this. */
void free_all_data()
{
    for (int i = 0; i < 10; i++) {
        if (fun_graph_map[i]) {
            delete (QImage*)fun_graph_map[i];
            fun_graph_map[i] = 0;
        }
    }
    for (int i = 0; i < 200; i++) {
        if (bmp_fact_two_obj[i]) {
            delete (QImage*)bmp_fact_two_obj[i];
            bmp_fact_two_obj[i] = 0;
        }
        if (pic[i * 4]) {                 /* the 16-B entry's +0 field */
            delete (QImage*)pic[i * 4];
            pic[i * 4] = 0;
        }
    }
}

/* deal_heihezi_data — @0x5C5CBC (232 B — DECODED REAL 8ft — the
 * black-box data COMPACTION). THE MACHINE (called by openHeiHeZi after
 * it clears a deleted heihezi's flag): (1) THE SCAN — walk the 100
 * heihezi entries (28-B stride) for the FIRST FREE slot (flag @+0 ==
 * 0): the non-empty path advances i and the byte offset (a0 = 28*i —
 * the machine's dual counters), i == 100 (all full) → return (no
 * compaction); the free slot found → if (i >= 99) return (the slti 99
 * gate — a hole too late to compact). (2) THE COMPACTION — shift every
 * entry from the hole up to slot 98 DOWN by one (dst = e_k, src =
 * e_k+1, k = i..98): the six ints +0/+4/+8/+12/+16/+20 copied
 * field-by-field (the machine reads dst+28..+48 = src's +0..+20 and
 * writes dst's +0..+20 — read-before-write per field is irrelevant,
 * the fields don't overlap) + the +24 QString via
 * QString::operator=(dst+24, src+24). The hole closes; the last
 * entry's old content survives at 99 (duplicated — the machine's
 * bound). THE heihezi LAYOUT (28 B): flag@+0, x@+4, y@+8, w@+12,
 * h@+16, ?@+20, QString name@+24 (the 8fo/8fo maps). */
void deal_heihezi_data()
{
    int i = 0;
    /* (1) THE SCAN — the first free slot */
    for (;;) {
        if (heihezi[i * 7] != 0) {    /* the entry's flag @+0 — **THE 8gAE
                                       * FIX**: the 8ft original indexed the
                                       * WORD i (byte 4i), NOT the entry (the
                                       * flag = byte 28i = word 7i — the flat
                                       * int[700] declaration) */
            i++;
            if (i == 100)
                return;              /* all full → no compaction */
        } else {
            break;                   /* the free slot found */
        }
    }
    if (i >= 99)
        return;                      /* the slti 99 gate */
    /* (2) THE COMPACTION — e_k = e_k+1 for k = i..98 */
    for (int k = i; k < 99; k++) {
        int* dst = (int*)((char*)heihezi + k * 28);
        int* src = dst + 7;          /* +28 — the next entry */
        dst[0] = src[0];             /* +0  flag */
        dst[1] = src[1];             /* +4  x */
        dst[2] = src[2];             /* +8  y */
        dst[3] = src[3];             /* +12 w */
        dst[4] = src[4];             /* +16 h */
        dst[5] = src[5];             /* +20 ? */
        *(QString*)(void*)(dst + 6) = *(QString*)(void*)(src + 6);  /* +24 name */
    }
}

/* auto_make_dotxy — @0x5C5998 (348 B — DECODED REAL 8fg — the dot
 * SYMMETRY generator). THE MACHINE: walks fact_two_obj from entry 0;
 * **the flag (+8) == 0 ENDS THE SCAN** (the contiguous-claim assumption
 * — the first FREE entry = the end of the used region → epilogue). Per
 * entry: type = +4.
 * - type 22/24 (the GDCZ/XDCZ battery packs) → THE SPECIAL BLOCK (the
 *   PURE copies — no negation; the 8 sources read BEFORE the writes):
 *   +56=+104, +60=+44, +120=+40, +124=+108, +64=+112, +68=+52,
 *   +128=+48, +132=+116.
 * - type 4/5/52 → SKIP (the (type-4) <u 2 test + the == 52 test).
 * - else → THE NEGU CASCADE: **3 iterations** of 16-byte chunks (the
 *   machine's t4 = 2→8 loop; base = entry+44+16c); per iteration the
 *   8 fields load FIRST, then the writes: base+12 = base; base+16 =
 *   -(base-4); base+76 = base+64; base+80 = -(base+60); base+20 =
 *   base+8; base+24 = -(base+4); base+84 = base+72; base+88 =
 *   -(base+68). **THE ITERATIONS CHAIN** (iteration 2's reads include
 *   iteration 1's writes — +60/+76/+120/+124/+68/+84/+128/+132 feed
 *   +72/+76/+136/+140/+80/+84/+144/+148; iteration 3 continues). */
void auto_make_dotxy()
{
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0)               /* +8 — the claim flag */
            break;                   /* the first FREE entry ENDS the scan */
        int type = e[1];             /* +4 */
        if (type == 22 || type == 24) {
            /* THE SPECIAL BLOCK — the pure copies (read before write) */
            int a = e[26];           /* +104 */
            int b = e[11];           /* +44 */
            int c = e[10];           /* +40 */
            int d = e[27];           /* +108 */
            int f = e[28];           /* +112 */
            int g = e[13];           /* +52 */
            int h = e[12];           /* +48 */
            int j = e[29];           /* +116 */
            e[14] = a;               /* +56 = +104 */
            e[15] = b;               /* +60 = +44 */
            e[30] = c;               /* +120 = +40 */
            e[31] = d;               /* +124 = +108 */
            e[16] = f;               /* +64 = +112 */
            e[17] = g;               /* +68 = +52 */
            e[32] = h;               /* +128 = +48 */
            e[33] = j;               /* +132 = +116 */
            continue;
        }
        if (type == 4 || type == 5 || type == 52)
            continue;                /* the skipped types */
        /* THE NEGU CASCADE — 3 chained iterations */
        for (int c = 0; c < 3; c++) {
            int* b = (int*)((char*)e + 44 + 16 * c);   /* the chunk base */
            int r0  = b[0];          /* base */
            int rm4 = b[-1];         /* base-4 */
            int r4  = b[1];          /* base+4 */
            int r8  = b[2];          /* base+8 */
            int r60 = b[15];         /* base+60 */
            int r64 = b[16];         /* base+64 */
            int r68 = b[17];         /* base+68 */
            int r72 = b[18];         /* base+72 */
            b[3]  = r0;              /* base+12 = base */
            b[4]  = -rm4;            /* base+16 = -(base-4) */
            b[19] = r64;             /* base+76 = base+64 */
            b[20] = -r60;            /* base+80 = -(base+60) */
            b[5]  = r8;              /* base+20 = base+8 */
            b[6]  = -r4;             /* base+24 = -(base+4) */
            b[21] = r72;             /* base+84 = base+72 */
            b[22] = -r68;            /* base+88 = -(base+68) */
        }
    }
}

/* make_fun_graph_bitmap — @0x58C01C (8 B — DECODED 8fv: the vendor's
 * function IS A NO-OP — `jr ra` + nop, the int param unused; createQuXian's
 * claim tail calls it but it does NOTHING — the "bitmap for the i-th
 * graph" name is a red herring). The skeleton's empty body ALREADY
 * matches the vendor exactly. */
void make_fun_graph_bitmap(int i);
void prepar_fun_graph(int i);

/* The HLS cluster (the §38eg — the doing() prelude's free functions; the
 * 8gH declarations — the move* family shares the prelude; the HLS round
 * will fill): */
void fact_to_obj();     /* @0x5C5DA4 (2260 B) — REAL 8gAA (the 8fw note's "176?"
                           was a GUESS — the real size is 2260) */
int make_dlk_link();    /* @0x5C80B0 (504 B) — implemented (8gM; returns 0) */
void NK2_Write_hls();   /* @0x58C024 (28 B) — calls write_hls */
void NK2_HLS_fun();     /* @0x58C040 (1168 B) — REAL 8gAD */
void write_answer();    /* @0x5C515C (2108 B) — REAL 8gAB */
int make_dlk_apart();   /* @0x5C7228 (176 B) — implemented (returns 0) */
int runcx(int);         /* vlcal.cpp @0x5ACE28 — doing's poll loop */
extern int errortype;   /* vlcal.cpp @0x725BA0..A8 — runcx's error triple */
extern int errorbh;
extern int errorhs;
int I;              /* @0x7FDA50 (4 B) — the HLS input global (the
                           doing prelude reads it before NK2_HLS_fun; the
                           move* family copies it to J — the
                           delay-slot store BEFORE the call) */
int J;              /* @0x7FDA54 (4 B) — the HLS output global */
int bianliang_no[4002];  /* the vendor name (was T4). The vendor object is
                           only 4008 B (501 x 8): write_hls overflows it into
                           I, J and a[] once ids pass 501 (more than about
                           166 junction entries). That layout-dependent
                           overflow is not reproduced; ours is sized to
                           the maximum use (2026-12-18). */
                                 /* @0x7FCAA8 (16008 B = 4002 ints — the write_hls
                           24-B-entry builder: +0..7 = the header (never
                           written by write_hls), then n_anon 24-B anon
                           entries {id, anon+24, id+1, anon+28, id+2,
                           anon+32} (phase 3), then n_wire 8-B wire
                           entries {counter, wire+824} (phase 4). Max
                           usage = 8+24×500+8×500 = 16008 B; the vendor's
                           real allocation is UNKNOWN (stripped) — sized
                           to the max usage. */
extern int a[];         /* the 8gAC fwds — the definitions sit in the
                           initGlobalVar-target block BELOW (the
                           fact_dcjdq pattern); write_hls paints the
                           model matrix (a — the 501-double rows) +
                           resets b/answer */
extern int b[];
extern int answer[];
extern int over[];      /* the 8gAD fwd — the definition sits in the
                           initGlobalVar-target block BELOW (the
                           fact_dcjdq pattern); NK2_HLS_fun reads/writes
                           the over[501] free-slot tracker */

/* The HLS cluster stubs (the 8gH — name-matched; the HLS round fills): */
void deal_dianxian_data();   /* the fwd (the definition + the 8gL stub @
                               the deleteObject area — make_dlk_apart's) */
void fact_to_obj()
{
    /* @0x5C5DA4 (2260 B — DECODED 8gQ, decode-completed 8gX/8gZ,
     * **REAL 8gAA** — the full transcription; every field map
     * RE-DERIVED from the disasm (fto.txt, 528 lines) per the
     * decode-first discipline — the 8gY/8gZ scope finding: the
     * checkpoint maps carried THREE errors, now corrected here:
     * (a) the ddszkg "entry chain" + "s3 += 1" (WRONG — s3 += 2,
     * TWO entries per record, no chain; the 0x5C5F1C delay-slot
     * store makes e1's +0 = 1 UNCONDITIONAL); (b) the 0x5C62D4
     * block's attribution to phase 4 (WRONG — it is the type-54
     * cases 3/4/5 jump target, NOT dcjdq); (c) the type-54 case-6
     * target "anon+16 = 1" (WRONG — it is **rec[16] = 1**, which
     * arms the default continuation's QUIRK).
     *
     * THE SEMANTICS: **"rebuild dianzu from the six fact arrays
     * (the jiei endpoint graph — make_dlk_link/found_first_jie's
     * input) + recompute the citie (type-92/93/95) force dbl@240 +
     * the multimeter (type-54) range constants + MUTATE the hdbzq
     * records"** — the doing()-prelude's state-refresh step (the
     * prelude + the move* family call it).
     *
     * THE CONVENTION (RESOLVED 8gX; RE-VERIFIED 8gAA — the cvtconv.c
     * static probe): plain C doubles — (int)(x+0.5) → the vendor's
     * EXACT cfc1×2/ori/xori/ctc1 FCR dance + cvt.w.d (the dance =
     * gcc's round-toward-zero fixup for the C cast); −a×b×c →
     * neg.d/mul.d/mul.d; sin(x−π/2)×a×b/10 → jalr + delay-slot
     * sub.d + mul.d/mul.d/div.d; −fabs(...) → abs.d/neg.d FIRST;
     * a−a×b → mul.d/sub.d. ALL EXACT SEQUENCE MATCHES.
     *
     * THE ANON INDEX s3 CARRIES ACROSS ALL SEVEN PHASES (the
     * vendor's s3). THE OVERFLOW: the theoretical max = 100
     * (ddszkg) + 200 (two_obj) + 100 (dcjdq) + 200 (hdbzq) + 800
     * (the meters) = 1400 entries × 80 B = 112000 B > dianzu's
     * 40000 B — and the arrays are CONTIGUOUS (dianzu ends
     * @0x7EDAA8 = fact_3_15vbiao's base) → at full population the
     * vendor OVERFLOWS into the meter arrays (the SAME flaw —
     * transcribed faithfully, NO bounds check; the gate's arrays
     * are empty).
     *
     * PHASE 0 (0x5C5DDC): dianzu fully zeroed (the 20-word
     * unrolled clear × 500 entries).
     * PHASE 2 (0x5C5E48): fact_ddszkg — the terminated scan ([rec+12]
     * flag; rec = fact_ddszkg + i*26 — the walker @+12, the
     * find_obj_to_move phase-9 convention); TWO entries/rec, s3 += 2;
     * t3 = [rec+20]: e1's +8/+12 = 0 iff t3 == 1 else 1e+30; e2's
     * +8/+12 = 0 iff t3 == 2 else 1e+30; both +0 = 1; e1's +24/+28/
     * +32 = [rec+24]/[rec+36]/[rec+48]; e2's = [rec+40]/[rec+44]/
     * [rec+56]; the +16/+20 = 0.
     * PHASE 3 (0x5C5F70): fact_two_obj — the terminated scan ([rec+8]
     * flag); ≤200 recs; ONE entry/rec, s3 += 1; THE TYPE DISPATCH
     * ([rec+4]) recomputes dbl@240 (92/93/95) or the range constants
     * (54 — the jump table @0x5D4040, the 8gZ decode: the multimeter's
     * decades 148.0/14.8/1e-12/1e8/1480.0 + 1.0/0); THE DEFAULT
     * CONTINUATION (0x5C5FB4 — every path merges) copies to the anon
     * + THE QUIRK ([rec+16] == 1 → the anon's +8/+12 = 1e+30, the
     * 0x5C61D0 overwrite).
     * PHASE 4 (0x5C621C): fact_dcjdq — the terminated scan ([rec+12]);
     * ≤50 recs; TWO entries/rec, s3 += 2; the [rec+20] sub-flag gate
     * (e2's +0 NEVER WRITTEN when 0 — stays 0 from the clear; e2's
     * +8/+12 = 1e+30 when 0, 0 when ≠0).
     * PHASE 5 (0x5C6308): fact_hdbzq — the terminated scan ([rec+12]);
     * ≤50 recs; FOUR entries/rec (the 320-B span), s3 += 4; f0 =
     * dbl@24 × dbl@40; f2 = dbl@24 − f0; **THE RECORD WRITE-BACK**
     * ([rec+48..60] = 0; rec's dbl@64 = f0; rec's dbl@72 = f2 — the
     * 0x5C638C-0x5C63A8 block; the conversion MUTATES the source).
     * PHASES 6-7 (0x5C6440/0x5C64F8): fact_3_15vbiao /
     * fact_06_3abiao — the IDENTICAL shapes: the terminated scan
     * ([rec+32] flag); ≤200 recs; TWO entries/rec, s3 += 2; e1's
     * +8/+12 = dbl@(rec+16), +24/+28/+32 = [rec+40]/[rec+52]/
     * [rec+120]; e2's +8/+12 = dbl@(rec+24), +24/+28/+32 =
     * [rec+64]/[rec+76]/[rec+124]; both +0 = 1, +16/+20 = 0. (THE
     * VENDOR QUIRK: phase 7's s3 += 2 is DCE'd in the binary — s3 is
     * DEAD after phase 7 (the t0/t2 pointers carry the position);
     * kept here for the source-level symmetry.)
     *
     * THE RETURN: void (the single 0x5C65C4 jr ra). */

    int i, s3 = 0;               /* the anon index — CARRIES across the phases */
    int* r;                      /* the current fact record */
    int* a;                      /* the current anon entry */

    /* PHASE 0 — dianzu fully zeroed (0x5C5DDC: the 20-word unrolled
     * clear × 500 = 40000 B) */
    memset(dianzu, 0, sizeof(dianzu));

    /* PHASE 2 — fact_ddszkg → anon (0x5C5E48): the terminated scan;
     * TWO entries per record; t3 = [rec+20] selects the 1e+30-vs-0 at
     * the +8/+12 of each entry */
    for (i = 0; i < 50; i++) {
        int* e1; int* e2; int t3;
        r = fact_ddszkg + i * 26;          /* the walker @+12: flag = r[3] */
        if (r[3] == 0)
            break;                          /* the terminated scan */
        e1 = dianzu + s3 * 20;           /* the 80-B stride */
        e2 = e1 + 20;
        e1[0] = 1;                          /* the 0x5C5F1C delay-slot store —
                                             * UNCONDITIONAL (both paths) */
        e1[6] = r[6];  e1[7] = r[9];  e1[8] = r[12];   /* +24/+28/+32 = [rec+24]/[rec+36]/[rec+48] */
        e1[4] = 0;    e1[5] = 0;                       /* +16/+20 */
        e2[0] = 1;                          /* the 0x5C5E94/0x5F44 store */
        e2[6] = r[13]; e2[7] = r[14]; e2[8] = r[17];  /* +24/+28/+32 = [rec+40]/[rec+44]/[rec+56] */
        e2[4] = 0;    e2[5] = 0;                       /* +16/+20 */
        t3 = r[5];                          /* [rec+20] — the 1/2 selector */
        if (t3 == 1)
            *(double*)((char*)e1 + 8) = 0.0;  /* the 0x5C5F50/54 (path A) */
        else
            *(double*)((char*)e1 + 8) = 1e+30; /* the 0x5C5E98/9c — the sentinel */
        if (t3 == 2)
            *(double*)((char*)e2 + 8) = 0.0;  /* the 0x5C5F64/6c */
        else
            *(double*)((char*)e2 + 8) = 1e+30; /* the 0x5C5EB4/b8 tail */
        s3 += 2;
    }

    /* PHASE 3 — fact_two_obj → anon + THE FORCE (0x5C5F70): the
     * terminated scan; ONE entry per record; the type dispatch */
    for (i = 0; i < 200; i++) {
        int type;
        r = fact_two_obj + i * 78;          /* the 312-B stride */
        if (r[2] == 0)
            break;                          /* the terminated scan ([rec+8]) */
        type = r[1];                        /* [rec+4] — the TYPE (0x5C6038) */
        if (type == 92)
            /* 0x5C6048: dbl@240 = −dbl@264 × dbl@272 × dbl@280
             * (the neg.d/mul.d/mul.d chain) */
            *(double*)((char*)r + 240) =
                -*(double*)((char*)r + 264)
                * *(double*)((char*)r + 272) * *(double*)((char*)r + 280);
        else if (type == 93)
            /* 0x5C6080: dbl@240 = sin(dbl@256 − π/2) × dbl@264 ×
             * dbl@272 / 10.0 — the π/2 = 1.5707963267948966 (the
             * de−11800/−11796 pair — the 8gX CORRECTION); the 10.0 =
             * the de−8760/−8756 pair */
            *(double*)((char*)r + 240) =
                sin(*(double*)((char*)r + 256) - 1.5707963267948966)
                * *(double*)((char*)r + 264) * *(double*)((char*)r + 272) / 10.0;
        else if (type == 95)
            /* 0x5C60E4: the abs.d/neg.d variant — dbl@240 =
             * −|sin(dbl@256 − π/2)| × dbl@264 × dbl@272 / 10.0 */
            *(double*)((char*)r + 240) =
                -fabs(sin(*(double*)((char*)r + 256) - 1.5707963267948966))
                * *(double*)((char*)r + 264) * *(double*)((char*)r + 272) / 10.0;
        else if (type == 54) {
            /* 0x5C6150: THE MULTIMETER — the range selection: idx =
             * (int)(dbl@256 + 0.5) (the 0.5 = the de−11696/−11692
             * pair; the (int) cast → the vendor's EXACT FCR dance +
             * cvt.w.d — the cvtconv.c probe) */
            int idx = (int)(*(double*)((char*)r + 256) + 0.5);
            r[4] = 0;                       /* the 0x5C61A4 delay slot —
                                             * UNCONDITIONAL (both paths) */
            if ((unsigned)idx < 8)          /* the 0x5C619C sltiu — the jump
                                             * table @0x5D4040 (8gZ decode) */
                switch (idx) {
                case 0:  /* 0x5C662C → 0x5C6604: 148.0 (de+9304) + **1.0**
                          * (de−11344 = 0x5CD3B0 — the 8gAC-fix CORRECTION:
                          * the 8gZ/8gAA "0.15857" was the checkpoint's
                          * MISLABELED address — 0.15857 lives at de−11440
                          * (0x5CD350) and is used ONLY by vlsind!) */
                    *(double*)((char*)r + 232) = 148.0;
                    *(double*)((char*)r + 240) = 1.0;
                    break;
                case 1:  /* 0x5C65F0 → 0x5C6604: 14.8 (de+9312) + 1.0 (de−11344 — 8gAC-fix) */
                    *(double*)((char*)r + 232) = 14.8;
                    *(double*)((char*)r + 240) = 1.0;
                    break;
                case 2:  /* 0x5C65CC: 1e-12 (de+16432) + 0 */
                    *(double*)((char*)r + 240) = 0.0;
                    *(double*)((char*)r + 232) = 1e-12;
                    break;
                case 3:
                case 4:
                case 5:  /* 0x5C62D4: 1e8 (de−7728) + 0 — **NOT phase 4**
                          * (the 8gZ correction: the type-54 cases 3/4/5
                          * jump target) */
                    *(double*)((char*)r + 240) = 0.0;
                    *(double*)((char*)r + 232) = 1e8;
                    break;
                case 6:  /* 0x5C6648: **rec[16] = 1** — arms the QUIRK
                          * (the 8gZ correction: NOT "anon+16") + dbl@240 = 0 */
                    r[4] = 1;
                    *(double*)((char*)r + 240) = 0.0;
                    break;
                case 7:  /* 0x5C665C → 0x5C6604: 1480.0 (de+9328) + 1.0 (de−11344 — 8gAC-fix) */
                    *(double*)((char*)r + 232) = 1480.0;
                    *(double*)((char*)r + 240) = 1.0;
                    break;
                }
        }
        /* THE DEFAULT CONTINUATION (0x5C5FB4 — every dispatch path
         * merges here): the anon copy + THE QUIRK */
        a = dianzu + s3 * 20;
        *(double*)((char*)a + 8)  = *(double*)((char*)r + 232);  /* +8/+12 = dbl@232 */
        *(double*)((char*)a + 16) = -*(double*)((char*)r + 240); /* +16/+20 = −dbl@240 — THE FORCE */
        a[6] = r[7];  a[7] = r[8];  a[8] = r[9];  /* +24/+28/+32 = [rec+28]/[rec+32]/[rec+36] */
        a[0] = 1;                                 /* the activation */
        r[76] = 0;  r[77] = 0;                    /* +304/+308 — the short-circuit clear */
        if (r[4] == 1)                            /* THE QUIRK (0x5C61D0) */
            *(double*)((char*)a + 8) = 1e+30;     /* the +8/+12 overwrite */
        s3++;
    }

    /* PHASE 4 — fact_dcjdq → anon (0x5C621C): the terminated scan;
     * TWO entries per record; the [rec+20] sub-flag gate on e2 */
    for (i = 0; i < 50; i++) {
        int* e1; int* e2;
        r = fact_dcjdq + i * 34;          /* the 136-B stride; flag = r[3] */
        if (r[3] == 0)
            break;
        e1 = dianzu + s3 * 20;
        e2 = e1 + 20;
        e1[0] = 1;
        *(double*)((char*)e1 + 8) = *(double*)((char*)r + 24);  /* +8/+12 = dbl@(rec+24) */
        e1[6] = r[10]; e1[7] = r[13]; e1[8] = r[16]; /* +24/+28/+32 = [rec+40]/[rec+52]/[rec+64] */
        e1[4] = 0;    e1[5] = 0;                       /* +16/+20 */
        if (r[5] != 0) {                               /* the [rec+20] sub-flag (0x5C62C0) */
            e2[0] = 1;                                 /* the 0x5C62C4 */
            *(double*)((char*)e2 + 8) = 0.0;           /* e2's +8/+12 = 0 */
        } else {
            /* e2[0] NEVER WRITTEN — stays 0 from the clear (the vendor
             * skips the 0x5C62C4 store on this path) */
            *(double*)((char*)e2 + 8) = 1e+30;         /* e2's +8/+12 = the sentinel */
        }
        e2[6] = r[17]; e2[7] = r[20]; e2[8] = r[23];  /* +24/+28/+32 = [rec+68]/[rec+80]/[rec+92] */
        e2[4] = 0;    e2[5] = 0;                       /* +16/+20 */
        s3 += 2;
    }

    /* PHASE 5 — fact_hdbzq → anon + THE RECORD WRITE-BACK (0x5C6308):
     * the terminated scan; FOUR entries per record (the 320-B span);
     * f0 = dbl@24 × dbl@40; f2 = dbl@24 − f0; the record is MUTATED */
    for (i = 0; i < 50; i++) {
        int* e;
        double f0, f2;
        r = fact_hdbzq + i * 56;          /* the 224-B stride; flag = r[3] */
        if (r[3] == 0)
            break;
        f0 = *(double*)((char*)r + 24) * *(double*)((char*)r + 40);  /* the 0x5C6334 mul.d */
        f2 = *(double*)((char*)r + 24) - f0;                          /* the 0x5C6358 sub.d */
        /* THE WRITE-BACK (0x5C638C-0x5C63A8 — the conversion MUTATES
         * the source record) */
        r[12] = 0; r[13] = 0; r[14] = 0; r[15] = 0;      /* +48..+60 */
        *(double*)((char*)r + 64) = f0;                  /* the rec's dbl@64 */
        *(double*)((char*)r + 72) = f2;                  /* the rec's dbl@72 */
        e = dianzu + s3 * 20;          /* the FOUR entries (the 80-B each) */
        e[0]  = 1;  e[20] = 1;  e[40] = 1;  e[60] = 1;   /* all the +0 = 1 */
        *(double*)((char*)e + 8)        = 0.0;           /* E1's +8/+12 */
        *(double*)((char*)(e + 20) + 8) = 0.0;           /* E2's +8/+12 */
        *(double*)((char*)(e + 40) + 8) = f0;            /* E3's +8/+12 = f0 */
        *(double*)((char*)(e + 60) + 8) = f2;            /* E4's +8/+12 = f2 */
        e[4] = 0; e[5] = 0;  e[24] = 0; e[25] = 0;       /* the +16/+20 = 0 */
        e[44] = 0; e[45] = 0; e[64] = 0; e[65] = 0;
        e[6] = r[24]; e[7] = r[27]; e[8] = r[20];   /* E1's +24/+28/+32 = [rec+96]/[rec+108]/[rec+80] */
        e[26] = r[28]; e[27] = r[31]; e[28] = r[21]; /* E2 = [rec+112]/[rec+124]/[rec+84] */
        e[46] = r[32]; e[47] = r[35]; e[48] = r[22];  /* E3 = [rec+128]/[rec+140]/[rec+88] */
        e[66] = r[36]; e[67] = r[39]; e[68] = r[23];  /* E4 = [rec+144]/[rec+156]/[rec+92] */
        s3 += 4;
    }

    /* PHASE 6 — fact_3_15vbiao → anon (0x5C6440): the terminated scan
     * ([rec+32] flag); TWO entries per record */
    for (i = 0; i < 200; i++) {
        int* e1; int* e2;
        r = fact_3_15vbiao + i * 36;      /* the 144-B stride */
        if (r[8] == 0)
            break;
        e1 = dianzu + s3 * 20;
        e2 = e1 + 20;
        e1[0] = 1;
        *(double*)((char*)e1 + 8) = *(double*)((char*)r + 16);  /* E1's +8/+12 = dbl@(rec+16) */
        e1[6] = r[10]; e1[7] = r[13]; e1[8] = r[30]; /* +24/+28/+32 = [rec+40]/[rec+52]/[rec+120] */
        e1[4] = 0;    e1[5] = 0;                       /* +16/+20 */
        e2[0] = 1;
        *(double*)((char*)e2 + 8) = *(double*)((char*)r + 24);  /* E2's +8/+12 = dbl@(rec+24) */
        e2[6] = r[16]; e2[7] = r[19]; e2[8] = r[31]; /* +24/+28/+32 = [rec+64]/[rec+76]/[rec+124] */
        e2[4] = 0;    e2[5] = 0;                       /* +16/+20 */
        s3 += 2;
    }

    /* PHASE 7 — fact_06_3abiao → anon (0x5C64F8 — the IDENTICAL shape,
     * the vendor's duplicated code) */
    for (i = 0; i < 200; i++) {
        int* e1; int* e2;
        r = fact_06_3abiao + i * 36;
        if (r[8] == 0)
            break;
        e1 = dianzu + s3 * 20;
        e2 = e1 + 20;
        e1[0] = 1;
        *(double*)((char*)e1 + 8) = *(double*)((char*)r + 16);
        e1[6] = r[10]; e1[7] = r[13]; e1[8] = r[30];
        e1[4] = 0;    e1[5] = 0;
        e2[0] = 1;
        *(double*)((char*)e2 + 8) = *(double*)((char*)r + 24);
        e2[6] = r[16]; e2[7] = r[19]; e2[8] = r[31];
        e2[4] = 0;    e2[5] = 0;
        s3 += 2;
    }
}
/* found_first_jie — @0x5C4774 (864 B — DECODED REAL 8gM/8gN: **THE
 * MANGLED NAME IS _Z15found_first_jiei = "found_first_jie" (15 chars)
 * + the trailing i = the INT param** — the mangled-name rule). THE
 * RECURSIVE ENDPOINT-REACHABILITY DFS — "does entry n connect (via the
 * wires + the anon endpoint graph) to entry0's endpoints?":
 * - THE GATES: anon[entry0].+0 == 0 → 0; **anon[n].+4 == 1 → 0** (the
 *   VISITED flag — the recursion guard); then **anon[n].+4 = 1** (the
 *   0x5C47E8 delay-slot mark).
 * - X = anon[n].+24, Y = anon[n].+28 (the entry's TWO endpoint
 *   fields); A24/A28 = anon[entry0].+24/+28 (the target pair).
 * - THE WIRE SCAN (all 500 — the mode == 0 → return 0 terminated-list
 *   style; the s2 bound = dianxian+0x67B74 = &dianxian[500].+820):
 *   per wire (e1 = +8, e2 = +12) the FOUR BLOCKS in the machine's
 *   chain order (the fall-through DAG @0x5C47F0-0x5C4A18):
 *   A (e1 == X): e2 ∈ {A24,A28} → 1; else the scan-recurse on e2;
 *   then e2 == X → B; else the C-chain.
 *   B (e2 == X): e1 ∈ {A24,A28} → 1; else the scan-recurse on e1;
 *   then e1 == Y → C'; else the D-check.
 *   C' (e1 == Y): e2 ∈ {A24,A28} → 1; else the scan-recurse on e2;
 *   then e2 == Y → D; else the next wire.
 *   D (e2 == Y): e1 ∈ {A24,A28} → 1; else the scan-recurse on e1;
 *   then the next wire.
 * - THE SCAN (ffj_scan): j = 0..499 (the anon[j].+0 == 0 terminator /
 *   the 500 bound); the FIRST j with anon[j].+28 or +24 == otherEnd →
 *   **found_first_jie(j)** (the RECURSION — its 0 → the scan STOPS
 *   (the block's exit — NOT j+1); its 1 → return 1). (The a0 = j at
 *   the 0x5C48C0/0x5C4958/0x5C49F0/0x5C4A88 jalrs.)
 * - THE RETURNS: 1 = "found/connects" (the 0x5C4AAC li v0,1); 0 = the
 *   0x5C4AB8 move v0,zero epilogue. (make_dlk_link's bnez → the
 *   skip-creation.) */
int found_first_jie(int n);

/* ffj_scan — the block's inner j-scan (the 0x5C487C/0x5C4914/0x5C49AC/
 * 0x5C4A44 copies — the SAME shape): the first j whose +28/+24 matches
 * → the recursion; its result IS the scan's result. */
static int ffj_scan(int otherEnd)
{
    int j;
    for (j = 0; j < 500; j++) {
        int* e = dianzu + j * 20;   /* the 80-B stride */
        if (e[0] == 0)                 /* +0 — the terminator */
            return 0;
        if (e[7] == otherEnd)          /* +28 — the machine's first */
            return found_first_jie(j);
        if (e[6] == otherEnd)          /* +24 */
            return found_first_jie(j);
    }
    return 0;                          /* the 500 bound */
}

int found_first_jie(int n)
{
    if (dianzu[0] == 0)             /* the entry0-active gate */
        return 0;
    {
        int* en = dianzu + n * 20;
        if (en[1] == 1)                /* +4 — the VISITED guard */
            return 0;
        en[1] = 1;                     /* the mark (the 0x5C47E8) */
        int X = en[6];                 /* +24 */
        int Y = en[7];                 /* +28 */
        int A24 = dianzu[6];        /* entry0's +24 */
        int A28 = dianzu[7];        /* entry0's +28 */
        int i;
        for (i = 0; i < 500; i++) {
            int* w = dianxian + i * 212;
            int e1, e2;
            if (w[205] == 0)           /* +820 — the terminated list */
                return 0;
            e1 = w[2];                 /* +8 */
            e2 = w[3];                 /* +12 */

            if (e1 == X) {
                /* BLOCK A (@0x5C4850) */
                if (e2 == A24 || e2 == A28)
                    return 1;
                if (ffj_scan(e2))
                    return 1;
                if (e2 == X)
                    goto blockB;
                goto checkC;           /* the A-exit C-chain @0x5C4800 */
            }
            if (e2 == X)
                goto blockB;           /* the e1 != X path @0x5C47F8 */
            goto checkC;
        checkC:                        /* @0x5C4800 */
            if (e1 == Y)
                goto blockC;
            if (e2 == Y)
                goto blockD;
            continue;                  /* the next wire */
        blockB:                        /* @0x5C48EC */
            if (e1 == A24 || e1 == A28)
                return 1;
            if (ffj_scan(e1))
                return 1;
            if (e1 == Y)
                goto blockC;           /* the B-exit @0x5C496C */
            if (e2 == Y)
                goto blockD;           /* the B-exit D-check @0x5C4818 */
            continue;
        blockC:                        /* @0x5C4984 */
            if (e2 == A24 || e2 == A28)
                return 1;
            if (ffj_scan(e2))
                return 1;
            if (e2 == Y)
                goto blockD;           /* the C'-exit @0x5C4A10 */
            continue;
        blockD:                        /* @0x5C4A18 */
            if (e1 == A24 || e1 == A28)
                return 1;
            if (ffj_scan(e1))
                return 1;
            continue;                  /* the next wire (the s0+=848
                                          delay-slot @0x5C4A98) */
        }
    }
    return 0;
}

int make_dlk_link()
{
    /* 2026-12-18 (Ghidra + objdump): the visited reset stops at the
     * first inactive entry (ours skipped gaps and cleared past them);
     * the vendor holds an unused QString local (the shared_null
     * ref/deref around the body) and returns 0. */
    QString unused;
    if (dianzu[0] != 0) {
        for (int k = 1; k < 500; k++) {
            int* ek = dianzu + k * 20;   /* the 80-B stride = 20 words */
            if (ek[0] == 0)              /* the terminator */
                break;
            for (int j = 0; j < 500; j++) {
                int* e = dianzu + j * 20;
                if (e[0] == 0)
                    break;
                e[1] = 0;                /* +4 — the VISITED reset */
            }
            if (found_first_jie(k) == 0) {
                int i;
                for (i = 0; i < 500; i++)
                    if (dianxian[i * 212 + 205] == 0)
                        break;
                int* w = dianxian + i * 212;
                jie_dot_no = jie_dot_no + 1;
                w[206] = jie_dot_no;     /* +824 */
                w[2] = dianzu[6];        /* +8 = entry0.+24 */
                w[3] = ek[6];            /* +12 = entry[k].+24 */
                w[205] = 3;              /* +820 = MODE 3 */
            }
        }
    }
    return 0;
}
void write_hls();       /* @0x5C4AD4 (1664 B) — defined below */

void NK2_Write_hls()
{
    /* @0x58C024 (28 B): a tail jump to write_hls. */
    write_hls();
}
void NK2_HLS_fun()
{
    /* @0x58C040 (1168 B — DECODED 8gP, **REAL 8gAD** — the full
     * transcription; the complete CFG RE-DERIVED from hlsf.txt/hlsf2.txt
     * (294 lines, raw objdump) per the decode-first discipline — **EIGHT
     * map corrections**:
     * (a) the 2004-B local buffer = **INTs** (501 ints), NOT "501
     *     doubles";
     * (b) phase 3 scales **a's row s3** (a_row_s3[i] = f2 × a_row_s3[i],
     *     i = 1..hlsJ — skipping i == s4 → the 1.0 store + local[s3] =
     *     s4, and e == f6 → the skip), NOT "the b region";
     * (c) the found-slot store = **over[s3] = s3**, NOT "over[k] = s3";
     * (d) phase 4 is a running **MAX** of |a| (the update fires when
     *     f6 <= |e|), NOT a "running-min";
     * (e) **THE f2 DIVISOR'S ORIGIN (the 8gP open question)**: f2 =
     *     1.0/f0 where f0 = the SIGNED value at the last max update
     *     (the 0x58C178 div.d) — and on the a2v == 0 path f2 = |the
     *     last scanned element| (the min block's abs.d @0x58C29C — the
     *     $f2 register's LAST writer);
     * (f) **THE 0x58C4B0 PATH (the other open question)**: the
     *     elimination element == 1.0 → [a2] −= piv (the sub WITHOUT
     *     the mul);
     * (g) the pivot = a_row_row[s4] (the 0x58C3B4 v1 walk — column s4
     *     of each row), the elimination: a_row_row[col] −= piv ×
     *     a_row_s3[col] + the b_dbl[row] −= piv × b_dbl[s3];
     * (h) the a2 register is **NEVER RELOADED** — over[1] (a2v) governs
     *     the whole pass; the over[2..] scan RESTARTS from over[2] on
     *     every k increment (the vendor's inefficiency) and is
     *     **UNBOUNDED** (runs past over[500] if no 0/1 — quirk).
     *
     * THE SEMANTICS: **the iterative Gaussian-style ELIMINATION
     * SOLVER** — each outer pass: the over search → the max-|a|
     * accumulation over rows k0..hlsI (cols 1..hlsJ) → the row-s3
     * scaling (× f2; the s4 element → 1.0; local[s3] = s4) → the
     * b_dbl[s3] scaling → the per-row elimination (row != s3, pivot =
     * a_row_row[s4] != 0: a_row_row[col] −= piv × a_row_s3[col] (or
     * −= piv when the element == 1.0); b_dbl[row] −= piv ×
     * b_dbl[s3]) → REPEAT until f6 == 0.0 → THE FINAL COPY:
     * answer_dbl[local[i]] = b_dbl[i] (i = 1..hlsI) → RETURN.
     *
     * THE PASS DISPATCH (the a2v = over[1] structure):
     * - over[1] == 0 → FOUND_ZERO: the max accumulation over rows
     *   1..hlsI → the elimination with f2 = |last element| + the
     *   DIRECT over[s3] = s3 store (the 0x58C2E4 path).
     * - over[1] == 1 → the k runs to hlsI+1 with NO max accumulation
     *   → f6 == 0 → THE FINAL COPY + RETURN (no elimination).
     * - over[1] >= 2 → the over[2..] scan: first 0 → FOUND_ZERO (a2v
     *   stays >= 2 → the elimination with the RECIPROCAL f2 = 1.0/f0
     *   + the over[2..hlsI] zero-scan store); first 1 → the k loop →
     *   the final copy + RETURN.
     *
     * THE OVERFLOWS (the vendor's SAME flaws — faithful, no checks):
     * I > 500 → the local[501] + the memset(over, hlsI×4+4) run
     * past their arrays (I ≤ 3×500+500 after write_hls's phases
     * 7-9 in the worst case); the gate (I <= 0 → RETURN) + the
     * memsets run BEFORE it (the vendor's order).
     *
     * THE $f2 REGISTER'S MULTIPLE ROLES (transcribed as one C
     * variable): |e| (the max block) → 1.0/f0 (the recip) → piv × e
     * (the elimination) → piv × b_dbl[s3] (the b elimination). */

    int local[501];           /* the 2004-B stack buffer — INTs (8gAD-fix (a)) */
    int hlsI = I;
    int hlsJ = J;
    int k, i, t0, row;
    int s3 = 0, s4 = 0;       /* the max-update (row, col) — the s3/s4 registers */
    int a2v;                  /* over[1] — NEVER RELOADED (quirk (h)) */
    double f0 = 0.0;          /* the signed value at the last max update */
    double f6 = 0.0;          /* the running max of |a| */
    double f2 = 0.0;          /* the $f2 register (the multiple roles — doc above) */
    double piv;               /* the $f4:$f5 — the pivot / 1.0 */
    double e;
    int* abase = a;           /* the t3 */
    int* bbase = b;           /* the t4 */
    int t6 = hlsI + 1;

    memset(local, 0, sizeof(local));          /* the 2004 B (0x58C088) */
    memset(over, 0, hlsI * 4 + 4);            /* (hlsI+1) ints (0x58C0AC) */
    if (hlsI <= 0)
        return;                                /* the 0x58C0C8 gate */

   OUTER:                                      /* 0x58C118 */
    f0 = 0.0;
    f6 = 0.0;
    k = 1;
    a2v = over[1];

   PHASE_A:                                    /* 0x58C12C — the over test */
    if (a2v == 0)
        goto FOUND_ZERO;
    if (a2v == 1)
        goto K_INC;
    /* a2v >= 2: the over[2..] scan (0x58C13C — restarts from over[2]
     * each time; UNBOUNDED — quirk (h)) */
    {
        int* v0 = over + 2;
        for (;;) {
            int v1 = *v0;
            v0++;                              /* the 0x58C148 */
            if (v1 == 0)
                goto FOUND_ZERO;               /* k unchanged */
            if (v1 == 1)
                goto K_INC;
        }
    }

   FOUND_ZERO:                                 /* 0x58C248 — k != 0 always */
    if (hlsJ <= 0)
        goto K_INC;                            /* the 0x58C258 blez */
    /* the max block (0x58C25C — row k, the elements 1..hlsJ at
     * a + k×4008 + 8×col): the update when f6 <= |e| (the c.le.d +
     * bc1f — the RUNNING MAX of |a|, correction (d)) */
    {
        int col = 1;
        double* vp = (double*)((char*)abase + k * 4008 + 8);
        for (;;) {
            e = *vp;
            vp++;                              /* the 0x58C2AC delay — ALWAYS */
            f2 = fabs(e);                      /* the 0x58C29C abs.d — $f2 = |e| */
            if (f6 <= f2) {
                f6 = f2;                       /* the 0x58C2B0 mov.d */
                f0 = e;                        /* the 0x58C2B4 mov.d */
                s3 = k;
                s4 = col;
            }
            col++;
            if (col > hlsJ)                    /* the bne v1,a3 (hlsJ+1) */
                break;
        }
    }
    k++;                                       /* the 0x58C2D0 delay */
    goto PHASE_A;                              /* a2v unchanged — the re-detection (vendor) */

   K_INC:                                      /* 0x58C154 */
    k++;
    if (k <= hlsI)
        goto PHASE_A;                          /* a2v unchanged */
    /* THE EXHAUSTED (0x58C164 — k > hlsI) */
    if (f6 == 0.0) {                           /* the c.eq.d $f6,$f8 */
        /* THE FINAL COPY (0x58C2EC) → RETURN: answer_dbl[local[i]] =
         * b_dbl[i] (i = 1..hlsI — the source = b+8, the 0x58C170 delay) */
        for (i = 1; i <= hlsI; i++)
            *(double*)((char*)answer + local[i] * 8) =
                *(double*)((char*)bbase + 8 + (i - 1) * 8);
        return;
    }
    if (a2v == 0) {                            /* the 0x58C174 beqz → 0x58C2E4 */
        k = 1;                                 /* the 0x58C2E8 delay */
        over[s3] = s3;                         /* the 0x58C1AC — correction (c) */
        goto SCALING;
    }
    /* a2v >= 2: THE RECIPROCAL + the over[2..hlsI] zero scan (0x58C178) */
    f2 = 1.0 / f0;                             /* the 0x58C178 div.d — correction (e) */
    k = 1;
    {
        int* v1p = over + 2;                   /* the 0x58C180 */
        for (;;) {
            k++;                               /* the 0x58C184 */
            if (k > hlsI)
                break;                         /* the 0x58C18C → SCALING (no store) */
            if (*v1p != 0) {
                v1p++;                         /* the 0x58C1A0 delay */
                continue;
            }
            break;                             /* the zero found → the store */
        }
        if (k <= hlsI)
            over[s3] = s3;                     /* the 0x58C1AC (found only) */
    }

   SCALING:                                    /* 0x58C1B0 — correction (b) */
    if (hlsJ > 0) {
        double* vp = (double*)((char*)abase + s3 * 4008 + 8);          /* the 0x58C1E8 */
        double* mp = (double*)((char*)abase + (s3 * 501 + s4) * 8);    /* the 0x58C1EC — a_row_s3[s4] */
        piv = 1.0;                             /* the 0x58C1FC mov.d $f4,$f18 */
        for (i = 1; i <= hlsJ; i++) {
            if (i == s4) {                     /* the 0x58C200 beq a2,s4 */
                *mp = 1.0;                     /* the 0x58C2D4 */
                local[s3] = s4;                /* the 0x58C2E0 delay */
            } else {
                e = *vp;
                if (e != f6) {                 /* the 0x58C218 — the == max SKIP */
                    *vp = f2 * e;              /* the 0x58C228 mul.d */
                }
            }
            vp++;
        }
    }
    /* THE ELIMINATION (0x58C32C/0x58C334) */
    {
        double* bp = (double*)((char*)bbase + s3 * 8);   /* the 0x58C334 — b_dbl[s3] */
        if (*bp != 0.0)                        /* the 0x58C348 c.eq.d $f0,$f8 */
            *bp = f2 * *bp;                    /* the 0x58C358 — the b_dbl[s3] scaling */
        for (row = 1; row <= hlsI; row++) {    /* the t1 = 1..hlsI (the t6 bound) */
            if (row == s3)
                continue;                      /* the 0x58C3AC beq t1,s3 */
            piv = *(double*)((char*)abase + row * 4008 + s4 * 8);  /* the 0x58C3B4 — a_row_row[s4] */
            if (piv == 0.0)
                continue;                      /* the 0x58C3C4 c.eq.d $f4,$f12 */
            if (hlsJ > 0) {
                double* sp = (double*)((char*)abase + s3 * 4008 + 8);         /* the 0x58C3E0 — a3 */
                double* tp = (double*)((char*)abase + 4016 + (row - 1) * 4008); /* the 0x58C3E8 — a_row_row[1] */
                for (t0 = 0; t0 < hlsJ; t0++, sp += 2, tp += 2) {
                    e = *sp;
                    if (e == 0.0)
                        continue;              /* the 0x58C404 */
                    if (e == 1.0)
                        *tp -= piv;            /* the 0x58C4B0 — correction (f): the sub WITHOUT the mul */
                    else
                        *tp -= piv * e;        /* the 0x58C424/0x58C438 */
                }
            }
            /* the b elimination (0x58C454) */
            e = *bp;                           /* b_dbl[s3] (the t2 — post-scaling) */
            if (e != 0.0) {
                double* qp = (double*)((char*)bbase + 8 + (row - 1) * 8);  /* the 0x58C394/0x58C4A4 — b_dbl[row] */
                *qp -= piv * e;                /* the 0x58C474/0x58C488 */
            }
        }
    }
    goto OUTER;                                /* the 0x58C4A0 beq t1,t6 → 0x58C118 */
}
void write_hls()
{
    /* @0x5C4AD4 (1664 B — DECODED 8gO, **REAL 8gAC** — the full
     * transcription; every field map RE-DERIVED from whls.txt (389
     * lines) per the decode-first discipline — **THREE map errors
     * corrected + THE constant correction**:
     * (a) phase 4 rewrites **wire.+828** (the INDEX field — the
     *     cursor-form "8(a1)"), NOT "wire.+8/end1";
     * (b) phase 7's store pairing: t7→**1.0**, wire[828]→**−1e-08**,
     *     t6→**−1.0** (the map had the pairs crossed);
     * (c) phase 8: end1 match → **1.0**, end2 match → **−1.0** (the
     *     map said "OR → −1.0"); the tail's zero loop runs when
     *     I **>= 2** (the bnez SKIPS it below — the map had the
     *     condition REVERSED);
     * (d) **THE de−11344 constant = 1.0** ({0x00000000,0x3FF00000}
     *     @0x5CD3B0) — NOT 0.1585732123388423 (the 8gAC-fix: 0.15857
     *     lives at de−11440 @0x5CD350, used ONLY by vlsind).
     *
     * THE PHASE-6 ROW COUNTER (corrected 2026-12-18): the
     * `a2 += 501` (0x5C4D6C) is the delay slot of the bnez back-edge
     * at 0x5C4D68, so it runs before every body: entry k paints row
     * k+1 (the old "row 0, dead increment" reading ignored the delay
     * slot). Phases 7/8/9 also increment their row counters in
     * the body (0x5C4DE0/0x5C4EF0 — rows (I+1)...).
     *
     * THE SEMANTICS: **"build the model matrix `a` (the 501-double
     * rows) + the RHS `b` + clear `answer` from the bianliang_no endpoint graph
     * (the anon/wire id assignment) — the input for NK2_HLS_fun's
     * Gaussian-elimination solver"** — the doing()-prelude's THIRD
     * step (NK2_Write_hls's tail target).
     *
     * THE PHASES:
     * 1 (0x5C4AE0): J = 0; I = 0 (the 0x5C4B0C delay); the
     *    terminated wire scan (mode == 0 ends): clear +832/+836/
     *    +840/+844.
     * 2 (0x5C4B3C): the terminated anon scan: clear +36/+40/+48..+76
     *    — **SKIP +44** (the quirk — +44 survives until phase 3
     *    rewrites it).
     * 3 (0x5C4B90): the bianliang_no builder — the terminated anon scan: the
     *    24-B entry {id, anon+24, id+1, anon+28, id+2, anon+32} at
     *    bianliang_no+8+24k; the ids **written BACK** to anon +36/+40/+44;
     *    id = 1 += 3; the 1501 cap (= 500×3+1).
     * 4 (0x5C4BF8): the terminated wire scan: **wire.+828 = id** (the
     *    counter CONTINUES — REWRITTEN); the bianliang_no wire entry {id,
     *    wire.+824} (8 B — the cursor = bianliang_no + id×8, contiguous with
     *    the anon region: (1+3n)×8 = 8+24n); id += 1.
     * 5 (0x5C4C48, id > 0 — ALWAYS (id ≥ 1; the vendor's blez + the
     *    0x5C5144 skip path are DEAD)): the reset — for i = 0..id−1:
     *    zero id×8 bytes at a + 4008·i (the row's first id doubles);
     *    zero b's 8 B (b[2i]/b[2i+1]); zero answer's 8 B.
     * 6 (0x5C4CB8): the constant paint — the terminated anon scan,
     *    **ROW 0** (a2 ≡ 0 — the dead increment): per active entry
     *    (the counter cnt): a[id1] = **1.0**; b_dbl[cnt+1] =
     *    dbl@(anon+16/+20) (the a3 cursor from b+8); a[id2] = −1.0;
     *    a[id3] = −dbl@(anon+8) (the neg.d); I = cnt.
     * 7 (0x5C4D70): the wire paint — the terminated wire scan, rows
     *    (I+1)... (+501 per wire BEFORE the paint — 0x5C4DE0):
     *    the bianliang_no SEARCH (the 501-bound walks — the value fields
     *    bianliang_no+12+8k vs the id fields bianliang_no+8+8k, paired): end1 (wire.+8)
     *    → t7; end2 (wire.+12) → t6 (**NOT-FOUND → the STALE
     *    REGISTER — the vendor's quasi-UB; the 0 stand-in,
     *    documented**); the stores: a[(row+t7)] = **1.0**;
     *    a[(row+wire[828])] = **−1e-08**; a[(row+t6)] = **−1.0** (the
     *    8gAC pairing correction); I = the wire counter.
     * 8 (0x5C4E90): the anon×wire matrix (the key **anon.+24**) —
     *    rows (I+1)...: the terminated wire scan: end1 == anon.+24
     *    → a[(row+wire[828])] = 1.0; else end2 == anon.+24 →
     *    a[(row+wire[828])] = −1.0; then the entry's OWN: a[(row+
     *    anon.+44)] = 1.0; I = the counter.
     * 9 (0x5C4F90): the MIRROR (the key **anon.+28**; the own entry =
     *    **−1.0**; end1 → 1.0 / end2 → −1.0 — the same values as 8).
     * TAIL (0x5C5090): a[(I×501)+1] = 1.0; **if (I >= 2)**:
     *    zero (I−1) 8-B pairs at a + I×4008 + 16 (the
     *    0x5C50E0 loop); return (the vendor's v0 = 0 — void here).
     *
     * THE ROW STRIDE: 501 words = 4008 B (the answer size — the model
     * matrix `a` = the 501-double rows; the vendor's ×501 via the
     * gcc ×128−×4/×125/<<2/+a0 sequence). THE CONSTANTS: **1.0**
     * (de−11344/−11340), **−1.0** (de+16416/16420), **−1e-08** (de+
     * 9520/9524 = {0xE2308C3A,0xBE45798E} — 8gAC-verified bit-exact).
     * THE OVERFLOW: the theoretical row count (I ≤ 3×500+500 =
     * 2000) exceeds `a`'s 499.5 rows — the vendor has the SAME flaw
     * (no bounds check; transcribed faithfully; the gate's arrays are
     * empty). */

    int i, k, id, cnt, row;
    int* e;              /* the anon entry cursor */
    int* wb;             /* the wire base cursor */
    int end1, end2, idx, t7, t6;

    /* PHASE 1 — J = 0; I = 0; the wire clear (0x5C4AE0) */
    J = 0;
    I = 0;                        /* the 0x5C4B0C delay-slot store */
    for (i = 0; i < 500; i++) {
        wb = dianxian + i * 212;
        if (wb[205] == 0)             /* the mode ([wire+820]) — terminated */
            break;
        wb[208] = 0;                  /* wire.+832 */
        wb[209] = 0;                  /* wire.+836 */
        wb[210] = 0;                  /* wire.+840 */
        wb[211] = 0;                  /* wire.+844 */
    }

    /* PHASE 2 — the anon clear (0x5C4B3C): +36/+40/+48..+76 —
     * **SKIP +44 (e[11]) — THE QUIRK** */
    for (i = 0; i < 500; i++) {
        e = dianzu + i * 20;
        if (e[0] == 0)
            break;                    /* the terminated scan */
        e[12] = 0; e[13] = 0;         /* +48/+52 */
        e[14] = 0; e[15] = 0;         /* +56/+60 */
        e[16] = 0; e[17] = 0;         /* +64/+68 */
        e[18] = 0; e[19] = 0;         /* +72/+76 */
        e[9]  = 0;                    /* +36 */
        e[10] = 0;                    /* +40 — NOT +44! */
    }

    /* PHASE 3 — the bianliang_no builder (0x5C4B90): the 24-B entries + the
     * id write-backs to anon +36/+40/+44 */
    id = 1;
    {
        int* t = (int*)((char*)bianliang_no + 8);    /* the builder cursor */
        for (i = 0; i < 500; i++) {
            e = dianzu + i * 20;
            if (e[0] == 0)
                break;
            t[0] = id;                /* the +0 = id */
            e[9] = id;                /* anon.+36 = id (write-back) */
            t[1] = e[6];              /* bianliang_no+4 = anon.+24 */
            t[3] = e[7];              /* bianliang_no+12 = anon.+28 */
            e[10] = id + 1;           /* anon.+40 */
            t[5] = e[8];              /* bianliang_no+20 = anon.+32 */
            e[11] = id + 2;           /* anon.+44 */
            t[2] = id + 1;            /* bianliang_no+8 = id+1 */
            t[4] = id + 2;            /* bianliang_no+16 = id+2 */
            id += 3;
            if (id == 1501)           /* the 0x5C4BE0 bound (= 500 entries) */
                break;
            t += 6;                   /* 24 B */
        }
    }

    /* PHASE 4 — the wire counter + the bianliang_no wire region (0x5C4BF8):
     * wire.+828 = id (REWRITTEN — NOT +8/end1!); {id, wire.+824} */
    {
        int* t = (int*)((char*)bianliang_no + id * 8);   /* contiguous: (1+3n)×8 = 8+24n */
        for (i = 0; i < 500; i++) {
            wb = dianxian + i * 212;
            if (wb[205] == 0)
                break;                /* the mode — terminated */
            idx = wb[206];            /* wire.+824 — the sentinel value */
            wb[207] = id;             /* wire.+828 = id — REWRITTEN */
            t[0] = id;
            t[1] = idx;
            id += 1;
            t += 2;
        }
    }

    /* PHASE 5 — the RESET (0x5C4C48; id > 0 — ALWAYS (id ≥ 1; the
     * vendor's blez + the 0x5C5144 skip path DEAD) */
    for (i = 0; i < id; i++) {
        int* rowp = (int*)((char*)a + i * 4008);
        int j;
        for (j = 0; j < id; j++) {
            rowp[0] = 0; rowp[1] = 0;     /* the 8-B pair (id×8 B total) */
            rowp += 2;
        }
        b[2*i] = 0; b[2*i+1] = 0;         /* b: the 8 B */
        answer[2*i] = 0; answer[2*i+1] = 0;   /* answer: the 8 B */
    }

    /* PHASE 6 — the constant paint (0x5C4CB8): rows 1..I. The
     * `a2 += 501` @0x5C4D6C is the delay slot of the loop's bnez
     * back-edge, so it runs before every body (corrected 2026-12-18; the
     * 8gAC reading put every entry on row 0, leaving rows 1..I empty). */
    cnt = 0;
    row = 0;
    for (i = 0; i < 500; i++) {
        e = dianzu + i * 20;
        if (e[0] == 0)
            break;
        row += 501;
        *(double*)((char*)a + (row + e[9]) * 8) = 1.0;    /* de−11344 = 1.0 */
        *(double*)((char*)b + 8 + cnt * 8) =
            *(double*)((char*)e + 16);            /* b_dbl[cnt+1] = anon+16/+20 */
        *(double*)((char*)a + (row + e[10]) * 8) = -1.0;  /* de+16416 */
        *(double*)((char*)a + (row + e[11]) * 8) =
            -*(double*)((char*)e + 8);            /* −dbl@(anon+8) — neg.d */
        cnt++;
    }
    I = cnt;

    /* PHASE 7 — the wire paint (0x5C4D70): rows (I+1)...; the bianliang_no
     * searches (the 501-bound paired walks) */
    row = I * 501;
    cnt = I;
    t7 = 0; t6 = 0;                   /* THE STALE-REGISTER STAND-IN
                                       * (the vendor's not-found path —
                                       * documented) */
    for (i = 0; i < 500; i++) {
        int* pp; int* pi; int c2;
        wb = dianxian + i * 212;
        if (wb[205] == 0)
            break;                    /* the mode — terminated */
        row += 501;                   /* BEFORE the paint (0x5C4DE0) */
        end1 = wb[2];                 /* wire.+8 */
        end2 = wb[3];                 /* wire.+12 */
        idx  = wb[207];               /* wire.+828 */
        /* the end1 search (0x5C4DE4): the value fields bianliang_no+12+8k vs
         * the id fields bianliang_no+8+8k */
        pp = (int*)((char*)bianliang_no + 12);
        pi = (int*)((char*)bianliang_no + 8);
        c2 = 1;
        for (;;) {
            int v0 = *pp;
            c2++;
            if (v0 == end1) { t7 = *pi; break; }
            pp += 2;
            if (c2 == 501) break;     /* the bound — not-found → t7 stale */
            pi += 2;
        }
        /* the end2 search (0x5C4E10) → t6 */
        pp = (int*)((char*)bianliang_no + 12);
        pi = (int*)((char*)bianliang_no + 8);
        c2 = 1;
        for (;;) {
            int v0 = *pp;
            c2++;
            if (v0 == end2) { t6 = *pi; break; }
            pp += 2;
            if (c2 == 501) break;
            pi += 2;
        }
        *(double*)((char*)a + (row + t7) * 8)  = 1.0;     /* the 8gAC pairing */
        *(double*)((char*)a + (row + idx) * 8) = -1e-08;
        *(double*)((char*)a + (row + t6) * 8)  = -1.0;
        cnt++;
    }
    I = cnt;

    /* PHASE 8 — the anon×wire matrix, the key anon.+24 (0x5C4E90) */
    row = I * 501;
    cnt = I;
    for (i = 0; i < 500; i++) {
        e = dianzu + i * 20;
        if (e[0] == 0)
            break;
        row += 501;                   /* BEFORE the paint (0x5C4EF0) */
        cnt++;
        for (k = 0; k < 500; k++) {
            wb = dianxian + k * 212;
            if (wb[205] == 0)
                break;                /* the mode — terminated */
            if (wb[2] == e[6])        /* end1 == anon.+24 */
                *(double*)((char*)a + (row + wb[207]) * 8) = 1.0;
            else if (wb[3] == e[6])   /* end2 == anon.+24 */
                *(double*)((char*)a + (row + wb[207]) * 8) = -1.0;
        }
        *(double*)((char*)a + (row + e[11]) * 8) = 1.0;   /* own: anon.+44 → 1.0 */
    }
    I = cnt;

    /* PHASE 9 — the MIRROR: the key anon.+28; the own entry → −1.0
     * (0x5C4F90) */
    row = I * 501;
    cnt = I;
    for (i = 0; i < 500; i++) {
        e = dianzu + i * 20;
        if (e[0] == 0)
            break;
        row += 501;
        cnt++;
        for (k = 0; k < 500; k++) {
            wb = dianxian + k * 212;
            if (wb[205] == 0)
                break;
            if (wb[2] == e[7])        /* end1 == anon.+28 */
                *(double*)((char*)a + (row + wb[207]) * 8) = 1.0;
            else if (wb[3] == e[7])   /* end2 == anon.+28 */
                *(double*)((char*)a + (row + wb[207]) * 8) = -1.0;
        }
        *(double*)((char*)a + (row + e[11]) * 8) = -1.0;  /* own → −1.0 */
    }
    I = cnt;

    /* THE TAIL (0x5C5090): the final 1.0 store + the conditional
     * zero loop (I >= 2 — the map had it REVERSED) */
    *(double*)((char*)a + I * 4008 + 8) = 1.0;
    if (I >= 2) {
        int* p = (int*)((char*)a + I * 4008 + 16);
        int c = 2, endv = I + 1;
        while (c != endv) {
            c++;
            p[0] = 0; p[1] = 0;
            p += 2;
        }
    }
    /* return — the vendor's v0 = 0 (move v0,zero @0x5C50F8); void here */
}
extern int answer[];    /* the 8gAB fwd — the definition sits in the
                           initGlobalVar-target block BELOW (the
                           fact_dcjdq pattern); write_answer reads the
                           answer_dbl[id] triples */
void write_answer()
{
    /* @0x5C515C (2108 B — DECODED 8gR, **REAL 8gAB** — the full
     * transcription; every field map RE-DERIVED from wans.txt (659
     * lines) per the decode-first discipline — **FOUR MORE MAP ERRORS
     * corrected**: (a) phase 1's index source is **wire.+828** (the
     * index field), NOT wire.+8 (end1); (b) phase 2's sub.d is
     * **pair1 − pair2** (answer[id1] − answer[id2]), NOT pair1 −
     * pair3; (c) phase 6 hdbzq has **8 terminals** (rec+96/108/112/
     * 124/128/140/144/156 — the 4 anon entries × 2 ids), NOT 4;
     * (d) phases 7-8 the meters have **4 terminals** each, NOT 3.
     * AND — phase 3's cursor a1 = **rec+8**, so the C block's
     * `288(a1)` = **rec+296/+300** (NOT rec+288/+292): the three
     * two_obj terminals write DISJOINT fields (A: 304/308, B: 288/292,
     * C: 296/300) — no overwrite.).
     *
     * THE SEMANTICS: **"rebuild the six fact arrays' terminal-point
     * pairs from dianzu's answer-derived values (the +48..+76
     * zone — phase 2's answer[3-id] triple + the sub.d) + the wires'
     * +832/+836 = answer_dbl[wire.+828]"** — the prelude's
     * state-writeback step (fact_to_obj reads the facts → anon;
     * write_answer writes anon → the facts — THE INVERSE).
     *
     * THE CONVENTION: plain C doubles (8gX/8gAA — the sub.d/mul.d
     * round-trip exactly); the answer's id×8 indexing = the double
     * view of answer (int[1002] = 501 doubles).
     *
     * THE MATCH CHAINS (phases 3-8): the vendor's bne/beq
     * fall-through chains are **INDEPENDENT TESTS** (the compiler's
     * layout of N ifs — a miss skips that store but still evaluates
     * the next test); each hit stores ONE double pair (the store pair
     * split around the test branch — the delay-slot store ALWAYS
     * fires). THE CURSORS: phase 3 a1 = rec+8; phases 4-6 a0 =
     * **rec+12** (the walker); phases 7-8 a0 = **rec+32** (the meter
     * flag offset). THE SCANS: the outer terminated ([flag] == 0 →
     * the next phase), the inner anon scans terminated (anon.+0 == 0
     * → the next record), bounded 500/500/200/50/50/50/200/200.
     *
     * PHASE 1 (0x5C5168): wire.+832/+836 = answer_dbl[wire.+828] —
     *   the terminated mode scan ([wire+820] == 0), ≤500.
     * PHASE 2 (0x5C51C8): anon's +48/+52 = answer_dbl[anon.+36],
     *   +56/+60 = answer_dbl[anon.+40], +64/+68 = answer_dbl[anon.+44],
     *   **+72/+76 = pair1 − pair2** (the sub.d) — the terminated scan,
     *   ≤500.
     * PHASE 3 (0x5C5258): fact_two_obj ← anon — THE 3 TERMINALS:
     *   [rec+36]==anon.+32 → rec+304/+308 = anon.+64/+68;
     *   [rec+28]==anon.+24 → rec+288/+292 = anon.+48/+52;
     *   [rec+32]==anon.+28 → rec+296/+300 = anon.+56/+60.
     * PHASE 4 (0x5C534C): fact_ddszkg ← anon — 4 TERMINALS:
     *   +24/+24 → rec+72/+76 = +48/+52; +36/+28 → rec+80/+84 =
     *   +56/+60; +52/+24 → rec+88/+92 = +48/+52; +56/+28 → rec+96/
     *   +100 = +56/+60.
     * PHASE 5 (0x5C5460): fact_dcjdq ← anon — 5 TERMINALS: +64/+32 →
     *   rec+128/+132 = +64/+68; +40/+24 → rec+96/+100 = +48/+52;
     *   +52/+28 → rec+104/+108 = +56/+60; +68/+24 → rec+112/+116 =
     *   +48/+52; +80/+28 → rec+120/+124 = +56/+60.
     * PHASE 6 (0x5C55A4): fact_hdbzq ← anon — **8 TERMINALS** (the 4
     *   anon entries × 2 ids — the +48/+52 and +56/+60 ALTERNATING):
     *   +96/+24 → rec+160/+164; +108/+28 → rec+168/+172; +112/+24 →
     *   rec+176/+180; +124/+28 → rec+184/+188; +128/+24 → rec+192/
     *   +196; +140/+28 → rec+200/+204; +144/+24 → rec+208/+212;
     *   +156/+28 → rec+216/+220.
     * PHASES 7-8 (0x5C5768/0x5C587C): fact_3_15vbiao /
     *   fact_06_3abiao ← anon — **4 TERMINALS** each (the 2 entries ×
     *   2 ids): +40/+24 → rec+88/+92 = +48/+52; +52/+28 → rec+96/
     *   +100 = +56/+60; +64/+24 → rec+104/+108; +76/+28 → rec+112/
     *   +116.
     *
     * THE RETURN: void (the single 0x5C5990 jr ra). */

    int i, id;
    int* w;                 /* the wire cursor (the wire+820 form) */
    int* r;                 /* the record cursor */
    int* a;                 /* the anon entry cursor */
    double *p1, *p2, *p3;

    /* PHASE 1 — wire.+832/+836 = answer_dbl[wire.+828] (0x5C5168):
     * the terminated mode scan */
    for (i = 0; i < 500; i++) {
        w = dianxian + i * 212 + 205;    /* the wire+820 cursor form */
        if (w[0] == 0)
            break;                        /* the mode — terminated */
        id = w[2];                        /* wire.+828 — THE INDEX (not +8!) */
        *(double*)((char*)w + 12) = *(double*)((char*)answer + id * 8);
    }

    /* PHASE 2 — the anon's +48..+76 ← the answer triple + the sub.d
     * (0x5C51C8): the terminated scan */
    for (i = 0; i < 500; i++) {
        a = dianzu + i * 20;
        if (a[0] == 0)
            break;                        /* the terminated scan */
        p1 = (double*)((char*)answer + a[9] * 8);    /* id1 = anon.+36 */
        p2 = (double*)((char*)answer + a[10] * 8);   /* id2 = anon.+40 */
        p3 = (double*)((char*)answer + a[11] * 8);   /* id3 = anon.+44 */
        *(double*)((char*)a + 48) = *p1;
        *(double*)((char*)a + 56) = *p2;
        *(double*)((char*)a + 64) = *p3;
        *(double*)((char*)a + 72) = *p1 - *p2;       /* sub.d — pair1 − pair2 */
    }

    /* PHASE 3 — fact_two_obj ← anon (0x5C5258): THE 3 TERMINALS
     * (the cursor a1 = rec+8; the independent tests) */
    for (i = 0; i < 200; i++) {
        r = fact_two_obj + 2 + i * 78;    /* the rec+8 cursor */
        if (r[0] == 0)
            break;                        /* [rec+8] — terminated */
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;                    /* the anon terminated */
            if (r[7] == a[8])             /* A: [rec+36] == anon.+32 */
                *(double*)((char*)r + 296) = *(double*)((char*)a + 64); /* 304/308 = +64/+68 */
            if (r[5] == a[6])             /* B: [rec+28] == anon.+24 */
                *(double*)((char*)r + 280) = *(double*)((char*)a + 48); /* 288/292 = +48/+52 */
            if (r[6] == a[7])             /* C: [rec+32] == anon.+28 */
                *(double*)((char*)r + 288) = *(double*)((char*)a + 56); /* 296/300 = +56/+60 */
        }
    }

    /* PHASE 4 — fact_ddszkg ← anon (0x5C534C): 4 TERMINALS (the
     * cursor a0 = rec+12 — the walker) */
    for (i = 0; i < 50; i++) {
        r = fact_ddszkg + 3 + i * 26;     /* the rec+12 cursor */
        if (r[0] == 0)
            break;
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;
            if (r[3] == a[6])             /* rec+24 vs anon.+24 */
                *(double*)((char*)r + 60) = *(double*)((char*)a + 48);  /* 72/76 = +48/+52 */
            if (r[6] == a[7])             /* rec+36 vs anon.+28 */
                *(double*)((char*)r + 68) = *(double*)((char*)a + 56);  /* 80/84 = +56/+60 */
            if (r[10] == a[6])            /* rec+52 vs anon.+24 */
                *(double*)((char*)r + 76) = *(double*)((char*)a + 48);  /* 88/92 = +48/+52 */
            if (r[11] == a[7])            /* rec+56 vs anon.+28 */
                *(double*)((char*)r + 84) = *(double*)((char*)a + 56);  /* 96/100 = +56/+60 */
        }
    }

    /* PHASE 5 — fact_dcjdq ← anon (0x5C5460): 5 TERMINALS */
    for (i = 0; i < 50; i++) {
        r = fact_dcjdq + 3 + i * 34;      /* the rec+12 cursor */
        if (r[0] == 0)
            break;
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;
            if (r[13] == a[8])            /* rec+64 vs anon.+32 */
                *(double*)((char*)r + 116) = *(double*)((char*)a + 64); /* 128/132 = +64/+68 */
            if (r[7] == a[6])             /* rec+40 vs anon.+24 */
                *(double*)((char*)r + 84) = *(double*)((char*)a + 48);  /* 96/100 = +48/+52 */
            if (r[10] == a[7])            /* rec+52 vs anon.+28 */
                *(double*)((char*)r + 92) = *(double*)((char*)a + 56);  /* 104/108 = +56/+60 */
            if (r[14] == a[6])            /* rec+68 vs anon.+24 */
                *(double*)((char*)r + 100) = *(double*)((char*)a + 48); /* 112/116 = +48/+52 */
            if (r[17] == a[7])            /* rec+80 vs anon.+28 */
                *(double*)((char*)r + 108) = *(double*)((char*)a + 56); /* 120/124 = +56/+60 */
        }
    }

    /* PHASE 6 — fact_hdbzq ← anon (0x5C55A4): **8 TERMINALS** (the 4
     * anon entries × 2 ids — the +48/+52 and +56/+60 ALTERNATING) */
    for (i = 0; i < 50; i++) {
        r = fact_hdbzq + 3 + i * 56;      /* the rec+12 cursor */
        if (r[0] == 0)
            break;
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;
            if (r[21] == a[6])            /* rec+96 vs anon.+24 */
                *(double*)((char*)r + 148) = *(double*)((char*)a + 48); /* 160/164 = +48/+52 */
            if (r[24] == a[7])            /* rec+108 vs anon.+28 */
                *(double*)((char*)r + 156) = *(double*)((char*)a + 56); /* 168/172 = +56/+60 */
            if (r[25] == a[6])            /* rec+112 vs anon.+24 */
                *(double*)((char*)r + 164) = *(double*)((char*)a + 48); /* 176/180 = +48/+52 */
            if (r[28] == a[7])            /* rec+124 vs anon.+28 */
                *(double*)((char*)r + 172) = *(double*)((char*)a + 56); /* 184/188 = +56/+60 */
            if (r[29] == a[6])            /* rec+128 vs anon.+24 */
                *(double*)((char*)r + 180) = *(double*)((char*)a + 48); /* 192/196 = +48/+52 */
            if (r[32] == a[7])            /* rec+140 vs anon.+28 */
                *(double*)((char*)r + 188) = *(double*)((char*)a + 56); /* 200/204 = +56/+60 */
            if (r[33] == a[6])            /* rec+144 vs anon.+24 */
                *(double*)((char*)r + 196) = *(double*)((char*)a + 48); /* 208/212 = +48/+52 */
            if (r[36] == a[7])            /* rec+156 vs anon.+28 */
                *(double*)((char*)r + 204) = *(double*)((char*)a + 56); /* 216/220 = +56/+60 */
        }
    }

    /* PHASE 7 — fact_3_15vbiao ← anon (0x5C5768): 4 TERMINALS (the
     * cursor a0 = rec+32 — the meter flag offset) */
    for (i = 0; i < 200; i++) {
        r = fact_3_15vbiao + 8 + i * 36;
        if (r[0] == 0)
            break;
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;
            if (r[2] == a[6])             /* rec+40 vs anon.+24 */
                *(double*)((char*)r + 56) = *(double*)((char*)a + 48);  /* 88/92 = +48/+52 */
            if (r[5] == a[7])             /* rec+52 vs anon.+28 */
                *(double*)((char*)r + 64) = *(double*)((char*)a + 56);  /* 96/100 = +56/+60 */
            if (r[8] == a[6])             /* rec+64 vs anon.+24 */
                *(double*)((char*)r + 72) = *(double*)((char*)a + 48);  /* 104/108 = +48/+52 */
            if (r[11] == a[7])            /* rec+76 vs anon.+28 */
                *(double*)((char*)r + 80) = *(double*)((char*)a + 56);  /* 112/116 = +56/+60 */
        }
    }

    /* PHASE 8 — fact_06_3abiao ← anon (0x5C587C — the IDENTICAL
     * shape, the vendor's duplicated code) */
    for (i = 0; i < 200; i++) {
        r = fact_06_3abiao + 8 + i * 36;
        if (r[0] == 0)
            break;
        for (a = dianzu; a != dianzu + 10000; a += 20) {
            if (a[0] == 0)
                break;
            if (r[2] == a[6])
                *(double*)((char*)r + 56) = *(double*)((char*)a + 48);
            if (r[5] == a[7])
                *(double*)((char*)r + 64) = *(double*)((char*)a + 56);
            if (r[8] == a[6])
                *(double*)((char*)r + 72) = *(double*)((char*)a + 48);
            if (r[11] == a[7])
                *(double*)((char*)r + 80) = *(double*)((char*)a + 56);
        }
    }
}
int make_dlk_apart()
{
    /* @0x5C7228 (176 B — DECODED REAL 8gM: THE MODE-3 WIRE REMOVER —
     * the doing()-prelude + the move* family's LAST step (after
     * write_answer, before redraw's tail). THE MACHINE (the s0 = i /
     * s1 = 847·i split — v0 = s3 + s1 + s0 = &dianxian[i], the 848i
     * across two registers): scan from wire 0; **mode ([w+820]) == 0
     * → RETURN** (the terminated-list end — NOT a skip); **mode != 3 →
     * i++**; **mode == 3 → [w+820] = 0 + deal_dianxian_data() + i
     * UNCHANGED** (the 0x5C7294/0x5C72A0 s0−1/+1 + the 0x5C72A4/0x5C72B4
     * s1∓847 net-zero pairs — the RE-VISIT of the same wire finds
     * mode == 0 → the loop EXITS). **SO: the function clears AT MOST
     * ONE mode-3 wire — the FIRST one — then returns** (the make_dlk_link
     * pair: link CREATES the mode-3 wires, apart removes the first —
     * the vendor's asymmetry, transcribed literally). (The 500-bound
     * (slti @0x5C7268/0x5C72A8) — the mode-3 path's re-check is
     * vacuous; the mode!=3 path's fires only if ALL 500 wires are
     * non-zero-mode.) */
    int i = 0;
    while (i < 500) {
        int* w = dianxian + i * 212;   /* the 848-B stride */
        int mode = w[205];             /* +820 */
        if (mode == 0)
            break;                     /* the terminated list — RETURN */
        if (mode == 3) {
            w[205] = 0;
            deal_dianxian_data();
            continue;                  /* i UNCHANGED — the re-visit
                                          finds mode == 0 → break */
        }
        i++;
    }
    return 0;
}

/* The initGlobalVar memset targets (the §38el blueprint — now NAMED): */
int answer[1002];    /* @0x9E95A0 (4008 B) */
int over[501];       /* @0x9E8DC8 (2004 B) */
int b[1002];         /* @0x9E7E20 (4008 B) — the §38eg NK2_HLS_fun "FP global" */
int a[500002];       /* @0x7FDA58 (2000008 B) — the big model array (the
                        §38eg I/J @0x7FDA50/54 sit just before it) */
/* The element types are GUESSES (int — the sizes are 4-divisible; the
 * memset doesn't care; the HLS/wire rounds will retype as needed). */

VLECanvasView::VLECanvasView(QWidget* parent, const char* name, uint wflags)
    : QWidget(parent, name, wflags),  /* @0x5596ac — the 3-param QWidget ctor */
      m_ptr208(0),     /* @0x55971c — in the init list: between the QPixmaps */
      m_bgFlag(0)      /* @0x559720    and VLEDraw's ctor (declaration order) */
{
    /* The member ctors run in declaration order (QPixmap×3 @+156/+172/+188,
     * VLEDraw @+216, NK2Mp3 @+524 — all automatic here). m_ptr204 and
     * m_timer are not zeroed: initUI() creates both QTimers before any use
     * (the old belt-and-braces zeroing removed 2026-12-18). */
    initUI();          /* @0x55975c→0x559208 */
}

VLECanvasView::~VLECanvasView()
{
    /* @0x525890 (608 B — DECODED): vptr re-store (automatic) → stop()
     * (@0x5258cc→0x525590) → delete the three heap pointers via vtable
     * slot 1 (D0): [+520] (@0x5258d4-4900 — the timer), [+204]
     * (@0x525904-4930), [+208] (@0x525934-4960) → free_all_data()
     * (@0x525964→0x58d420) → ~NK2Mp3(+524) (@0x52597c→0x4bd448) →
     * ~VLEDraw(+216) (@0x525994→0x567ecc) → ~QPixmap(+188/+172/+156) →
     * ~QWidget. Each pointer is deleted and cleared inside its null
     * check (completed 2026-12-18: +204 = the long-press QTimer, +208 =
     * the QPopupMenu; they were skipped while untyped). The member dtors
     * (m_mp3, m_draw, the QPixmaps) run automatically. */
    stop();
    if (m_timer) {
        delete m_timer;   /* @0x5258d4-4900 */
        m_timer = 0;
    }
    if (m_ptr204) {
        delete m_ptr204;  /* @0x525904-4930 */
        m_ptr204 = 0;
    }
    if (m_ptr208) {
        delete m_ptr208;  /* @0x525934-4960 */
        m_ptr208 = 0;
    }
    free_all_data();      /* @0x525964 */
}

void VLECanvasView::run()
{
    /* @0x5255b0 (32 B — EXACT): m_timer->start(50, FALSE) — the 50-ms
     * canvas tick (a1 = 50 @0x5255c4, a2 = 0 via the delay slot @0x5255cc
     * — QTimer::start(int msec, bool sshot = FALSE) — qtimer.h:55 — the
     * SAME pattern as NK2WaitDialog (8eU)). */
    m_timer->start(50, FALSE);
}

void VLECanvasView::stop()
{
    /* @0x525590 (32 B — EXACT): m_timer->stop() (tail jr — no null check;
     * the vendor relies on initUI having set the timer). */
    m_timer->stop();
}

void VLECanvasView::paintEvent(QPaintEvent*)
{
    /* @0x525d50 (196 B — DECODED): bitBlt(this, 0, 0, &m_screen, 0, 0, -1,
     * -1, Qt::CopyROP, FALSE) — the a0 = this+36 = the QPaintDevice
     * upcast (the MI — automatic); the stack args: sx = 0, sy = 0, sw = -1,
     * sh = -1 (@0x559... the [sp+16..36] stores @0x525d88-0x525d90), rop =
     * CopyROP (0), ignoreMask = FALSE (0). Then the back-buffer adoption:
     * if (!m_back.isNull()) m_screen = m_back — the machine check
     * ([pixmap+12] = data; [data+4] = w @0x525dac-0x525dcc) == the patched
     * isNull() (qpixmap.h:234: !data || data->w == 0) EXACTLY. Then
     * m_back.resize(0, 0) (the tail @0x525df4-0x525e0c — a0 = &m_back
     * @0x525df0) — the pending buffer cleared after the blit (the
     * double-buffer: m_screen = the screen image, m_back = pending). */
    bitBlt(this, 0, 0, &m_screen, 0, 0, -1, -1, Qt::CopyROP, FALSE);
    if (!m_back.isNull()) {
        m_screen = m_back;
        m_back.resize(0, 0);   /* inside the test, as in the vendor (2026-12-18) */
    }
}

void VLECanvasView::setBackgroundColor(const QColor& c)
{
    /* @0x526a64 (56 B — DECODED): m_bgFlag = 1 (@0x526a90); m_bgColor =
     * (c.rgb() | 0xff000000) & 0x00FFFFFF — the machine reads [c+4] =
     * QColor::rgbVal (qcolor.h private {uint pix@0; QRgb rgbVal@4}) and
     * applies the OR/AND pair that cancels (= rgbVal & 0xFFFFFF — the
     * literal kept); then the TAIL call redraw() (@0x526a88→0x525e14). */
    m_bgColor = c.rgb() & 0x00FFFFFF;
    m_bgFlag = 1;
    redraw();
}

QColor VLECanvasView::backgroundColor() const
{
    /* @0x5255d0 (72 B — DECODED, 8fC REAL): the BY-VALUE hider of
     * QWidget's const QColor& backgroundColor() const (qwidget.h:224 —
     * non-virtual — the Q_PROPERTY READ pair, qwidget.h:92). The sret
     * convention proves the by-value return: a0 = &ret (the caller's
     * slot), a1 = this → [this+608] = m_bgColor → the QColor(QRgb, uint)
     * ctor (qcolor.h:84 — pixel defaults 0xffffffff) called with
     * (m_bgColor, (uint)-1) — the default passed EXPLICITLY (@0x5255fc
     * li a2,-1) — literal kept; v0 = &ret (the sret epilogue). */
    return QColor(m_bgColor, (uint)-1);
}

/* stepRepaint (@0x5c2b6c 32 B) / adjustObject (@0x5c2b48 36 B) — the
 * SIGNALS THEMSELVES: the vendor's bodies ARE the moc-generated Qt2
 * activate calls (QObject::activate_signal(this, "stepRepaint()"
 * @0x5D3F5C / "adjustObject(int)" @0x5D3F48 — the a1 = the anchor 0x5D0000
 * + 16220/16200 via the delay slots). The skeleton's .moc include
 * generates the identical activate bodies from the signals: declarations —
 * NO cpp definitions here (they would collide with the moc-generated ones). */

/* ============================ THE STUBS ============================ */

void VLECanvasView::initGlobalVar()
{
    /* @0x525510 (128 B — DECODED, 8fC REAL): the four memsets zeroing the
     * canvas data model .bss globals (the §38el addresses — now NAMED):
     *   memset(answer, 0, 4008);   @0x9E95A0
     *   memset(over, 0, 2004);     @0x9E8DC8
     *   memset(b, 0, 4008);        @0x9E7E20 — the §38eg HLS FP global
     *   memset(a, 0, 2000008);     @0x7FDA58 — the big model array */
    memset(answer, 0, sizeof(answer));   /* 4008 */
    memset(over, 0, sizeof(over));       /* 2004 */
    memset(b, 0, sizeof(b));             /* 4008 */
    memset(a, 0, sizeof(a));             /* 2000008 */
}

void VLECanvasView::initUI()
{
    /* @0x559208 (1136 B — DECODED REAL 8fz: THE CONSTRUCTION TAIL — C1's
     * last call. THE MACHINE:
     * 1. setFixedSize(320, 214) (@0x559230).
     * 2. new_all_data() (@0x55924c — the FULL reset; the 8fy doc).
     * 3. THE obj/ PATH GLOBALS: QString tmp(PICS_PATH) (the copy-ctor
     *    @0x559264 from the [gp-26772]→0x648498 .bss global — EMPTY at
     *    startup, no writer found; read by vleXiangLabel::
     *    vlDrawBianZuXiang + vleYiBiao::C1 + vleYiBiaoPan::choiceType —
     *    the dialog classes); + QString::fromLatin1('obj/' @0x5CE1A8,
     *    -1); operator+=; then operator= into the [gp-25956]→0x6483B0
     *    .bss global (bitmap_path — loadOriginalImage's object-dir prefix —
     *    the 0x5549EC+ region reads it).
     * 4. show_sign = 0 (the 0x559368 DELAY SLOT — the compiler hoisted
     *    the [gp-21516]→0x7656E4 store into the QFont copy-ctor's delay
     *    slot; the source had it here — AFTER new_all_data (the reset
     *    reads the OLD show_sign — the hdbzq three-way, 8fy step 7) and
     *    BEFORE the font work).
     * 5. QFont f = font() (the copy-ctor from fnt@+104 — the
     *    initPopupMenu pattern); f.setPointSize(12) (@0x559374);
     *    setFont(f) — the VIRTUAL [vptr+92] call (@0x55938c — the same
     *    slot as initPopupMenu's).
     * 6. m_ptr204 (+204) = new QTimer(this, 0) — the operator new(44)
     *    @0x5593a4 + QTimer::QTimer(@0x5593c4, name=0); **m_ptr204
     *    NAMED: the QTimer***; connect(m_ptr204, '2timeout()'
     *    @0x5CCF48, this, '1procLongPress()' @0x5D1AEC).
     * 7. m_timer (+520) = new QTimer(this, 0) (new(44) @0x559404 + C1
     *    @0x559424); connect(m_timer, '2timeout()', this,
     *    **'1procTiming()' @0x5D1B00** — the procTiming slot
     *    (@0x558648, 3008 B — STUB)).
     * 8. connect(&m_draw (+216), **'2doing()' @0x5D1B10**, this,
     *    '1doing()' @0x5D1B1C) — VLEDraw's doing() signal (the vendor's
     *    VLEDraw::doing @0x5C3C88, 32 B — the moc emitter trampoline).
     * 9. setBackgroundMode(NoBackground) — the [vptr+76] virtual call
     *    (@0x55948c — slot 19; a1 = 2 = NoBackground — the qwidget.h:213
     *    enum: FixedColor=0, FixedPixmap=1, NoBackground=2).
     * 10. newProject() (@0x5594a4 — the 8fC/8fk REAL — which itself
     *     calls new_all_data → THE RESET RUNS TWICE at construction).
     * 11. QTimer::singleShot(50, this, '1loadOriginalImage()'
     *     @0x5D1B28) (@0x5594c0 — a0 = 50 via the delay slot).
     * 12. ~QFont(f); return.
     * THE CONNECT-STRING CONVENTION (the 8fz discovery): the vendor's
     * libqte uses the '1slot()'/'2signal()' PREFIXED strings in EVERY
     * connect (VLE/cas/alarmsetting all confirm); the vendor's moc
     * table is PLAIN ('procLongPress()' @0x5D3F7C) — so the runtime
     * lookup handles the prefix (QObject::normalizeSignalSlot
     * @0x29D9D4 in libqte is a NO-OP WRAPPER — it returns its input —
     * the prefix handling lives in the lookup). The skeleton's older
     * plain-string connects (nk2dialog/ctextedit/nk2spinbox…) predate
     * this discovery — documented, NOT churned (they match the table
     * format; the prefix is likely a table-selector). */
    setFixedSize(320, 214);
    new_all_data();
    bitmap_path = PICS_PATH + "obj/";
    show_sign = 0;
    QFont f = font();
    f.setPointSize(12);
    setFont(f);
    QTimer* t204 = new QTimer(this, 0);
    m_ptr204 = t204;                          /* +204 — the QTimer* */
    connect(t204, "2timeout()", this, "1procLongPress()");
    m_timer = new QTimer(this, 0);
    connect(m_timer, "2timeout()", this, "1procTiming()");
    connect(&m_draw, "2doing()", this, "1doing()");
    setBackgroundMode(NoBackground);
    newProject();
    QTimer::singleShot(50, this, "1loadOriginalImage()");
}

void VLECanvasView::newProject()
{
    /* @0x5268b0 (436 B — DECODED REAL 8fC + THE TAIL FILLED 8fk — THE
     * FULL MACHINE now): stop() → m_screen.resize(rect) — the rect =
     * the +76..+88 fields {left@76, top@80, right@84, bottom@88}
     * (w = right-left+1, h = bottom-top+1 — the offset cast: +76 is
     * inside the QWidget base region) → m_bgColor = 0xff7d7d7d (the
     * light-gray default @0x526924, [+608]) → **+576/+580 = 0** (the
     * 8fC comment's order: the stores come BEFORE the resizes) →
     * m_back.resize(0,0) → m_original.resize(0,0) → **+612 = 0** (THE
     * 8fC MISS — the machine's sw zero,612(s0) @0x526960 between
     * m_original.resize and free_all_data; fixed 8fk) → free_all_data()
     * → +601 BYTE = 0 (@0x526970) → new_all_data() (@0x5912d4 — the
     * stub). THE TAIL (8fk): jon = just_obj_no read BEFORE the call
     * (@0x52699c — the turnObject OPPOSITE order); w = dianxian +
     * jon*848; **dianxian_lian1 = 0** ([gp-32036] = slot 0x6449BC →
     * 0x648378); **auto_make_dotxy()** [STUB]; **dianxian[jon]+816 = 0**
     * (w[204] — the +816 field, NOT the +820/+824 pair); **m_original
     * .resize(0,0) AGAIN** (the second resize — a0 = s1 = this+188 in
     * the jalr's delay slot); **first_do = 1** ([gp-30136] = slot
     * 0x645128 → 0x648354); redraw(); **m_bgFlag = 0** (+212 — the
     * CLEAR, vs setBackgroundColor's 1); initGlobalVar(); run();
     * stepRepaint() (THE TAIL CALL — jr t9; the signal emit). */
    stop();
    {
        int* r = (int*)((char*)this + 76);   /* the rect {left, top, right, bottom} */
        m_screen.resize(r[2] - r[0] + 1, r[3] - r[1] + 1);
    }
    m_bgColor = 0xff7d7d7d;
    *(int*)(void*)&m_coords576[0] = 0;     /* +576 (the machine's order: before the resizes) */
    *(int*)(void*)&m_coords576[1] = 0;     /* +580 */
    m_back.resize(0, 0);
    m_original.resize(0, 0);
    *(int*)(void*)&m_reserved612 = 0;      /* +612 — THE 8fC MISS, fixed 8fk */
    free_all_data();
    ((char*)m_coords576)[25] = 0;          /* +601 — the byte store */
    new_all_data();
    /* THE TAIL (8fk): */
    {
        int jon = just_obj_no;
        dianxian_lian1 = 0;                /* [gp-32036] → 0x648378 */
        dianxian[jon * 212 + 204] = 0;     /* dianxian[jon]+816, before
                                              auto_make_dotxy (Ghidra) */
        auto_make_dotxy();
    }
    m_original.resize(0, 0);               /* the SECOND resize (the tail) */
    first_do = 1;                          /* [gp-30136] → 0x648354 */
    m_bgFlag = 0;                          /* +212 — BEFORE redraw: the vendor
                                              store is in redraw's delay slot
                                              (2026-12-18; ours cleared it after) */
    redraw();
    initGlobalVar();
    run();
    stepRepaint();                         /* the tail call — the signal */
}

void VLECanvasView::procLongPress()
{
    /* @0x547680 (884 B — DECODED REAL 8fp — the long-press menu handler).
     * THE MACHINE: adjustObject(adjust_key) (the direct member call —
     * the signal emit with the CURRENT key) → initPopupMenu() [STUB —
     * builds the menu at this+208] → **the +600 BYTE = 0**
     * (((char*)m_coords576)[24]) → QPoint pt(raw584+10, raw588+20) (the
     * touch point + the offsets) → id = m_ptr208->exec(pt,
     * 0) → **if (id >= 9) return** (slti 9) → the gp-relative JUMP TABLE
     * at de+8460 @0x5D210C (the 9 entries read programmatically):
     * - ID 0 → stop(); deleteObject() [STUB]; run()
     * - ID 1 → repairObject() (the 8fD REAL)
     * - ID 2 → procObjectAttribute() (§74)
     * - ID 3 → THE newProject-TAIL CLONE: jon = just_obj_no (read BEFORE
     *   auto_make_dotxy); w = dianxian + jon*848; dianxian_lian1 = 0;
     *   creat_key = 0; auto_make_dotxy() [STUB]; dianxian[jon]+816 = 0;
     *   m_original.resize(0,0); redraw()
     * - ID 4 → fact_two_obj[jon]+16 = 0; need_redo = 1; redraw();
     *   m_bgFlag = 1
     * - ID 5 → fact_ddszkg[jon]+20 = 1; need_redo = 1; redraw(); m_bgFlag = 1
     * - ID 6 → fact_ddszkg[jon]+20 = 2; need_redo = 1; redraw(); m_bgFlag = 1
     * - ID 7 → the adjust_key sub-switch: == 7 → fact_two_obj[jon]+16 = 1;
     *   == 71 → fact_ddszkg[jon]+20 = 0; else no write; then need_redo = 1;
     *   redraw(); m_bgFlag = 1
     * - ID 8 → turnObject() (the 8fj REAL)
     * THE COMMON TAIL (IDs 4-7): need_redo = 1 (the [gp-31264] → 0x6484CC
     * — the NEW global; the store is redraw's DELAY SLOT in the ID 4/5/6
     * paths, before the call in ID 7's); redraw(); m_bgFlag (this+212) = 1.
     * THE NEGATIVE-ID QUIRK (documented, NOT reproduced): the table's
     * indices -1/-2 (0x5D2108/0x5D2104) hold gp-relative offsets to
     * 0x543240 and index -3 to 0x5423E0 — BOTH INSIDE update_v
     * (@0x542114, 12604 B): the vendor's switch REACHES INTO update_v's
     * code for negative ids (the exec() cancel path?). Unreproducible
     * without the update_v decode — the C++ default falls through to
     * the return. THE DEPENDENCIES: all present (the initPopupMenu/
     * deleteObject/auto_make_dotxy STUBS are
     * name-matched; repairObject/turnObject/run/redraw/newProject-tail
     * are REAL; QPopupMenu::exec is Qt). */
    adjustObject(adjust_key);
    ((char*)m_coords576)[24] = 0;             /* +600 — before initPopupMenu */
    initPopupMenu();                          /* the STUB — the menu at this+208 */
    {
        int x = *(int*)(void*)&m_coords576[2];  /* +584 raw584 */
        int y = *(int*)(void*)&m_coords576[3];  /* +588 raw588 */
        QPoint pt(x + 10, y + 20);
        int id = m_ptr208->exec(pt, 0);
        if (id >= 9)
            return;
        switch (id) {
        case 0:
            stop();
            deleteObject();                   /* the STUB */
            run();
            break;
        case 1:
            repairObject();                   /* the 8fD REAL */
            break;
        case 2:
            procObjectAttribute();
            break;
        case 3: {
            /* THE newProject-TAIL CLONE (8fk's tail, inline) */
            int jon = just_obj_no;            /* read BEFORE the call */
            int* w = dianxian + jon * 212;    /* the 848-B stride */
            dianxian_lian1 = 0;
            creat_key = 0;
            auto_make_dotxy();                /* the STUB */
            w[204] = 0;                       /* dianxian[jon]+816 */
            m_original.resize(0, 0);
            redraw();
            break;
        }
        case 4: {
            int* e = (int*)((char*)fact_two_obj + just_obj_no * 312);
            e[4] = 0;                         /* +16 */
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        }
        case 5: {
            int* e = (int*)((char*)fact_ddszkg + just_obj_no * 104);
            e[5] = 1;                         /* +20 */
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        }
        case 6: {
            int* e = (int*)((char*)fact_ddszkg + just_obj_no * 104);
            e[5] = 2;                         /* +20 */
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        }
        case 7:
            if (adjust_key == 7) {
                int* e = (int*)((char*)fact_two_obj + just_obj_no * 312);
                e[4] = 1;                     /* +16 */
            } else if (adjust_key == 71) {
                int* e = (int*)((char*)fact_ddszkg + just_obj_no * 104);
                e[5] = 0;                     /* +20 */
            }
            need_redo = 1;
            redraw();
            m_bgFlag = 1;
            break;
        case 8:
            turnObject();                     /* the 8fj REAL */
            break;
        }
    }
}

/* The initPopupMenu label set (8fx — the ten GBK strings the vendor's
 * tr() calls point at; 闭合 @0x5D1044 IS THE TAIL of 向右闭合 @0x5D1040
 * — the vendor's string-sharing quirk, transcribed as its own literal): */
#define GBK_QUXIAO_MENU   "\xc8\xa1\xcf\xfb"           /* 取消 @0x5CDD28 */
#define GBK_SHANCHU_MENU  "\xc9\xbe\xb3\xfd"           /* 删除 @0x5CEC94 */
#define GBK_SHUXING_MENU  "\xca\xf4\xd0\xd4"           /* 属性 @0x5CDF2C */
#define GBK_DAKAI_MENU    "\xb4\xf2\xbf\xaa"           /* 打开 @0x5D0E24 */
#define GBK_XIUFU_MENU    "\xd0\xde\xb8\xb4"           /* 修复 @0x5D0E54 */
#define GBK_FANZHUAN_MENU "\xb7\xad\xd7\xaa"           /* 翻转 @0x5D0ECC */
#define GBK_DAKAIHEZI     "\xb4\xf2\xbf\xaa\xba\xd0\xd7\xd3" /* 打开盒子 @0x5D1028 */
#define GBK_XIANGZUOBIHE  "\xcf\xf2\xd7\xf3\xb1\xd5\xba\xcf" /* 向左闭合 @0x5D1034 */
#define GBK_XIANGYOUBIHE  "\xcf\xf2\xd3\xd2\xb1\xd5\xba\xcf" /* 向右闭合 @0x5D1040 */
#define GBK_BIHE_MENU     "\xb1\xd5\xba\xcf"           /* 闭合 @0x5D1044 (= the 向右闭合 tail!) */

void VLECanvasView::initPopupMenu()
{
    /* @0x528D2C (2824 B — DECODED REAL 8fx: THE LONG-PRESS MENU BUILDER —
     * procLongPress's ID-dispatch target. THE MACHINE:
     *
     * 1. THE MENU (@0x528D54): X = m_ptr208 (+208 — NOW NAMED: the
     *    QPopupMenu*, 244 B — new @0x5292F0: operator new(244) →
     *    QPopupMenu::QPopupMenu(X, this, 0) — parent = the canvas (a
     *    QWidget), name = 0). If X == 0: X = new QPopupMenu(this, 0);
     *    m_ptr208 = X (the 0x529340 delay slot); then **X->setFont
     *    (font())** — the DOUBLE-VIRTUAL-PATTERN @0x529324-529350:
     *    QFont tmp(sp+80) = QWidget::fnt (the inline font() @qwidget.h:732
     *    — the COPY-CTOR jalr t9 @0x52933c with a1 = this+104 = the
     *    BASE'S OWN fnt FIELD — the first "jalr s1" reading was a
     *    MISREAD: 0x0320F809 = jalr t9, t9 = _ZN5QFontC1ERKS_ loaded
     *    @0x529328); the second jalr t9 @0x52934c (t9 = s1 = [vptr+92]
     *    = the QPopupMenu::setFont VTABLE SLOT — QWidget::setFont IS
     *    virtual @qwidget.h:240, the vendor lib's old-ABI vtable has
     *    D1 @ _ZTV+8 so slot 23-from-D1 = setFont @0x52F84C) = the
     *    virtual dispatch; then ~QFont(tmp) @0x52935c.
     * 2. QMenuData::clear(X+188) @0x528D64 — **QPopupMenu : public
     *    QFrame, public QMenuData** (qpopupmenu.h:49 — the SECONDARY
     *    BASE at +188 — the _ZThn188_ destructor thunks in the vendor
     *    lib confirm it); qpopupmenu.h REDECLARES NO insertItem, so
     *    menu->insertItem resolves straight to QMenuData::insertItem
     *    (QString const&, int id, int index) — the vendor's direct
     *    _ZN9QMenuData... calls with a0 = X+188 match exactly.
     * 3. THE HAND-WRITTEN DISPATCH (@0x528D78-528DC8 — in order):
     *    a. dianxian_lian1 (@0x648378) == 1 → insertItem(取消, 3, -1)
     *       → RETURN (the wire-drawing mode's only item).
     *    b. adjust_key (@0x7656EC) == 2000 → insertItem(打开盒子, 0, -1)
     *       → RETURN (the HeiHeZi's only item).
     *    c. adjust_key == 7 → e = &fact_two_obj[just_obj_no (@0x7656F4)]
     *       (the 312-B stride); **e[4] (+16) == 1 → insertItem(闭合, 4)
     *       ELSE insertItem(打开, 7)** — the switch-state item.
     *    d. adjust_key == 71 → e = &fact_ddszkg[just_obj_no] (the 104-B
     *       stride); v = e[5] (+20): v == 0 → 向左闭合(5) + 向右闭合(6);
     *       v == 1 → 打开(7) + 向右闭合(6); ELSE → 打开(7) + 向左闭合(5).
     *    e. Then, for every key, switch (adjust_key): the 84-entry
     *       jump table @0x5D1D40 (unsigned < 84) has two targets: the
     *       翻转(8) block for {1,2,6,7,8,13,14,21..25,61,62,82,83},
     *       which FALLS THROUGH (bnez @0x52915c → 0x528dd0) into the
     *       删除(0) block, the default. So every object gets 删除
     *       (corrected 2026-12-18; the old reading had 翻转 types
     *       without 删除). 7 → [打开|闭合, 翻转, 删除]; 71 → [the two
     *       ddszkg items, 删除].
     * 4. THE TAIL:
     *    a. adjust_key == 6 || == 8 → insertItem(修复, 1, -1).
     *    b. 属性(2) unless the key is -1, 7, 54, 71, 82..85, 94, 2000 or
     *       4000 (a switch's decision tree; corrected 2026-12-18 — the
     *       delay-slot values slti v0,v1,82 @0x528e50/0x529008 and
     *       li v0,54 @0x528f24 are live comparison operands, not dead
     *       stores).
     *    THE DEAD BRANCH @0x52946C ("beq v1,v0" with v0 = the slti-8
     *    result 0 while v1 ≥ 8 — never taken) + the dead "slti 82"
     *    @0x528E50 — vendor/compiler artifacts, documented not
     *    reproduced.
     * 6. THE QString DANCE: every insertItem(tr(...)) — tr's temp
     *    QString (refcount 1) → insertItem refs it (→ 2) → ~QString
     *    (→ 1 ≠ 0 → the bnez "keep" branch — the deleteSelf/null-data
     *    branches are the compiler's full destructor inlining, live
     *    only if the menu did NOT ref). The C++ statement form
     *    reproduces it exactly.
     *
     * THE PER-TYPE MENU SUMMARY (the behavioral contract):
     *   dianxian_lian1 == 1:            [取消]
     *   adjust_key == 2000:             [打开盒子]
     *   7:   two_obj[just_obj_no].f16:  [打开|闭合, 翻转, 删除]
     *   71:  ddszkg[just_obj_no].f20:   [向左闭合+向右闭合 | 打开+向右闭合
     *                                    | 打开+向左闭合, 删除]
     *   {1,2,6,7,8,13,14,21-25,61,62,82,83}: [翻转, 删除] (+修复+属性 for
     *        6/8)
     *   other < 84:                     [删除] (+属性 unless 0... no:
     *        0 gets 属性 — [删除, 属性])
     *   -1:                             [删除]
     *   84/85:                          [删除, 属性]
     *   94/4000 (and 2000 defensively): [删除]
     *   other ≥ 86:                     [删除, 属性] */
    QPopupMenu* menu = m_ptr208;   /* +208 — the QPopupMenu* */
    if (!menu) {
        menu = new QPopupMenu(this, 0);
        m_ptr208 = menu;
        menu->setFont(font());   /* the fnt(+104) temp — the virtual setFont */
    }
    menu->clear();               /* QMenuData::clear — the +188 secondary base */

    if (dianxian_lian1 == 1) {
        menu->insertItem(tr(GBK_QUXIAO_MENU), 3, -1);
        return;
    }
    if (adjust_key == 2000) {
        menu->insertItem(tr(GBK_DAKAIHEZI), 0, -1);
        return;
    }
    if (adjust_key == 7) {
        int* e = (int*)((char*)fact_two_obj + just_obj_no * 312);
        if (e[4] == 1)           /* the +16 state field: 1 → 闭合 */
            menu->insertItem(tr(GBK_BIHE_MENU), 4, -1);
        else
            menu->insertItem(tr(GBK_DAKAI_MENU), 7, -1);
    } else if (adjust_key == 71) {
        int* e = (int*)((char*)fact_ddszkg + just_obj_no * 104);
        int v = e[5];            /* the +20 state field */
        if (v == 0) {
            menu->insertItem(tr(GBK_XIANGZUOBIHE), 5, -1);
            menu->insertItem(tr(GBK_XIANGYOUBIHE), 6, -1);
        } else if (v == 1) {
            menu->insertItem(tr(GBK_DAKAI_MENU), 7, -1);
            menu->insertItem(tr(GBK_XIANGYOUBIHE), 6, -1);
        } else {
            menu->insertItem(tr(GBK_DAKAI_MENU), 7, -1);
            menu->insertItem(tr(GBK_XIANGZUOBIHE), 5, -1);
        }
    }
    /* The jump table @0x5d1d40 (84 entries, objdump 2026-12-18): the
     * 翻转 cases FALL THROUGH into 删除, so every object gets 删除.
     * Ours broke after 翻转 (those types had no delete item) and
     * special-cased 删除 for 7/71. */
    switch (adjust_key) {
    case 1: case 2: case 6: case 7: case 8:
    case 13: case 14: case 21: case 22: case 23:
    case 24: case 25: case 61: case 62: case 82:
    case 83:
        menu->insertItem(tr(GBK_FANZHUAN_MENU), 8, -1);
        /* fall through */
    default:
        menu->insertItem(tr(GBK_SHANCHU_MENU), 0, -1);
    }

    if (adjust_key == 6 || adjust_key == 8)
        menu->insertItem(tr(GBK_XIUFU_MENU), 1, -1);
    /* No 属性 for these keys (objdump, 2026-12-18): the decision tree's
     * delay-slot values (slti v0,v1,82 @0x528e50/0x529008, li v0,54
     * @0x528f24) were read as dead before, which gave 54, 71 and
     * 82..85 a 属性 item the vendor never adds. */
    switch (adjust_key) {
    case -1: case 7: case 54: case 71:
    case 82: case 83: case 84: case 85:
    case 94: case 2000: case 4000:
        break;
    default:
        menu->insertItem(tr(GBK_SHUXING_MENU), 2, -1);
    }
}

/* deal_dianxian_data — @0x5C6678 (536 B) — STUB (the 8gL: the wire
 * data deleter — deleteObject calls it ×7 (the per-path wire cleanup:
 * 0x5455D8/0x545E74/0x545FD0/0x546D1C/0x546D88/0x5474F4/0x54765C) +
 * make_dlk_apart (the REAL mode-3 path) + the 8gAF deal_* wire scans
 * (ddszkg/meters ×1, hdbzq ×3)). **THE 8gAF FULL DECODE (comment-only
 * — the refcount machinery's dependencies)**:
 * (0) THE PREAMBLE: s5 = [gp−24332] ([0x6467D4] — **the shared-null
 *     slot pointer: 0 IN THE FILE, no relocs, no code stores — an
 *     EXTERNAL (runtime-linker?) init; the NK2Window D0/D1 destructors
 *     (@0x438654+) read the same slot**); s3 = [s5] (the object);
 *     s3 == 0 → s3 = FACTORY ([gp−25000] = stub 0x5C9940, **selector
 *     t8 = 1850**); then the protect-increment: [s3] = [s3]+1 (the
 *     0x5C66D8 delay).
 * (1) THE WIRE COMPACTION: the scan for the FIRST mode == 0 wire (the
 *     bound: a0 == 499 → NO compaction — **wire 499 never tested, the
 *     off-by-one quirk**); on the match (index a2): the loop (s2 =
 *     a2+1): **f(matched, next) FIRST** (QString::operator= — the +0
 *     name), then the copy: matched+4/+8/+12 ← next (the sentinel/
 *     end1/end2), the points +16..+815 ← next (the 50 16-B pairs),
 *     +816..+828 ← next (count/mode/counter/index), dbl@832..+844 ←
 *     next (2 doubles); the gate s2 < 499 (a2 = s2 via the 0x5C67F0
 *     delay) → wires matched..498 ← matched+1..499 (**wire 499 STALE**
 *     — the family quirk).
 * (2) THE REF-COUNT EPILOGUE: [s3] = [s3]−1; **!= 0 → RETURN**; == 0 →
 *     [s3] = 0; if s3 == [s5] → [s5] = 0 (the 0x5C6870 delay) → the
 *     TAIL CALL: DESTRUCTOR ([gp−25424] = stub 0x5C9A90, **selector
 *     t8 = 1744**)(s3).
 * WHY COMMENT-ONLY: the factory/destructor are the .MIPS.stubs
 * dispatchers (the f mechanism — selectors 1850/1744 — runtime-
 * resolved, the targets unknown from the file) + the shared-null slot
 * is externally initialized. The compaction itself is fully decoded
 * above (the REAL lands with the refcount resolution). */
void deal_dianxian_data()
{
    /* @0x5C6678 (536 B) — STUB (the 8gAF decode above). */
}

/* ================= THE deal_* FAMILY (the 8gAE discovery) ================
 * The dynsym (the binary keeps its .dynsym!) names TEN deal_* functions —
 * the ARRAY-COMPACTION SUBSYSTEM (the deleteObject family's record
 * removers): deal_fact_dcjdq_data @0x5C5AF4 (456 B), deal_heihezi_data
 * @0x5C5CBC (232 B), deal_dianxian_data @0x5C6678 (536 B — the 8gL stub
 * above), deal_fact_06_3abiao_data @0x5C6890 (568 B),
 * deal_fact_3_15vbiao_data @0x5C6AC8 (568 B), deal_fact_hdbzq_data
 * @0x5C6D00 (792 B), deal_fact_ddszkg_data @0x5C7018 (528 B),
 * deal_pic_data @0x58D2FC (288 B), deal_fact_two_obj_data @0x58D958
 * (740 B), deal_zhu_shi_s_data @0x5C82A8 (700 B). (**THE 8gAG SIZE
 * NOTE**: the dynsym sizes are ±4-off (pic: 292 vs the actual 288) —
 * the "overlap" worry was the size noise; the real layout: pic
 * 0x58D2FC-0x58D41C → **free_all_data 0x58D420-0x58D53C (284 B — the
 * 8fs REAL)** → **THE ANON FUNCTION 0x58D53C-0x58D957 (1052 B — no
 * dynsym entry)** → two_obj 0x58D958 → loadFactImage 0x58DC40.
 *
 * **THE ANON FUNCTION (0x58D53C — the 8gAG discovery, 1052 B, no name
 * — documented, NOT stubbed)**: the compaction of the PARALLEL PAIR —
 * the 9×384-B record array @**0x7FBBA8** ([gp−25260] — right after
 * fact_06_3abiao's end; the flag = [rec+68]; the records carry the
 * QStrings at +48/+56/+128..+147 (5×)/+148..+167 (5×) + the doubles
 * @0/8/16/20/24/28 + the bytes 44/45/52/60 + the 16-B blocks
 * +192/+232/+296/+336 + the words) AND **fun_graph_map** ([gp−31260] =
 * 0x6488E0 — the 8fs REAL's 10 QImage* slots; the scan uses 9). THE
 * MACHINE: the scan for the first [rec+68] == 0 (9 entries) → free
 * fun_graph_map[s0] (f1/f2 = the QImage delete) + clear → the shift
 * loop (recs s0..7 ← recs s0+1..8 — the 384-B copy with the TEN
 * QString::operator= calls + fun_graph_map[s0] = fun_graph_map[s0+1];
 * the slti-9 bound). **NO GOT REFS — the callers use direct jal (or it
 * is unreachable)** — the identity (fun_graph records? 9 instruments?)
 * unconfirmed; the array undeclared in the skeleton → documented, not
 * stubbed. The f1/f2 selectors: 1303 (~QImage) / 60 (operator delete)
 * — **THE 8fs RESOLUTION** (free_all_data's doc).
 *
 * THE f-DISPATCHER MECHANISM (the 8gAE analysis — **the target
 * RESOLVED: QString::operator= (8ft/8gAF)**; the dianxian/zhu_shi
 * blockers are the OTHER stubs): every
 * deal_* loads [gp−26524] = [0x645F44] (a .got slot) = **0x5C9E50 = a
 * .MIPS.stubs stub** (the region 0x5C8730-0x5CB2C0 = 696 stubs, ALL
 * reading the SAME GOT slot [gp−32752] = [0x6446F0] = GOT[0]):
 *     lw t9,-32752(gp)   ; t9 = [GOT0]
 *     move t7,ra         ; **THE RETURN ADDRESS IN t7** (the custom ABI!)
 *     jalr t9
 *     li t8,N            ; **THE SELECTOR IN t8** (= **1469** for the
 *                        ;  whole deal family — dcjdq AND heuhezi load
 *                        ;  the SAME slot → the SAME stub → 1469)
 * The callee receives (a0, a1 = the args, t7 = the return address,
 * t8 = the selector). GOT[0] = 0 IN THE FILE, **ZERO relocations over
 * the whole .got** (0x6446F0-0x6479FC — fully link-time resolved), and
 * **NO code stores to GOT[0]** (the full-text scan: 0 hits) → the
 * target is resolved at RUNTIME by a mechanism EXTERNAL to the binary
 * (the **.rld_map** section @0x6446E0 hints at a run-time linker).
 * **THE TARGET — RESOLVED BY 8ft**: the f call = **QString::
 * operator=** — deal_heihezi_data (@0x5C5CBC) is ALREADY REAL (8ft,
 * line ~562): its +24 QString via the direct Qt assignment
 * `*(QString*)(dst+6) = *(QString*)(src+6)` — the C-level
 * transcription of the f(dst+24, src+24) call. (If GOT[0] were 0 at
 * runtime, EVERY dcjdq/heuhezi deletion would crash — impossible for
 * a shipping app → it IS non-zero at runtime → operator=.) The
 * selectors span 23..3177 (696 stubs — the dispatcher's operation
 * IDs; 1469 = the deal-pair QString-assign operation).
 *
 * THE 8gR REFINEMENT: the 8gR note's "the operator= sites belong to
 * deal_fact_dcjdq_data" — those sites ARE the f-stub calls (= the
 * QString::operator= via the runtime dispatcher — the 8ft resolution
 * above), NOT direct QString calls in the vendor's machine. */

/* deal_fact_dcjdq_data — @0x5C5AF4 (456 B per dynsym) — **8gAE REAL**:
 * the **dcjdq ARRAY COMPACTION** handler — deleteObject's dcjdq-
 * deletion path calls it. THE MACHINE (the full re-derivation):
 * - THE SCAN: the walker v1 = fact_dcjdq+12; per record the flag =
 *   [rec+12]: flag != 0 → SKIP (s0++, a1 += 136, a0 += 136; s0 == 50 →
 *   the epilogue); flag == 0 → (v1 += 136 delay) s0 >= 49 → the
 *   epilogue; else THE COMPACTION LOOP at s2 = rec_s0 (the first
 *   inactive), s3 = rec_{s0+1}:
 *     **f(s2, s3) FIRST** (the 0x5C5B78 — call-THEN-copy — **THE ORDER
 *     ASYMMETRY vs heuhezi** (copy-then-call)); f = the +0 QString via
 *     QString::operator= (the 8ft resolution — **dcjdq's +0..+3 = the
 *     QString field**: NOT copied by the word loop + f's target);
 *     the copy rec_{j+1} → rec_j: **+4..+132 ← the next record's
 *     +4..+132** (the 33 words — the 19 ints +4/../+92 + the 7 doubles
 *     @+24/+32/+96/+104/+112/+120/+128 — transcribed as the WORD
 *     copies (bit-exact; the vendor's swc1 pairs));
 *     s2/s3 += 136; the counter: slti(s0,49) @0x5C5C44 (the 0/1 flag
 *     trick — the a2 = s0 save + the s0 = a2+1 delay restore) → the
 *     loop while counter < 49.
 *   THE NET: recs k..48 ← recs k+1..49; **rec_49 STALE (never
 *   cleared — the vendor quirk** — the old rec_49 duplicated; the same
 *   quirk as heuhezi's rec_99).
 * - THE CALLER: **deleteObject @0x547614-0x54763c**: a0 = &just_obj_no
 *   ([gp−26912] = [0x645DC0] = 0x7656F4 ✓); v0 = s3 + just_obj_no×136;
 *   jalr deal_fact_dcjdq_data; **the delay slot: [v0+12] = 0** (the
 *   flag-clear of the doomed record — THEN the compaction). */
void deal_fact_dcjdq_data()
{
    int i = 0;
    /* (1) THE SCAN — the first free slot (the walker @+12; flag = [rec+12]) */
    for (;;) {
        if (((int*)((char*)fact_dcjdq + i * 136))[3] != 0) {
            i++;
            if (i == 50)
                return;              /* all full → no compaction */
        } else {
            break;                   /* the free slot found */
        }
    }
    if (i >= 49)
        return;                      /* the slti-49 gate */
    /* (2) THE COMPACTION — e_k = e_k+1 for k = i..48: the f (+0
     * QString) FIRST, then the 33 words +4..+132 */
    for (int k = i; k < 49; k++) {
        int* dst = (int*)((char*)fact_dcjdq + k * 136);
        int* src = dst + 34;         /* +136 — the next record */
        *(QString*)(void*)dst = *(QString*)(void*)src;  /* f: the +0 QString */
        for (int j = 1; j <= 33; j++)
            dst[j] = src[j];         /* +4..+132 — the 33 words (bit-exact) */
    }
}

/* deal_heihezi_data — @0x5C5CBC (232 B) — **ALREADY REAL (8ft)** (the
 * line ~562 definition above — the compaction + the +24 QString via
 * QString::operator=); **the 8gAE FIX**: its scan indexed the WORD i
 * instead of the entry (heihezi[i] → heihezi[i*7] — the flat int[700]
 * declaration). THE CALLERS: **vleInputPassword::clieckOk @0x49C614**
 * (the typo'd "clieckOk" — the password dialog's OK — the
 * openHeiHeZi BLOCKER's class!) + **VLECanvasView::openHeiHeZi
 * @0x525448**. THE ORDER ASYMMETRY vs dcjdq: heuhezi = copy-THEN-call
 * (f sees the POST-copy rec); dcjdq = call-THEN-copy. */

/* THE 8gAF REALs — the four remaining fact-array handlers (the shapes
 * re-derived from dfd2.txt, 759 lines). THE SHARED SHAPE:
 * (1) THE SCAN — the first free slot (the per-array flag + bound);
 * (2) THE WIRE SCAN — the hole record's **E1 second endpoint id**
 *     (ddszkg +36 / the meters +52 / hdbzq +108 — fact_to_obj's E1
 *     +28 field) vs **wire.+8 (end1)**: the match → deal_dianxian_data()
 *     + [wire+820] = 0 (the vendor's delay-slot mode clear) — **the
 *     object's deletion also deletes its connected wire** (hdbzq:
 *     **THREE× the call+clear — the vendor quirk**); the terminated
 *     wire scan (mode == 0 ends, ≤500);
 * (3) THE COMPACTION — recs i..N−2 ← recs i+1..N−1 (**the last slot
 *     STALE — never cleared, the vendor quirk**): **f(rec_j, rec_{j+1})
 *     FIRST** (= QString::operator= at the +0 name — the 8ft
 *     resolution), then the word copies **with the per-array EXCLUSIONS**
 *     (dcjdq: words 1..33; ddszkg: 1..25 — none; **the meters: word 3
 *     (+12..+15) NOT copied**; **hdbzq: word 5 (+20..+23) NOT copied**;
 *     heuhezi: words 0..5, f at +24, copy-then-call; dcjdq: 1..33).
 * The gates: dcjdq/hdbzq/ddszkg slti-49 (+ the 50/49 scan bounds); the
 * meters: the 199 scan bound (no extra gate — i ≤ 198 guaranteed). */

/* deal_fact_06_3abiao_data — @0x5C6890 (568 B) — 8gAF REAL: the meter
 * compaction (the flag @+32; the hole's +52 wire match; the words
 * 1/2/4..35 — word 3 excluded). THE MIRROR of deal_fact_3_15vbiao_data
 * (the vendor's duplicated code — the two meters' siblings). */
void deal_fact_06_3abiao_data()
{
    int i = 0;
    /* (1) THE SCAN — the first free slot (flag = [rec+32], bound 199) */
    for (;;) {
        if (((int*)((char*)fact_06_3abiao + i * 144))[8] != 0) {
            i++;
            if (i == 199)
                return;              /* all full → no compaction */
        } else {
            break;                   /* the free slot found */
        }
    }
    /* (2) THE WIRE SCAN — the hole's +52 (E1's second id) vs wire.+8 */
    {
        int hole_id = ((int*)((char*)fact_06_3abiao + i * 144))[13];
        int w;
        for (w = 0; w < 500; w++) {
            int* wire = dianxian + w * 212;   /* 848-B records (was 212 B, 2026-12-18) */
            if (wire[205] == 0)
                break;               /* the mode — terminated */
            if (wire[2] == hole_id) {
                wire[205] = 0;       /* the +820 clear — in the jalr delay
                                      * slot, so BEFORE the call (2026-12-18) */
                deal_dianxian_data();
                break;
            }
        }
    }
    /* (3) THE COMPACTION — recs i..198 ← recs i+1..199 (rec_199 STALE):
     * f FIRST, then the words 1/2/4..35 (word 3 (+12..+15) NOT copied —
     * the vendor quirk) */
    for (int k = i; k < 199; k++) {
        int* dst = (int*)((char*)fact_06_3abiao + k * 144);
        int* src = dst + 36;         /* +144 — the next record */
        *(QString*)(void*)dst = *(QString*)(void*)src;  /* f: the +0 name */
        dst[1] = src[1];             /* +4 */
        dst[2] = src[2];             /* +8 */
        /* dst[3] (+12..+15) — NOT copied (the vendor quirk) */
        for (int j = 4; j <= 35; j++)
            dst[j] = src[j];         /* +16..+143 */
    }
}

/* deal_fact_3_15vbiao_data — @0x5C6AC8 (568 B) — 8gAF REAL: the meter
 * compaction (the IDENTICAL shape — the vendor's duplicated code). */
void deal_fact_3_15vbiao_data()
{
    int i = 0;
    for (;;) {
        if (((int*)((char*)fact_3_15vbiao + i * 144))[8] != 0) {
            i++;
            if (i == 199)
                return;
        } else {
            break;
        }
    }
    {
        int hole_id = ((int*)((char*)fact_3_15vbiao + i * 144))[13];
        int w;
        for (w = 0; w < 500; w++) {
            int* wire = dianxian + w * 212;   /* 848-B records (was 212 B, 2026-12-18) */
            if (wire[205] == 0)
                break;
            if (wire[2] == hole_id) {
                wire[205] = 0;
                deal_dianxian_data();
                break;
            }
        }
    }
    for (int k = i; k < 199; k++) {
        int* dst = (int*)((char*)fact_3_15vbiao + k * 144);
        int* src = dst + 36;
        *(QString*)(void*)dst = *(QString*)(void*)src;
        dst[1] = src[1];
        dst[2] = src[2];
        for (int j = 4; j <= 35; j++)
            dst[j] = src[j];
    }
}

/* deal_fact_hdbzq_data — @0x5C6D00 (792 B) — 8gAF REAL: the hdbzq
 * compaction (the flag @+12, the 50/49 gates; the hole's **+108** wire
 * match → **THREE× deal_dianxian_data + mode clear — the vendor
 * quirk**; the words 1..4 + 6..55 — **word 5 (+20..+23) NOT copied** —
 * the vendor quirk; recs i..48 ← recs i+1..49, rec_49 STALE). */
void deal_fact_hdbzq_data()
{
    int i = 0;
    /* (1) THE SCAN — the first free slot (flag = [rec+12], bound 50) */
    for (;;) {
        if (((int*)((char*)fact_hdbzq + i * 224))[3] != 0) {
            i++;
            if (i == 50)
                return;
        } else {
            break;
        }
    }
    /* (2) THE WIRE SCAN — the hole's +108 vs wire.+8; the match →
     * THREE× the call+clear (the 0x5C6FC4-0x5C7008 blocks) */
    {
        int hole_id = ((int*)((char*)fact_hdbzq + i * 224))[27];
        int w;
        for (w = 0; w < 500; w++) {
            int* wire = dianxian + w * 212;   /* 848-B records (was 212 B, 2026-12-18) */
            if (wire[205] == 0)
                break;
            if (wire[2] == hole_id) {
                wire[205] = 0;
                deal_dianxian_data();
                wire[205] = 0;
                deal_dianxian_data();
                wire[205] = 0;
                deal_dianxian_data();
                break;
            }
        }
    }
    /* (3) THE COMPACTION — the slti-49 gate; recs i..48 ← recs i+1..49
     * (rec_49 STALE): f FIRST, then the words 1..4 + 6..55 (word 5
     * (+20..+23) NOT copied — the vendor quirk) */
    if (i < 49) {
        for (int k = i; k < 49; k++) {
            int* dst = (int*)((char*)fact_hdbzq + k * 224);
            int* src = dst + 56;     /* +224 — the next record */
            *(QString*)(void*)dst = *(QString*)(void*)src;  /* f: the +0 name */
            dst[1] = src[1];         /* +4 */
            dst[2] = src[2];         /* +8 */
            dst[3] = src[3];         /* +12 */
            dst[4] = src[4];         /* +16 */
            /* dst[5] (+20..+23) — NOT copied (the vendor quirk) */
            for (int j = 6; j <= 55; j++)
                dst[j] = src[j];     /* +24..+220 */
        }
    }
}

/* deal_fact_ddszkg_data — @0x5C7018 (528 B) — 8gAF REAL: the ddszkg
 * compaction (the flag @+12, the 50/49 gates; the hole's **+36** wire
 * match → ONE× the call+clear; the words 1..25 — **no gaps** (the
 * entire record except the +0..+3 QString); recs i..48 ← recs i+1..49,
 * rec_49 STALE). */
void deal_fact_ddszkg_data()
{
    int i = 0;
    /* (1) THE SCAN — the first free slot (flag = [rec+12], bound 50) */
    for (;;) {
        if (((int*)((char*)fact_ddszkg + i * 104))[3] != 0) {
            i++;
            if (i == 50)
                return;
        } else {
            break;
        }
    }
    /* (2) THE WIRE SCAN — the hole's +36 vs wire.+8 */
    {
        int hole_id = ((int*)((char*)fact_ddszkg + i * 104))[9];
        int w;
        for (w = 0; w < 500; w++) {
            int* wire = dianxian + w * 212;   /* 848-B records (was 212 B, 2026-12-18) */
            if (wire[205] == 0)
                break;
            if (wire[2] == hole_id) {
                wire[205] = 0;
                deal_dianxian_data();
                break;
            }
        }
    }
    /* (3) THE COMPACTION — the slti-49 gate; recs i..48 ← recs i+1..49
     * (rec_49 STALE): f FIRST, then ALL the words 1..25 (+4..+103) */
    if (i < 49) {
        for (int k = i; k < 49; k++) {
            int* dst = (int*)((char*)fact_ddszkg + k * 104);
            int* src = dst + 26;     /* +104 — the next record */
            *(QString*)(void*)dst = *(QString*)(void*)src;  /* f: the +0 name */
            for (int j = 1; j <= 25; j++)
                dst[j] = src[j];     /* +4..+103 — no gaps */
        }
    }
}

/* deal_pic_data — @0x58D2FC (288 B — the dynsym's 292 is ±4-off) —
 * **8gAG REAL**: the pic compaction. THE MACHINE: (1) THE SCAN — the
 * first free slot (flag = [rec+12] — **the B-ptr field**; bound 200 —
 * ALL 200 records tested, unlike the meters' 199); (2) THE HOLE FREE —
 * the P QImage* ([rec+0] — **the 8fs f1/f2 resolution: f1 = ~QImage
 * (stub selector 1303), f2 = operator delete (stub selector 60) — the
 * C++ delete does both**): delete + clear [rec+0]; (3) THE
 * COMPACTION — rec_{k+1} → rec_k (the 16-B copy — **the lwl/lwr pairs
 * = the PLAIN copy (the 8gAG lwlprobe: net dst = src verified)**),
 * while the SOURCE is active ([rec+12] != 0 — checked AFTER the copy)
 * and a3 < 200; **THE QUIRK: the last-record hole (or a full active
 * chain to 199) copies from rec_200 — 16 B PAST the array (the
 * vendor's .bss read — faithful, no bounds check)**. THE CALLER:
 * deleteObject @0x5460D0. */
void deal_pic_data()
{
    int i = 0;
    /* (1) THE SCAN — the first free slot (flag = [rec+12], bound 200) */
    for (;;) {
        if (((int*)((char*)pic + i * 16))[3] != 0) {
            i++;
            if (i == 200)
                return;              /* all full → no compaction */
        } else {
            break;                   /* the free slot found */
        }
    }
    /* (2) THE HOLE FREE — the P QImage* (the 8fs f1/f2 = delete) */
    if (pic[i * 4]) {
        delete (QImage*)pic[i * 4];
        pic[i * 4] = 0;
    }
    /* (3) THE COMPACTION — the 16-B shift while the source is active */
    {
        int* dst = (int*)((char*)pic + i * 16);
        int a3 = i;
        for (;;) {
            int* src = dst + 4;      /* +16 — the next record */
            dst[0] = src[0];         /* the plain 16-B copy (lwlprobe) */
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
            a3++;
            if (src[3] == 0)         /* the source flag → stop */
                break;
            if (a3 >= 200)           /* the slti-200 bound */
                break;
            dst = src;
        }
    }
}

/* deal_fact_two_obj_data — @0x58D958 (740 B) — **8gAG REAL**: the
 * fact_two_obj compaction. THE MACHINE: (1) THE SCAN — the first free
 * slot (flag = [rec+8]; bound 199 — **record 199 never tested**, the
 * meters-style quirk); (2) THE HOLE FREE — bmp_fact_two_obj[k] (the
 * QImage* — the 8fs f1/f2 = delete): delete + clear; (3) THE
 * COMPACTION — recs k..198 ← recs k+1..199 (**rec_199 STALE**) + THE
 * PARALLEL bmp SHIFT (bmp[k] = bmp[k+1] — **the delay-slot store fires
 * even on the stop path**): f(rec_j, rec_{j+1}) FIRST (the +0 name —
 * the 8ft resolution), then **the words 1..77** (the entire record
 * except +0..+3 — the +4..+36 + the three 16-B blocks +40..+231 + the
 * doubles @232..+308 — the word loop, bit-exact); **EARLY STOP when
 * the source's flag ([rec+8]) == 0 — checked AFTER the copy** (the
 * source's data — incl. the 0 flag — lands in dst first; dst becomes
 * the new hole) or a2+1 >= 199. THE CALLER: deleteObject @0x545A84. */
void deal_fact_two_obj_data()
{
    int i = 0;
    /* (1) THE SCAN — the first free slot (flag = [rec+8], bound 199) */
    for (;;) {
        if (((int*)((char*)fact_two_obj + i * 312))[2] != 0) {
            i++;
            if (i == 199)
                return;              /* all full → no compaction */
        } else {
            break;                   /* the free slot found */
        }
    }
    /* (2) THE HOLE FREE — bmp_fact_two_obj[k] (the QImage*) */
    if (bmp_fact_two_obj[i]) {
        delete (QImage*)bmp_fact_two_obj[i];
        bmp_fact_two_obj[i] = 0;
    }
    /* (3) THE COMPACTION — recs k..198 ← recs k+1..199 + the bmp shift */
    for (int k = i; ; ) {
        int* dst = (int*)((char*)fact_two_obj + k * 312);
        int* src = (int*)((char*)fact_two_obj + (k + 1) * 312);
        *(QString*)(void*)dst = *(QString*)(void*)src;  /* f FIRST (+0) */
        for (int j = 1; j <= 77; j++)
            dst[j] = src[j];         /* +4..+311 — the words 1..77 */
        bmp_fact_two_obj[k] = bmp_fact_two_obj[k + 1];  /* the shift (the delay — always) */
        if (src[2] == 0)             /* the source flag → stop */
            break;
        if (k + 1 >= 199)            /* the slti-199 bound */
            break;
        k++;
    }
}

/* deal_zhu_shi_s_data — @0x5C82A8 (700 B) — 8gAG COMMENT-ONLY STUB:
 * the **zhu_shi_s COMPACTION + THE REF-COUNTED CONTAINER DELETION**
 * (zhu_shi_s = 100×56 @0x7661E8; **the flag = [rec+0]**; bound 99/100
 * — the slti-99 gate after the scan). THE MACHINE (the full
 * re-derivation — dfd3.txt):
 * - THE COMPACTION (recs k..98 ← recs k+1..99): the words +0/+4/+8/
 *   +12/+16/+24/+28/+36 plain; **FOUR QString::operator= calls** (the
 *   f stub — the +20/+32/+40/+44 fields — interleaved with the word
 *   copies: the +4 word rides the +20 call's delay slot, the +28 the
 *   +32 call's); the byte +52; **the +48 POINTER copied RAW** (the
 *   container pointer — dst+48 = src+48 AFTER the deletion section).
 * - **THE REF-COUNT DELETION (the blocker)**: the +48 container:
 *   [P] += 1 (the src's container — protect); [Q] −= 1 (the dst's OLD
 *   container); if [Q] == 0: **THE LIST WALK** ([Q+4] = the head; the
 *   nodes: [s0] = next, [s0+8] = the sub-object): [[s0+8]] −= 1; if 0
 *   and == the SHARED-NULL SLOT ([gp−24332] — the dianxian's
 *   externally-initialized slot!): clear the slot + the DESTRUCTOR
 *   (stub selector 1744); operator delete (f2) each node; then
 *   operator delete(Q).
 * WHY COMMENT-ONLY: the deletion section depends on the shared-null
 * slot (external init) + the destructor stub (1744) + the container
 * structure ([Q+4] list / [s0+8] sub-objects — the vendor's custom
 * ref-counted type, NOT a Qt class). THE CALLER: deleteObject
 * @0x5474C8. */
void deal_zhu_shi_s_data()
{
    /* @0x5C82A8 (700 B) — 8gAG comment-only stub (the ref-count
     * deletion deps — the full decode above). */
}

void VLECanvasView::deleteObject()
{
    /* @0x545250 (9264 B — DECODED 8gL, COMMENT-ONLY: THE DELETE
     * DISPATCHER — procLongPress's ID-0 / the menu's 删除 target. WHY
     * COMMENT-ONLY: the 1995-line body with SEVEN deal_dianxian_data
     * calls + TWO query dialogs + the name-list string machinery
     * (fromLatin1(" ")/find/left — the allbl BLOCKER) — the per-path
     * deletion math lands with the wire/allbl rounds. THE STRUCTURE
     * (checkpoint):
     *
     * 0. THE PREAMBLE (0x54528C): the QString null-attach (the
     *    [gp-24332] shared-null slot — the beqz → makeSharedNull()
     *    @0x546E1C lazy-init, ref++ into [sp+96] — the local that
     *    lives for the WHOLE function); **adjust_dianxian_key == 1 →
     *    0x545C80** (the ALTERNATE path — its own query @0x545D28 +
     *    deal_dianxian_data @0x545E74 + doing @0x545EB8); else
     *    **m_bgFlag (this+212) = 1** (the quirk — the delete sets the
     *    bg flag like setBackgroundColor) → the query.
     * 1. THE QUERY (0x545390): query("", **the object's name** (the
     *    [gp-32676]−31804 QString → latin1 → tr), 是, 否, this, 0) —
     *    the 8gL query-int correction: **return == 0 → CANCEL** (the
     *    [sp+96] null-detach + the epilogue @0x545B38); != 0 → the
     *    four query-arg cleanups (0x5453A0-0x5454C0) → the dispatch.
     * 2. THE DISPATCH on **adjust_key** (the [gp-29680] slot →
     *    0x7656EC; the 0x545514 slti-56 / 0x545520 slti-52 / the
     *    slti-86/82 DEAD artifacts):
     *    - < 52 (0x545C28): {1,2} → 0x545A9C; [4,9) → WIRE; [9,13) →
     *      0x546F64 (the hdbzq family — 12 = 变阻器); [13,52) → WIRE;
     *      {0,3} → 0x545A9C.
     *    - 52..55 → WIRE (the fact_two_obj family).
     *    - ≥ 56 (0x545BA0): == 1000 → 0x5474BC (the NOTE); ≥ 1001 →
     *      0x5460BC (the pic/heihezi range); [91,95] → WIRE (the
     *      motor family — ALSO fact_two_obj); else → 0x545A9C
     *      (the GENERIC delete).
     * 3. THE WIRE PATH (0x54552C — FULLY DECODED): the terminated
     *    wire-list scan (the +820 mode == 0 ends it — the contiguous
     *    allocation); per wire: **end1 ([wire+8]) compared against
     *    fact_two_obj[just_obj_no]'s +28 (A) / +32 (B) ids** (the
     *    39j shift chain) — MATCH → **deal_dianxian_data() +
     *    [wire+820] = 0** (the 0x5455E4 DELAY-SLOT store — the wire
     *    freed); the net-zero s0++/s0−− + the s1/s2 ±847 artifact
     *    pair. (**THE QUIRK: only end1 checked — end2 ([wire+12]) is
     *    NOT — asymmetric with do_creat_dianxian's two-ended
     *    connection.** — end2-wired objects keep their wires.)
     * 4. THE RECORD CLEAR (0x54560C): j = just_obj_no; **if
     *    *myallbl... > 0** (the [gp-27840] slot → 0x6498F0 = myallbl
     *    — the first word = the count/gate) →
     *    **[fact_two_obj[j]+8] = 0** (the count/terminator clear —
     *    the record freed); else skip. Then THE NAME-LIST MACHINERY
     *    (0x54564C: fromLatin1(" ", −1) @de+1808 + QString::find +
     *    left — the space-split name-list surgery — **THE allbl
     *    BLOCKER** — the list lives in myallbl's 680036 B).
     * 5. THE PATHS (mapped, not decoded): 0x545A9C (generic — the
     *    record/array clears + the name-list); 0x546F64 (9-12 — the
     *    hdbzq/dcjdq clears); 0x5474BC (note — the note-array clear +
     *    deal_dianxian_data @0x5474F4); 0x5460BC (≥1001 — the pic/
     *    heihezi clears + deal_dianxian_data @0x54765C + adjustObject
     *    @0x5476A4); the doing() signals @0x545AC0/0x545EB8 (the
     *    VLEDraw re-eval after the delete).
     * THE DEPS: deal_dianxian_data (the 8gL stub ✓), query-int (8gL
     * ✓), doing ✓, adjustObject ✓, myallbl (MISSING — the blocker),
     * the fact arrays ✓. */
}

/* @0x528188: the attribute dialog for the selected object, by
 * adjust_key. vleCellSet, vleDianZu, vleYiBiao and vleOutWin are
 * allocated on the heap through four typed pointers; the other dialogs
 * live on the stack. exec() == 1 sets m_bgFlag (+212) and re-runs
 * doing(). The timer is stopped while the dialog is open. Keys without
 * a dialog only restart the timer. Notes 16 §74. */
void VLECanvasView::procObjectAttribute()
{
    qDebug("[%s:%d]%s", "vlecanvasview.cpp", 1303, "procObjectAttribute");
    stop();
    vleCellSet* cs = 0;
    vleDianZu*  dz = 0;
    vleYiBiao*  yb = 0;
    vleOutWin*  ow = 0;
    int r = 0;
    switch (adjust_key) {
    case 1:     /* 普通电阻 */
        dz = new vleDianZu(DZ_PUTONG, parentWidget(), 0, 0);
        break;
    case 12:    /* 滑动变阻器 */
        dz = new vleDianZu(DZ_HUADONG, parentWidget(), 0, 0);
        break;
    case 13:    /* 电阻丝 */
        dz = new vleDianZu(DZ_SI, parentWidget(), 0, 0);
        break;
    case 14:    /* 变阻箱 */
        dz = new vleDianZu(DZ_XIANG, parentWidget(), 0, 0);
        break;
    case 2:
        cs = new vleCellSet(CELL_WUXIAN, parentWidget(), 0);
        break;
    case 21:
        cs = new vleCellSet(CELL_GAN_1V5, parentWidget(), 0);
        break;
    case 22:
        cs = new vleCellSet(CELL_XU, parentWidget(), 0);
        break;
    case 23:
        cs = new vleCellSet(CELL_GAN_GROUP, parentWidget(), 0);
        break;
    case 24:
        cs = new vleCellSet(CELL_XU_GROUP, parentWidget(), 0);
        break;
    case 25:
        cs = new vleCellSet(CELL_9V, parentWidget(), 0);
        break;
    case 4:
        yb = new vleYiBiao(YB_SHUZI_FUTEBIAO, parentWidget(), 0);
        break;
    case 5:
        yb = new vleYiBiao(YB_SHUZI_ANPEIBIAO, parentWidget(), 0);
        break;
    case 41:
        yb = new vleYiBiao(YB_FUTEBIAO, parentWidget(), 0);
        break;
    case 51:
        yb = new vleYiBiao(YB_ANPEIBIAO, parentWidget(), 0);
        break;
    case 52:
        yb = new vleYiBiao(YB_LINGMINDIANLIUJI, parentWidget(), 0);
        break;
    case 53:
        yb = new vleYiBiao(YB_SHUZI_OUMUBIAO, parentWidget(), 0);
        break;
    case 55:
        yb = new vleYiBiao(YB_WEIANBIAO, parentWidget(), 0);
        break;
    case 6:
        ow = new vleOutWin(OUT_DIANDENG, parentWidget(), 0);
        break;
    case 61:
        ow = new vleOutWin(OUT_XINHAODENG, parentWidget(), 0);
        break;
    case 62:
        ow = new vleOutWin(OUT_DIANLING, parentWidget(), 0);
        break;
    case 8: {
        vleBaoXianSi d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 81: {
        vleJiDianQi d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 91: {
        vleXianQuanCiTie d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 92: {
        vleQieGeCiLiXian d(parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 93: {
        vleFaDianJi d(JIAOLIU_FADIANJI, parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 95: {
        vleFaDianJi d(ZHILIU_FADIANJI, parentWidget(), 0);
        r = d.exec();
        break;
    }
    case 1000: {
        vleNoteEdit d(parentWidget(), "");
        r = d.exec();
        break;
    }
    default:
        run();
        return;
    }
    if (cs) {
        r = cs->exec();
        delete cs;
    }
    if (dz) {
        r = dz->exec();
        delete dz;
    }
    if (yb) {
        r = yb->exec();
        delete yb;
    }
    if (ow) {
        r = ow->exec();
        delete ow;
    }
    if (r == 1) {
        m_bgFlag = 1;
        doing();
    }
    run();
}

void VLECanvasView::procTiming()
{
    /* @0x558648 (3008 B — DECODED 8gE, COMMENT-ONLY: THE RUNTIME
     * BEHAVIOR ENGINE — the m_timer 50-ms tick (initUI's connect
     * '2timeout()' → '1procTiming()'). WHY COMMENT-ONLY: update_t
     * (the myallbl = allbl blocker — 8fn), update_v (12604 B —
     * undecoded), the __cxa_guard function-local static + the atexit
     * cleanup @0x531528, the QTextCodec GBK path — the implementation
     * round comes after update_t/update_v. NOTE: VLEVarbCurve has its
     * OWN procTiming (@0x4B8F98, 28 B — different class). THE FULL
     * PHASE MAP:
     * 0. update_t() (@0x52F464 — the clock/elapsed function — blocked
     *    on allbl/myallbl).
     * 1. THE GATE: dianxian_lian1 == 1 || byte600 == 1 → check ONLY
     *    moving_huapian/39c/394: any != 0 → the phase-2 redraw gate;
     *    all == 0 → EPILOGUE. (The wire-drawing/pressed states skip
     *    everything else.)
     * 2. if ([this+576] > 0) → redraw().
     * 3. if ([this+580] > 0) → need_redo = 1. Both paths: update_v()
     *    (the 12604-B stub — the voltage update).
     * 4. THE NOTE-ARRAY SCAN (the 100×56 @0x7661E8 — walker stride
     *    56, limit 5600): WHILE flag@0 != 0: byte@52 != 0 →
     *    need_redo = 1 → phase 5's doing path; else advance. flag == 0
     *    → scan ends. (**Only the CONTIGUOUS ACTIVE PREFIX is scanned**
     *    — the quirk.)
     * 5. need_redo == 1 → doing() (the 8fw stub) → phase 6. ELSE THE
     *    SHORT-CIRCUIT SCAN (fact_two_obj walker @+8, stride 312, end
     *    @+62408 = 200×312): flag != 0 && **|double@rec+304| >
     *    1e7** (the clean double @0x5D0FE0/E4 — the overload
     *    threshold) && type@+4 ∈ {2, 21, 23, 24, 25} → **THE 26-ENTRY
     *    JUMP TABLE @0x5D2130** (gp-relative; type < 26): 2 →
     *    '您使电源短路了！' @0x5D1A60; 21 → '您使干电池短路了！'
     *    @0x5D1A74; 22 → '您使蓄电池短路了！' @0x5D1A88; 23 →
     *    '您使干电池组短路了！' @0x5D1A9C; 24 → '您使蓄电池组短路了！'
     *    @0x5D1AB4; 25 → '您使9V电池短路了！' @0x5D1ACC. (Corrected
     *    2026-12-18: entry 22 is live. The delay-slot li v0,22 @0x5587E4
     *    is the next comparison constant, not a dead store; types {2,
     *    21..25} all enter.) Entries 0-20 → the common
     *    empty-message path (operator!=(msg, "") fails → 0x558BF4 =
     *    the skip → the scan continues). Message set → **need_redo =
     *    −1** (unless already −1) → NK2MessageBox::warning(this, "",
     *    msg, the [gp-29988] = QString::null args, NULL, 0, −1) → the scan
     *    CONTINUES → phase 6 anyway.
     * 6. THE TYPE-62 SCAN (电铃 — createDianLing's type!): flag != 0 &&
     *    type == 62 && **double@rec+256 != 0** && **(dbl256 − 0.001)
     *    <= |double@rec+304|** (0.001 = the clean double @0x5CE1B0):
     *    → the __cxa_guard FUNCTION-LOCAL STATIC (guard byte @0x6483D0
     *    — via the [gp-32676]→0x650000 base; acquire/release/abort):
     *    **bellpath = QString(QString@0x64849C — the anonymous .bss
     *    base, writer unknown) + fromLatin1('bell.mp3' @0x5D1AE0,
     *    −1)** stored @0x6483D8; **atexit(0x531528)** — the cleanup
     *    function right after findObject (the [gp-32672]→0x530000 +
     *    5416 — it releases the static QString). Then: if
     *    **m_mp3's field @this+568 (= +524+44 — NK2Mp3's current file
     *    QString) != bellpath** → QTextCodec::codecForName('GBK'
     *    @0x5CCDF0) → fromUnicode(bellpath) → **NK2Mp3::play(&m_mp3
     *    (+524), bytes@+4, 0)** → the QByteArray release (QGArrayD2) →
     *    need_redo = 1 → phase 7. ELSE (same file): need_redo = 1 →
     *    phase 7 (no replay). Scan ends with no bell → **NK2Mp3::stop
     *    (&m_mp3)** → phase 7.
     * 7. THE TYPE-91 SCAN (线圈与磁铁 — findObject's citie type!):
     *    flag != 0 && type == 91 && **|double@rec+240| >
     *    4.43424607608362e-05** (the DIRTY words {0x59AF98AC,
     *    0x3F073F8B} @0x5CD7E8 — transcribe as-is — §38fk) →
     *    **zero rec+240/244** (the auto-clear). Scan end (limit
     *    reached) → **need_redo = 1**; the flag==0 early exit →
     *    need_redo unchanged.
     * 8. Epilogue.
     * THE DEPS (the comment-only reasons): update_t (allbl), update_v
     * (12604), NK2Mp3::play(const char*, int)/stop (the nk2mp3 class
     * EXISTS in the skeleton — the declarations verified at impl time),
     * QTextCodec (Qt ✓), atexit (stdlib ✓), __cxa_guard (ABI ✓), the
     * static-local QString (0x6483D8) + its base (0x64849C). */
}

void VLECanvasView::redraw()
{
    /* @0x525e14 (208 B — DECODED REAL 8fl). THE MACHINE:
     * QColor c = backgroundColor() (the BY-VALUE hider @0x5255d0 — the
     * sret buffer at sp+32, a1 = this) → m_screen.fill(c) (QPixmap::fill
     * @0x525e5c — a0 = this+156, a1 = the color temp) → m_draw.redraw(
     * m_screen) (VLEDraw::redraw @0x588FE8 688 B — a0 = this+216 in the
     * jalr's delay slot, a1 = &m_screen) → repaint(0, 0, w, h, false)
     * (QWidget::repaint(int,int,int,int,bool) @0x525ea8 — the rect =
     * the +76..+88 {left, top, right, bottom} fields: w = [+84]-[+76]+1,
     * h = [+88]-[+80]+1 — the SAME rect math as newProject's; a1 = a2 =
     * 0, the bool = 0 via the stack slots [sp+16]/[sp+20]). The
     * setBackgroundColor tail calls here (8fE). */
    m_screen.fill(backgroundColor());
    m_draw.redraw(m_screen);
    {
        int* r = (int*)((char*)this + 76);   /* the rect {left, top, right, bottom} */
        repaint(0, 0, r[2] - r[0] + 1, r[3] - r[1] + 1, 0);
    }
}

void VLECanvasView::doing()
{
    /* @0x527DE4 (932 B). One simulation step: rebuild the circuit
     * (fact_to_obj, make_dlk_link, NK2_Write_hls, NK2_HLS_fun with
     * J = I set first, write_answer, make_dlk_apart), redraw, then run
     * program 0 (the system clock event) with runcx. On an error the
     * timer stops while VLEProgramWnd::error shows the failing line;
     * if the user accepts the edit, runcx runs again. errortype 100
     * (which runcx never sets) shows 请先保存,当前的实验。 instead.
     *
     * The old note had J = I after NK2_HLS_fun; the store is in the
     * call's delay slot, so it runs first. Checked against the
     * disassembly only; main.cpp's gate exits before app.exec(), so
     * the timer that calls this never fires in the gate run. */
    need_redo = 0;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
    while (!runcx(0)) {
        qDebug("runcx error");
        if (errortype == 100) {
            NK2MessageBox::warning(this, "",
                tr("\xc7\xeb\xcf\xc8\xb1\xa3\xb4\xe6,\xb5\xb1\xc7\xb0\xb5\xc4\xca\xb5\xd1\xe9\xa1\xa3"),
                                         /* 请先保存,当前的实验。 */
                QString::null, QString::null, QString::null, 0, -1);
            return;
        }
        m_timer->stop();
        if (VLEProgramWnd::error(errorbh, errorhs, this) == 0) {
            m_timer->start(50, FALSE);
            return;
        }
        m_timer->start(50, FALSE);
    }
}

void VLECanvasView::setKey(E_CREATE_KEY key)
{
    /* @0x526a9c (252 B — DECODED REAL 8fq). THE MACHINE:
     * qDebug("ick: %d", key) — THE MID-STRING QUIRK: the format
     * pointer = de+4072 @0x5D0FE8 = "ick: %d" — a pointer INTO the
     * "cAick: %d" string @0x5D0FE6 (the vendor's oddity, transcribed
     * literally). s1 = key. if (key == creat_key) return (the plain
     * epilogue). **The QPixmap::resize(this+188, 0, 0) setup
     * (@0x526aec-afc) is NOT dead — it is the -1 PATH's resize call**
     * (the earlier "DEAD LOAD" note was wrong: the MAIN path skips
     * it, the -1 path CALLS it). if (creat_key == -1) → THE -1 PATH:
     * jon = just_obj_no; dianxian_lian1 = 0 ([gp-32036] → 0x648378);
     * dianxian[jon*848+816] = 0 (the +816 field — the SAME cleanup as
     * newProject's tail and procLongPress's ID 3 — the wire-cleanup
     * trio); m_original.resize(0,0); **creat_key = 0** (the machine's
     * intermediate store — the resize jalr's delay slot);
     * auto_make_dotxy() [STUB]; redraw(); **creat_key = key** (the
     * final store — the b's delay slot); return. ELSE (the main
     * path): creat_key = key; return. THE CREAT_KEY == -1 SENTINEL:
     * the "no object claimed" state (toCreateObject/repairObject's
     * -1 stores) — setKey from -1 does the wire cleanup + the
     * re-init before storing the new key. */
    qDebug("ick: %d", (int)key);
    if (key == creat_key)
        return;
    if (creat_key == -1) {
        int jon = just_obj_no;
        dianxian_lian1 = 0;
        dianxian[jon * 212 + 204] = 0;      /* +816 — the wire cleanup */
        m_original.resize(0, 0);
        creat_key = 0;                      /* the intermediate store */
        auto_make_dotxy();                  /* the STUB */
        redraw();
        creat_key = key;                    /* the final store */
        return;
    }
    creat_key = key;
}

void VLECanvasView::loadOriginalImage()
{
    /* @0x5549B0 (15512 B): loads the component bitmaps from
     * bitmap_path (PICS_PATH "obj/") and makes their white background
     * transparent. objmap and bmp_diandeng are not loaded here (vendor).
     * The vendor file name "xinhaodeng_cyan .bmp" has a space (kept).
     * Notes 16 §80. */
    bmp_dianzu.load(bitmap_path + "putongdianzu1.bmp", 0);
    makeImageTransparent(bmp_dianzu, 0xffffff);
    bmp_hdbzq.load(bitmap_path + "huadongbianzuqi1.bmp", 0);
    makeImageTransparent(bmp_hdbzq, 0xffffff);
    bmp_hk.load(bitmap_path + "huakuai.bmp", 0);
    makeImageTransparent(bmp_hk, 0xffffff);
    bmp_dianzusi.load(bitmap_path + "dianzusi1.bmp", 0);
    makeImageTransparent(bmp_dianzusi, 0xffffff);
    bmp_bianzuxiang.load(bitmap_path + "bianzuxiang.bmp", 0);
    makeImageTransparent(bmp_bianzuxiang, 0xffffff);
    bmp_gandianchi.load(bitmap_path + "gandianchi1.bmp", 0);
    makeImageTransparent(bmp_gandianchi, 0xffffff);
    bmp_xudianchi.load(bitmap_path + "xudianchi.bmp", 0);
    makeImageTransparent(bmp_xudianchi, 0xffffff);
    bmp_gandianchizu.load(bitmap_path + "guandianchizu.bmp", 0);
    makeImageTransparent(bmp_gandianchizu, 0xffffff);
    bmp_xudianchizu.load(bitmap_path + "xudianchizu.bmp", 0);
    makeImageTransparent(bmp_xudianchizu, 0xffffff);
    bmp_9vdianchi.load(bitmap_path + "9Vdianchi.bmp", 0);
    makeImageTransparent(bmp_9vdianchi, 0xffffff);
    bmp_dianyuan.load(bitmap_path + "chaojidianyuan1.bmp", 0);
    makeImageTransparent(bmp_dianyuan, 0xffffff);
    bmp_3_15ya.load(bitmap_path + "3_15vdyb.bmp", 0);
    makeImageTransparent(bmp_3_15ya, 0xffffff);
    bmp_3_15ya2.load(bitmap_path + "3_15vdyb2.bmp", 0);
    makeImageTransparent(bmp_3_15ya2, 0xffffff);
    bmp_06_3liu.load(bitmap_path + "06_3adlb.bmp", 0);
    makeImageTransparent(bmp_06_3liu, 0xffffff);
    bmp_06_3liu2.load(bitmap_path + "06_3adlb2.bmp", 0);
    makeImageTransparent(bmp_06_3liu2, 0xffffff);
    bmp_dianliuji.load(bitmap_path + "lingmindianniuji1.bmp", 0);
    makeImageTransparent(bmp_dianliuji, 0xffffff);
    bmp_dianliuji2.load(bitmap_path + "lingmindianniuji2.bmp", 0);
    makeImageTransparent(bmp_dianliuji2, 0xffffff);
    bmp_dianyabiao.load(bitmap_path + "dianyabiao00.bmp", 0);
    makeImageTransparent(bmp_dianyabiao, 0xffffff);
    bmp_dianyabiao2.load(bitmap_path + "dianyabiao01.bmp", 0);
    makeImageTransparent(bmp_dianyabiao2, 0xffffff);
    bmp_dianliubiao.load(bitmap_path + "dianniubiao00.bmp", 0);
    makeImageTransparent(bmp_dianliubiao, 0xffffff);
    bmp_dianliubiao2.load(bitmap_path + "dianniubiao01.bmp", 0);
    makeImageTransparent(bmp_dianliubiao2, 0xffffff);
    bmp_oumubiao.load(bitmap_path + "oumubiao00.bmp", 0);
    makeImageTransparent(bmp_oumubiao, 0xffffff);
    bmp_wanyongbiao.load(bitmap_path + "wanyb.bmp", 0);
    makeImageTransparent(bmp_wanyongbiao, 0xffffff);
    bmp_haoanbiao.load(bitmap_path + "haoanbiao1.bmp", 0);
    makeImageTransparent(bmp_haoanbiao, 0xffffff);
    bmp_haoanbiao2.load(bitmap_path + "haoanbiao2.bmp", 0);
    makeImageTransparent(bmp_haoanbiao2, 0xffffff);
    bmp_ddkg0.load(bitmap_path + "kaiguan_1open.bmp", 0);
    makeImageTransparent(bmp_ddkg0, 0xffffff);
    bmp_ddkg1.load(bitmap_path + "kaiguan_1close.bmp", 0);
    makeImageTransparent(bmp_ddkg1, 0xffffff);
    bmp_shdkg0.load(bitmap_path + "ddszkg_k.bmp", 0);
    makeImageTransparent(bmp_shdkg0, 0xffffff);
    bmp_shdkg1.load(bitmap_path + "ddszkg_z.bmp", 0);
    makeImageTransparent(bmp_shdkg1, 0xffffff);
    bmp_shdkg2.load(bitmap_path + "ddszkg_y.bmp", 0);
    makeImageTransparent(bmp_shdkg2, 0xffffff);
    bmp_xinhaodeng.load(bitmap_path + "xinhaodeng1.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng, 0xffffff);
    bmp_xinhaodeng_cheng.load(bitmap_path + "xinhaodeng_orange.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_cheng, 0xffffff);
    bmp_xinhaodeng_hong.load(bitmap_path + "xinhaodeng_red.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_hong, 0xffffff);
    bmp_xinhaodeng_huang.load(bitmap_path + "xinhaodeng_yellow.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_huang, 0xffffff);
    bmp_xinhaodeng_lan.load(bitmap_path + "xinhaodeng_blue.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_lan, 0xffffff);
    bmp_xinhaodeng_lv.load(bitmap_path + "xinhaodeng_green.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_lv, 0xffffff);
    bmp_xinhaodeng_qing.load(bitmap_path + "xinhaodeng_cyan .bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_qing, 0xffffff);
    bmp_xinhaodeng_zi.load(bitmap_path + "xinhaodeng_purple.bmp", 0);
    makeImageTransparent(bmp_xinhaodeng_zi, 0xffffff);
    bmp_dianling.load(bitmap_path + "dl_bz.bmp", 0);
    makeImageTransparent(bmp_dianling, 0xffffff);
    bmp_dianling1.load(bitmap_path + "dl_bz1.bmp", 0);
    makeImageTransparent(bmp_dianling1, 0xffffff);
    bmp_baoxiansi0.load(bitmap_path + "fuze1.bmp", 0);
    makeImageTransparent(bmp_baoxiansi0, 0xffffff);
    bmp_baoxiansi1.load(bitmap_path + "fuze2.bmp", 0);
    makeImageTransparent(bmp_baoxiansi1, 0xffffff);
    bmp_erjiguan.load(bitmap_path + "erjiguan1.bmp", 0);
    makeImageTransparent(bmp_erjiguan, 0xffffff);
    bmp_dcjdq0.load(bitmap_path + "jdq_k.bmp", 0);
    makeImageTransparent(bmp_dcjdq0, 0xffffff);
    bmp_dcjdq1.load(bitmap_path + "jdq_h.bmp", 0);
    makeImageTransparent(bmp_dcjdq1, 0xffffff);
    bmp_yinchuxian.load(bitmap_path + "yincx.bmp", 0);
    makeImageTransparent(bmp_yinchuxian, 0xffffff);
    bmp_shuiweiji.load(bitmap_path + "shuiweiji.bmp", 0);
    makeImageTransparent(bmp_shuiweiji, 0xffffff);
    bmp_swjyemian.load(bitmap_path + "shuiweiji_yimian.bmp", 0);
    makeImageTransparent(bmp_swjyemian, 0xffffff);
    bmp_wenduji.load(bitmap_path + "wenduji.bmp", 0);
    makeImageTransparent(bmp_wenduji, 0xffffff);
    bmp_xianquan0.load(bitmap_path + "xianquan0.bmp", 0);
    makeImageTransparent(bmp_xianquan0, 0xffffff);
    bmp_xianquan1.load(bitmap_path + "xianquan1.bmp", 0);
    makeImageTransparent(bmp_xianquan1, 0xffffff);
    bmp_citie0.load(bitmap_path + "citie0.bmp", 0);
    makeImageTransparent(bmp_citie0, 0xffffff);
    bmp_citie1.load(bitmap_path + "citie1.bmp", 0);
    makeImageTransparent(bmp_citie1, 0xffffff);
    bmp_qiege0.load(bitmap_path + "qiege0.bmp", 0);
    makeImageTransparent(bmp_qiege0, 0xffffff);
    bmp_qiege1.load(bitmap_path + "qiege1.bmp", 0);
    makeImageTransparent(bmp_qiege1, 0xffffff);
    bmp_jinshugan.load(bitmap_path + "jinshugan.bmp", 0);
    makeImageTransparent(bmp_jinshugan, 0xffffff);
    bmp_djctn.load(bitmap_path + "djct_n.bmp", 0);
    makeImageTransparent(bmp_djctn, 0xffffff);
    bmp_djcts.load(bitmap_path + "djct_s.bmp", 0);
    makeImageTransparent(bmp_djcts, 0xffffff);
    QString name;
    for (int i = 0; i < 11; i++) {
        name = bitmap_path + "deng" + QString::number(i + 1) + ".bmp";
        bmp_deng[i].load(name, 0);
        makeImageTransparent(bmp_deng[i], 0xffffff);
    }
}

void VLECanvasView::toCreateObject()
{
    /* @0x554380 (264 B — DECODED, 8fD REAL): { stop(); just_obj_no = -1;
     * adjust_key = creat_key; if (createObject()) { doing(); update_v(this);
     * m_flag212 = 1 (the delay-slot store @0x55444c — v0 = 1 @0x55443c);
     * auto_make_dotxy(this); redraw(this); run(this) (tail); } else {
     * adjust_key = 0; run(this) (tail); } } — the bnez v0 @0x5543f4
     * branches on createObject's INT return (the 8fD finding — the chain
     * carries the value). With the empty create* stubs createObject() == 0
     * → the else path always (documented — the value semantics land with
     * the create family). */
    stop();
    just_obj_no = -1;
    adjust_key = creat_key;
    if (createObject()) {
        doing();
        update_v();
        m_bgFlag = 1;               /* +212 — the delay-slot store */
        auto_make_dotxy();
        redraw();
    } else {
        adjust_key = 0;
    }
    run();                          /* the tail run() on BOTH paths */
}

void VLECanvasView::repairObject()
{
    /* @0x528c88 (164 B — DECODED, 8fD REAL): { if (adjust_key == 6 ||
     * adjust_key == 8) { m_flag212 = 1; fact_two_obj[jon*312+16] = 0;
     * doing(); } } — the two adjust_key paths are SEMANTICALLY IDENTICAL
     * (path A @0x528cbc sets the dead a1 = &fact_two_obj[jon*312] + a2 =
     * jon before the tail doing(); path B @0x528cf0 doesn't — doing() is
     * the no-arg _ZN...5doingEv — the a1/a2 setups are dead artifacts,
     * the setKey dead-resize pattern again). The stride: jon*39*8 =
     * jon*312 (sll 3/sll 7/addu/subu/sll 3 — fact_two_obj's entry size). */
    /* 312-B records (0x138); ours used a 1248-B stride and cleared the
     * wrong record (2026-12-18). Two separate tails, as in the vendor. */
    if (adjust_key == 6) {
        m_bgFlag = 1;               /* +212 */
        ((int*)((char*)fact_two_obj + just_obj_no * 312))[4] = 0;  /* +16 */
        doing();
    } else if (adjust_key == 8) {
        m_bgFlag = 1;
        ((int*)((char*)fact_two_obj + just_obj_no * 312))[4] = 0;
        doing();
    }
}

void VLECanvasView::do_found_lian2()
{
    /* @0x524468 (124 B — DECODED, 8fD REAL): { jon = just_obj_no; jd =
     * jie_dot_no; &dianxian[jon*848]: [+4] = 0xff9696fa (the marker);
     * jie_dot_no = jd+1; [+824] = jd+1; [+820] = the marker;
     * dianxian_lian1 = 0; m_original.resize(0, 0) (tail @0x5244dc). The
     * stride = jon*848 (the machine: jon<<5, jon<<3, addu, subu, addu =
     * jon*121; <<3, subu = jon*847; +jon = jon*848 — the §38eg
     * stride-848 dianxian array). The marker 0xff9696fa = the vendor's
     * literal (lui 0xff96/ori 0x96fa — QRgb-ish). */
    /* 848-B records (212 ints): ours used 848 ints, and stored the
     * colour into the mode word; the vendor stores mode 1 (2026-12-18). */
    int* e = dianxian + just_obj_no * 212;
    e[1] = 0xff9696fa;              /* +4 */
    jie_dot_no = jie_dot_no + 1;
    e[206] = jie_dot_no;            /* +824 — the counter */
    e[205] = 1;                     /* +820 — the mode */
    dianxian_lian1 = 0;
    m_original.resize(0, 0);        /* the tail */
}

void VLECanvasView::turnObject()
{
    /* @0x526610 (492 B — DECODED REAL 8fj — the object-image ROTATION
     * (90/180° steps)). THE MACHINE: the gp-relative JUMP TABLE at
     * de+7152 @0x5D1BF0 (84 entries; the table read as word + gp):
     * adjust_key >= 84 → the plain return (slti 84 @0x526640); keys
     * {22, 24} → PATH A (@0x526670); the 14 keys {1, 2, 6, 7, 8, 13,
     * 14, 21, 23, 25, 61, 62, 82, 83} → PATH B (@0x526738); the other
     * 68 keys → the plain return (@0x526724). BOTH paths: &just_obj_no
     * FIRST, then auto_make_dotxy() [STUB], then jon = just_obj_no RE-
     * READ (after the call — the machine's order), entry =
     * &fact_two_obj[jon*312] (the 312-stride math), state = entry[2]
     * (+8):
     * - PATH A: state 1 → 3, state 3 → 1 (THE SWAP); then the TURN
     *   TRIPLE makeFactImageTurn_90(jon) + makeFactImageTurn_180(jon)
     *   + makeFactImageTurn_90(jon) [STUBS].
     * - PATH B: state 1 → 3, 3 → 5, 5 → 7, 7 → 1 (THE CYCLE); then
     *   the TURN PAIR makeFactImageTurn_90(jon) +
     *   makeFactImageTurn_180(jon) [STUBS].
     * - The default states (not in the path's set): NO state write, the
     *   turn sequence still runs. THE STATE WRITES happen BEFORE the
     *   turns (the delay-slot sw + the shared b).
     * - BOTH paths converge: redraw() [STUB] + m_bgFlag (this+212) = 1;
     *   the plain-return paths skip both. The sub-blocks @0x5267cc-
     *   0x5267f8 are the b+delay-slot pairs (the machine's branch-delay
     *   state writes); changePictureOrSymbol follows @0x5267fc. */
    if (adjust_key >= 84)
        return;
    if (adjust_key == 22 || adjust_key == 24) {
        /* PATH A — the state swap + the turn triple */
        auto_make_dotxy();               /* the STUB free function */
        int jon = just_obj_no;           /* re-read AFTER the call */
        int* e = (int*)((char*)fact_two_obj + jon * 312);
        if (e[2] == 1)       e[2] = 3;
        else if (e[2] == 3)  e[2] = 1;
        makeFactImageTurn_90(jon);       /* the STUB free functions */
        makeFactImageTurn_180(jon);
        makeFactImageTurn_90(jon);
    } else if (adjust_key == 1  || adjust_key == 2  || adjust_key == 6  ||
               adjust_key == 7  || adjust_key == 8  || adjust_key == 13 ||
               adjust_key == 14 || adjust_key == 21 || adjust_key == 23 ||
               adjust_key == 25 || adjust_key == 61 || adjust_key == 62 ||
               adjust_key == 82 || adjust_key == 83) {
        /* PATH B — the state cycle + the turn pair */
        auto_make_dotxy();               /* the STUB free function */
        int jon = just_obj_no;           /* re-read AFTER the call */
        int* e = (int*)((char*)fact_two_obj + jon * 312);
        if (e[2] == 1)       e[2] = 3;
        else if (e[2] == 3)  e[2] = 5;
        else if (e[2] == 5)  e[2] = 7;
        else if (e[2] == 7)  e[2] = 1;
        makeFactImageTurn_90(jon);       /* the STUB free functions */
        makeFactImageTurn_180(jon);
    } else {
        return;   /* the 68 plain-return keys — no redraw, no flag */
    }
    redraw();                            /* the member STUB */
    m_bgFlag = 1;                        /* this+212 — setBackgroundColor's flag */
}

/* heihezi[] record access as rows of 7 words (+0 flag, +4..+16 the
 * rectangle, +20 colour, +24 the password QString). */
#define HHZ(i)     (((int (*)[7])heihezi)[i])
#define HHZ_PWD(i) (*(QString*)(void*)&heihezi[(i) * 7 + 6])

/* @0x5253E0. A box without a password is removed at once; otherwise
 * vleInputPassword asks for it and removes the box on a match. */
void VLECanvasView::openHeiHeZi()
{
    if (HHZ_PWD(just_obj_no) == "") {
        HHZ(just_obj_no)[0] = 0;
        deal_heihezi_data();
    } else {
        vleInputPassword dlg(this, 0);
        dlg.exec();
    }
}

/* @0x531580. Claims the first free heihezi slot for the rectangle from
 * (heihezi_x1, heihezi_y1) to the current point (+584/+588). Boxes
 * narrower or lower than 5 px are refused with a warning. Otherwise
 * vleHeiHeZi (parented to our parent widget) sets the colour and
 * password; cancelling it frees the slot again. */
void VLECanvasView::toCreateHeiHeZi()
{
    int x1 = heihezi_x1;
    if (m_icoords576[2] == x1)
        return;
    int y1 = heihezi_y1;
    if (m_icoords576[3] == y1)
        return;
    int i;
    for (i = 0; i < 100; i++)
        if (HHZ(i)[0] == 0)
            break;
    if (i != 100) {
        HHZ(i)[0] = 1;
        HHZ(i)[1] = x1 < m_icoords576[2] ? x1 : m_icoords576[2];
        HHZ(i)[2] = y1 < m_icoords576[3] ? y1 : m_icoords576[3];
        HHZ(i)[3] = (int)fabs((double)(m_icoords576[2] - x1));
        HHZ(i)[4] = (int)fabs((double)(m_icoords576[3] - y1));
        if (HHZ(i)[3] < 5 || HHZ(i)[4] < 5) {
            NK2MessageBox::warning(this, QString(""),
                tr("\xc4\xfa\xb4\xb4\xbd\xa8\xb5\xc4\xba\xda\xba\xd0\xd7\xd3\xcc\xab\xd0\xa1,\xb4\xb4\xbd\xa8\xce\xde\xd0\xa7"),
                                          /* 您创建的黑盒子太小,创建无效 */
                QString::null, QString::null, QString::null, 0, -1);
            just_obj_no = -1;
            HHZ(i)[0] = 0;
            make_heihezi = 0;
            creat_key = 0;
            return;
        }
        just_obj_no = i;
        vleHeiHeZi dlg(parentWidget(), 0);
        if (dlg.exec() == 0) {
            just_obj_no = -1;
            HHZ(i)[0] = 0;
        }
    }
    make_heihezi = 0;
    creat_key = 0;
}

/* A double at byte offset o of an int-array record. */
#define UV_D(r, o) (*(double*)((char*)(r) + (o)))

void VLECanvasView::update_v()
{
    /* @0x542114 (12604 B). Copies the solved circuit values into the
     * program variables bound to them. A variable's s40 is
     * "<object name> <property>"; for every placed object whose name
     * matches, its value becomes QString::number(x) ('g', 6) of:
     *
     * - two-terminal objects (fact_two_obj, 200 x 312 B, live when
     *   r[2] != 0), by type r[1] (a jump table over 0..62): voltage
     *   from the end potentials at +288/+296, current +304, and power
     *   (any other property) as their product. Types 1/6/13/14/61/62
     *   use |V|*|I|; 52/55 negate the current. Type 4 always gives
     *   +296 - +288 and type 5 always -(+304), whatever the property.
     * - the two meters (fact_3_15vbiao/fact_06_3abiao, 200 x 144 B,
     *   live when r[8] != 0): when |+104 - +112| < 1e-10 the voltage is
     *   +96 - +88 and the resistance +16 alone, else +112 - +88 over
     *   +16 + +24; current = V/R, power = V*V/R.
     * - rheostats (fact_hdbzq, 50 x 224 B, live when r[3] != 0): 左/右
     *   电压/电流/电阻 from +160/+192, +184/+216 and the resistances
     *   +64/+72; a current through a resistance < 1e-10 is "0". Any
     *   other property is the power; "0" when both resistances are
     *   < 1e-10, (V1 + V2)^2 / (R1 + R2) when one is, and
     *   |V1|^2/R1 + |V2|^2/R2 otherwise.
     *
     * Checked against the disassembly only; nothing runs it. */
    update_t();
    QString s;
    for (int j = 0; j < 200; j++) {
        int* r = fact_two_obj + j * 78;
        if (r[2] == 0)
            continue;
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.find(QString::fromLatin1(" "), 0, TRUE);
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == *(QString*)(void*)r) {
                switch (r[1]) {
                case 1: case 13: case 14: case 61: case 62:
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 288) - UV_D(r, 296));
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(UV_D(r, 304));
                    else
                        myallbl.b[i].value = QString::number(fabs(UV_D(r, 288) - UV_D(r, 296)) * fabs(UV_D(r, 304)));
                    break;
                case 2: case 21: case 22: case 23: case 24: case 25: case 53:
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 296) - UV_D(r, 288));
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(UV_D(r, 304));
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 296) - UV_D(r, 288)) * UV_D(r, 304));
                    break;
                case 4:
                    myallbl.b[i].value = QString::number(UV_D(r, 296) - UV_D(r, 288));
                    break;
                case 5:
                    myallbl.b[i].value = QString::number(-UV_D(r, 304));
                    break;
                case 6:
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 288) - UV_D(r, 296));
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(UV_D(r, 304));
                    else
                        myallbl.b[i].value = QString::number(fabs(UV_D(r, 288) - UV_D(r, 296)) * fabs(UV_D(r, 304)));
                    break;
                case 52: case 55:
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 296) - UV_D(r, 288));
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number(-UV_D(r, 304));
                    else
                        myallbl.b[i].value = QString::number(-(UV_D(r, 296) - UV_D(r, 288)) * UV_D(r, 304));
                    break;
                }
            }
        }
    }
    for (int j = 0; j < 200; j++) {
        int* r = fact_3_15vbiao + j * 36;
        if (r[8] == 0)
            continue;
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.find(QString::fromLatin1(" "), 0, TRUE);
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == *(QString*)(void*)r) {
                if (fabs(UV_D(r, 104) - UV_D(r, 112)) < 1e-10) {
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 96) - UV_D(r, 88));
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((UV_D(r, 96) - UV_D(r, 88)) / UV_D(r, 16));
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 96) - UV_D(r, 88)) * (UV_D(r, 96) - UV_D(r, 88)) / UV_D(r, 16));
                } else {
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 112) - UV_D(r, 88));
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((UV_D(r, 112) - UV_D(r, 88)) / (UV_D(r, 16) + UV_D(r, 24)));
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 112) - UV_D(r, 88)) * (UV_D(r, 112) - UV_D(r, 88)) / (UV_D(r, 16) + UV_D(r, 24)));
                }
            }
        }
    }
    for (int j = 0; j < 200; j++) {
        int* r = fact_06_3abiao + j * 36;
        if (r[8] == 0)
            continue;
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.find(QString::fromLatin1(" "), 0, TRUE);
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == *(QString*)(void*)r) {
                if (fabs(UV_D(r, 104) - UV_D(r, 112)) < 1e-10) {
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 96) - UV_D(r, 88));
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((UV_D(r, 96) - UV_D(r, 88)) / UV_D(r, 16));
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 96) - UV_D(r, 88)) * (UV_D(r, 96) - UV_D(r, 88)) / UV_D(r, 16));
                } else {
                    if (prop == tr("\xb5\xe7\xd1\xb9"))
                        myallbl.b[i].value = QString::number(UV_D(r, 112) - UV_D(r, 88));
                    else if (prop == tr("\xb5\xe7\xc1\xf7"))
                        myallbl.b[i].value = QString::number((UV_D(r, 112) - UV_D(r, 88)) / (UV_D(r, 16) + UV_D(r, 24)));
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 112) - UV_D(r, 88)) * (UV_D(r, 112) - UV_D(r, 88)) / (UV_D(r, 16) + UV_D(r, 24)));
                }
            }
        }
    }
    for (int j = 0; j < 50; j++) {
        int* r = fact_hdbzq + j * 56;
        if (r[3] == 0)
            continue;
        for (int i = 0; i < myallbl.num; i++) {
            s = myallbl.b[i].s40;
            int k = s.find(QString::fromLatin1(" "), 0, TRUE);
            if (k == -1)
                continue;
            QString name = s.left(k);
            QString prop = s.right(s.length() - k - 1);
            if (name == *(QString*)(void*)r) {
                if (prop == tr("\xd7\xf3\xb5\xe7\xd1\xb9"))
                    myallbl.b[i].value = QString::number(UV_D(r, 192) - UV_D(r, 160));
                else if (prop == tr("\xd7\xf3\xb5\xe7\xc1\xf7")) {
                    if (UV_D(r, 64) < 1e-10)
                        myallbl.b[i].value = "0";
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 192) - UV_D(r, 160)) / UV_D(r, 64));
                } else if (prop == tr("\xd7\xf3\xb5\xe7\xd7\xe8"))
                    myallbl.b[i].value = QString::number(UV_D(r, 64));
                else if (prop == tr("\xd3\xd2\xb5\xe7\xd1\xb9"))
                    myallbl.b[i].value = QString::number(UV_D(r, 216) - UV_D(r, 184));
                else if (prop == tr("\xd3\xd2\xb5\xe7\xc1\xf7")) {
                    if (UV_D(r, 72) < 1e-10)
                        myallbl.b[i].value = "0";
                    else
                        myallbl.b[i].value = QString::number((UV_D(r, 216) - UV_D(r, 184)) / UV_D(r, 72));
                } else if (prop == tr("\xd3\xd2\xb5\xe7\xd7\xe8"))
                    myallbl.b[i].value = QString::number(UV_D(r, 72));
                else if (UV_D(r, 64) < 1e-10 && UV_D(r, 72) < 1e-10)
                    myallbl.b[i].value = "0";
                else if (UV_D(r, 64) < 1e-10 || UV_D(r, 72) < 1e-10)
                    myallbl.b[i].value = QString::number(
                        (UV_D(r, 192) - UV_D(r, 160) + UV_D(r, 216) - UV_D(r, 184))
                        * (UV_D(r, 192) - UV_D(r, 160) + UV_D(r, 216) - UV_D(r, 184))
                        / (UV_D(r, 64) + UV_D(r, 72)));
                else
                    myallbl.b[i].value = QString::number(
                        fabs(UV_D(r, 192) - UV_D(r, 160)) * fabs(UV_D(r, 192) - UV_D(r, 160)) / UV_D(r, 64)
                        + fabs(UV_D(r, 216) - UV_D(r, 184)) * fabs(UV_D(r, 216) - UV_D(r, 184)) / UV_D(r, 72));
            }
        }
    }
}

#undef UV_D

void VLECanvasView::mousePressEvent(QMouseEvent* e)
{
    /* @0x554740 (624 B — DECODED REAL 8gA: THE PRESS HUB. THE MACHINE:
     * 1. QWidget::mousePressEvent(e) FIRST (@0x554770 — even when e == 0;
     *    then the beqz @0x554784 → return).
     * 2. x = e->x() ([e+12] — the QMouseEvent p.x(); qevent.h:154 — the
     *    class lives in qevent.h, NOT a qmouseevent.h (which DOESN'T
     *    EXIST — the toolchain quirk below)); y = e->y() ([e+16]).
     *    raw584 = x; raw588 = y (+584/+588 — the m_coords576[2]/[3]
     *    int view).
     * 3. THE ZERO-SET (@0x5547a4-5547e0, in order): moving (0x64837C) =
     *    0; adjust_dianxian_no (0x6484C8) = 0; adjust_dianxian_key (0x6484C4) = 0;
     *    moving_huapian (0x64838C) = 0; moving_citie (0x64839C) = 0;
     *    moving_yemian (0x648394) = 0; **the +600 BYTE = 1**
     *    (@0x5547d8 — m_coords576[24]); adjust_key = 0 (the 0x5547e0
     *    DELAY SLOT of the findHeiHeZi call — before its body; the
     *    function doesn't read adjust_key → unobservable).
     * 4. hh = findHeiHeZi(x, y).
     * 5. hh >= 0 (ON a heihezi, @0x5547e8 fallthrough): if creat_key ==
     *    0 → **adjust_key = 2000** (the li v0,2000 @0x554804 IS THE
     *    BEQZ'S DELAY SLOT — it executes on BOTH paths, making v0 = 2000
     *    for the 0x554840 store); just_obj_no = hh (a3 — the bltz delay
     *    slot's move); raw592 = x; raw596 = y (+592/+596); **tail →
     *    m_ptr204->start(300, true)** (@0x554874 — the
     *    procTiming timer). creat_key != 0 → plain return (the li is
     *    dead there).
     * 6. hh < 0 (@0x55487c): creat_key == 0 → the findObject path;
     *    creat_key == 2000 → **TAIL toCreateObject()** (@0x5548c4);
     *    else → return.
     * 7. THE findObject PATH (@0x5548cc): if (findObject(raw584,
     *    raw588) == 0) return (the miss). HIT: if dianxian_lian1 != 1:
     *    if adjust_key == -1 → auto_make_dotxy() (the 8fg REAL) then
     *    redraw() (the 8fl REAL); else redraw(). Then the TIMER GATE:
     *    moving_huapian || moving_yemian || moving_citie → return;
     *    adjust_key == 0 && dianxian_lian1 != 1 → return; else
     *    raw592 = x; raw596 = y; m_ptr204->start(300, true).
     *
     * THE TOOLCHAIN QUIRK (the 8gA discovery): `#include <qmouseevent.h>`
     * / `<qpaintevent.h>` (the cpp's lines 14-15) reference headers that
     * **DO NOT EXIST** — gcc 4.1.2's -MMD/-MP dependency mode (the
     * Makefile's DEPFLAGS) SILENTLY SKIPS missing includes (verified:
     * -E -MMD shows no trace; -MD alone FAILS). The types resolve via
     * qevent.h (through the qwidget.h chain). Do NOT "fix" those
     * includes — the build depends on the quirk. */
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    int x = e->x();
    int y = e->y();
    *(int*)(void*)&m_coords576[2] = x;     /* +584 raw584 */
    *(int*)(void*)&m_coords576[3] = y;     /* +588 raw588 */
    moving = 0;
    adjust_dianxian_no = 0;
    adjust_dianxian_key = 0;
    moving_huapian = 0;
    moving_citie = 0;
    moving_yemian = 0;
    ((char*)m_coords576)[24] = 1;          /* +600 the BYTE */
    int hh = findHeiHeZi(x, y);
    adjust_key = 0;                        /* the delay slot — pre-call */
    if (hh >= 0) {
        if (creat_key == 0) {
            adjust_key = 2000;             /* the delay-slot li v0,2000 */
            just_obj_no = hh;
            *(int*)(void*)&m_coords576[4] = x;   /* +592 */
            *(int*)(void*)&m_coords576[5] = y;   /* +596 */
            m_ptr204->start(300, true);
        }
        return;
    }
    if (!(creat_key == -1 || creat_key == 0)) {
        /* the vendor's (unsigned)(creat_key + 1) < 2: -1 takes the
         * findObject path too (2026-12-18; ours returned for -1) */
        if (creat_key == 2000)
            toCreateObject();              /* the tail call */
        return;
    }
    if (findObject(*(int*)(void*)&m_coords576[2],
                   *(int*)(void*)&m_coords576[3]) == 0)
        return;                            /* the miss */
    if (dianxian_lian1 != 1) {
        if (adjust_key == -1) {
            auto_make_dotxy();
            redraw();
        } else {
            redraw();
        }
    }
    if (moving_huapian || moving_yemian || moving_citie)
        return;
    if (adjust_key == 0 && dianxian_lian1 != 1)
        return;
    *(int*)(void*)&m_coords576[4] = *(int*)(void*)&m_coords576[2];  /* +592 */
    *(int*)(void*)&m_coords576[5] = *(int*)(void*)&m_coords576[3];  /* +596 */
    m_ptr204->start(300, true);
}

void VLECanvasView::mouseReleaseEvent(QMouseEvent* e)
{
    /* @0x554488 (696 B — DECODED REAL 8gB: THE RELEASE HUB. THE MACHINE:
     * 1. QWidget::mouseReleaseEvent(e) FIRST (even when e == 0 — then
     *    the beqz @0x5544bc → epilogue; the timer stop is AFTER the
     *    check — e == 0 → nothing).
     * 2. **m_ptr204->stop()** (@0x5544c4 — the procTiming
     *    timer stops on EVERY release).
     * 3. raw584 = e->x(); raw588 = e->y(); ck = creat_key (the local).
     *    moving_huapian = 0; moving_citie = 0; moving_yemian = 0 (the
     *    0x554514 store is the beqz's DELAY SLOT — both paths). (The
     *    adjust_dianxian_key/4c8 are NOT touched here — press zeroes them.)
     * 4. THE ck DISPATCH:
     *    - ck == 2000 && make_heihezi (@0x648380) == 1 → **toCreateHei
     *      HeZi()** (the 8fo comment-only); +600 BYTE = 0 (the 0x554718
     *      delay slot); adjustObject(adjust_key) → REST.
     *    - ck == 2000 && make_heihezi != 1 → the A path (the fall
     *      through @0x554688).
     *    - ck == 0 → the A path (via 0x554664 — where the **li v0,2000
     *      + bne recheck is VESTIGIAL** (ck == 0 there → never taken —
     *      the compiler kept the dead compare)).
     *    - else → **toCreateObject()** (the stub); C path.
     * 5. THE A PATH (@0x554688): if (adjust_key != 0 && +600 BYTE == 1
     *    && moving == 1) → **haveAdjustedObject()** (the 8fm REAL) then
     *    adjustObject(adjust_key) — **WITHOUT the +600 clear**; else →
     *    C: +600 = 0; adjustObject(adjust_key).
     * 6. adjustObject = the SIGNAL emit (the moc activate @0x5c2b48,
     *    36 B — the header's signals:).
     * 7. REST (@0x554554): if dianxian_lian1 == 0 → redraw() (the 8fl
     *    REAL; the 0x5546e4 → 0x55456c merge). Then **adjust_key == 54**
     *    (the 万用表 — createWanYongBiao's type): e5 =
     *    &fact_two_obj[just_obj_no] (the 312 stride — NO bounds check —
     *    the quirk); xf = e5[5] (+20), yf = e5[6] (+24); **the hit
     *    test: xf−26 < raw584 < xf+14 && yf+18 < raw588 < yf+58**
     *    (strict — the sltiu chain @0x5545b0-5545f0); on hit:
     *    **the +256 DOUBLE op**: pd = (double*)(e5+256) — the C-LE
     *    double (LSW@256 — THE CONVENTION SETTLED: the toolchain's own
     *    `v < -0.5` codegen stores .rodata.cst8 LSW-first ({0x00000000,
     *    0xBFE00000}) and loads lower→even — the vendor's lwc1 pattern
     *    matches gcc's exactly); **pd -= K; if (pd < −0.5) pd = 7.0**
     *    — K = the word pair {0x054FD1AC@0x5CD2B0 (LSW), 0x3F818B81
     *    @0x5CD2B4 (MSW)} ≈ 0.008566864 (the SAME words as new_all_
     *    data's fun_graph f4/f5 — the §38fk double-pair reuse!);
     *    K2 = −0.5 ({0, 0xBFE00000} @0x5CD5E0/E4); CLAMP = 7.0
     *    ({0, 0x401C0000} @0x5D0FD8/DC). (The 0x554618 intermediate
     *    store (+256 = the result's LSW slot) is OVERWRITTEN on both
     *    paths — harmless.) Then **moving = 0** (0x554628 — the
     *    [gp-25124] store, before the bc1t) and **TAIL doing()** (the
     *    8fw comment-only stub).
     * GATE SAFETY: event-driven (the gate exits before app.exec()). */
    QWidget::mouseReleaseEvent(e);
    if (!e)
        return;
    m_ptr204->stop();
    *(int*)(void*)&m_coords576[2] = e->x();     /* +584 raw584 */
    *(int*)(void*)&m_coords576[3] = e->y();     /* +588 raw588 */
    int ck = creat_key;
    moving_huapian = 0;
    moving_citie = 0;
    moving_yemian = 0;
    if (ck == 2000 && make_heihezi == 1) {
        toCreateHeiHeZi();
        ((char*)m_coords576)[24] = 0;           /* +600 = 0 */
        adjustObject(adjust_key);
    } else if (ck != 0 && ck != 2000) {
        toCreateObject();
        ((char*)m_coords576)[24] = 0;           /* C: +600 = 0 */
        adjustObject(adjust_key);
    } else {
        /* THE A PATH (ck == 0, or ck == 2000 with the flag != 1): */
        if (adjust_key != 0 && ((char*)m_coords576)[24] == 1 && moving == 1) {
            haveAdjustedObject();
            adjustObject(adjust_key);           /* NO +600 clear */
        } else {
            ((char*)m_coords576)[24] = 0;       /* C: +600 = 0 */
            adjustObject(adjust_key);
        }
    }
    /* REST: */
    if (dianxian_lian1 == 0)
        redraw();
    if (adjust_key == 54) {
        int* e5 = (int*)((char*)fact_two_obj + just_obj_no * 312);
        int xf = e5[5];                         /* +20 */
        int yf = e5[6];                         /* +24 */
        int rx = *(int*)(void*)&m_coords576[2];
        int ry = *(int*)(void*)&m_coords576[3];
        if (xf - 26 < rx && rx < xf + 14 &&
            yf + 18 < ry && ry < yf + 58) {
            union { double d; unsigned int w[2]; } uk;
            uk.w[0] = 0x054FD1AC;               /* the LSW — @0x5CD2B0 */
            uk.w[1] = 0x3F818B81;               /* the MSW — @0x5CD2B4 */
            double* pd = (double*)((char*)e5 + 256);
            *pd -= uk.d;                        /* the sub.d — K ≈ 0.008566864 */
            if (*pd < -0.5)                     /* K2 = −0.5 */
                *pd = 7.0;                      /* CLAMP = 7.0 */
            moving = 0;
            doing();                            /* the tail */
        }
    }
}

void VLECanvasView::mouseMoveEvent(QMouseEvent* e)
{
    /* @0x527700 (1764 B — DECODED REAL 8gC: THE DRAG HUB. THE MACHINE:
     * 1. QWidget::mouseMoveEvent(e) FIRST (e == 0 → return); raw584 =
     *    e->x(); raw588 = e->y().
     * 2. THE THRESHOLD (@0x527760): if (**[timer+36] >= 0** — the
     *    QTimer::id PRIVATE member (qtimer.h:68 `int id; bool single;`)
     *    — the raw +36 read): dx0 = +592 − e->x() (the PRESS x),
     *    dy0 = +596 − e->y() — **if (|dx0| <= K && |dy0| <= K) RETURN**
     *    (within the drag threshold — the move is ignored, the procTiming
     *    timer keeps running); K = the double {0x53F7CED9@0x5CE1B8 (LSW),
     *    0x403685E3@0x5CE1BC (MSW)} = **22.523** (the C-LE order — the
     *    8gB convention). id < 0 or beyond threshold → **timer->stop()**
     *    (@0x5277a8) and continue.
     * 3. THE fun_graph LOOP (@0x5277bc): t1 = 0, walker kk = 0 (the
     *    machine's v1 = base+68+384·kk): loop { flag = fun_graph[kk]
     *    .flag@+68; flag == 0 → EXIT; t1 != *(int*)(m_coords576+28)
     *    (**+604** — the dragged-graph index) → { t1++; t1 == 10 →
     *    EXIT; kk++; continue }; t1 == +604: byte601 (**((char*)
     *    m_coords576)[25]**) == 0 → { t1 == 10 → EXIT; kk++; continue
     *    (**t1 does NOT advance** — the divergence quirk) }; else
     *    **t1++; t1-- (NET ZERO — the compiler artifact)** → DRAG.
     * 4. THE DRAG (@0x527810): dx = raw584 − old_x; dy = raw588 −
     *    old_y; **the +24/+28 FLOATS**: fun_graph[t1]+24 += (float)dx,
     *    +28 += (float)dy (cvt.s.w + add.s); make_fun_graph_bitmap(t1)
     *    (the 8fv NO-OP); **m_draw.redrawFunGraph(m_screen)**; repaint
     *    (0, 0, rect().width(), rect().height(), FALSE) — the machine
     *    reads the crect raw (+76..91: w = [84]−[76]+1, h = [88]−[80]+1
     *    = crect.width()/height() — QWidget::rect() @qwidget.h:697
     *    returns exactly that); old_x = raw584; old_y = raw588; return.
     * 5. THE EXIT DISPATCH (@0x5278fc):
     *    a. make_heihezi == 1 && byte600 == 1 → **THE HHZ RECTANGLE
     *       PREVIEW**: m_back = m_screen; VLPainter painter(&m_screen);
     *       QPen pen(**Qt::black**, 1, Qt::DashLine) — the [gp-22480]→
     *       0x646F10 slot is the loader-filled import Qt::black (AUDIT
     *       2026-12-18 — the earlier "0 IN THE FILE → NULL deref" reading
     *       was wrong: global .got entries are bound by ld.so without
     *       relocations); setPen; ~pen;
     *       setBrush(Qt::NoBrush); old_x = raw584; old_y = raw588;
     *       painter.Rectangle(heihezi_x1, heihezi_y1, raw584, raw588);
     *       painter.end(); repaint; return. (make_heihezi == 1 &&
     *       byte600 != 1 → falls to b.)
     *    b. moving_huapian == 1 → m_bgFlag(+212) = 1; **moveHuaPian()**.
     *    c. moving_yemian == 1 → type = fact_two_obj[**adjust_yemian**
     *       (@0x648398 — findObject's output)].type@+4; 84 → m_bgFlag
     *       = 1 + **moveShuiWeiJiYeMian()**; 85 → + **moveWenDuJiYeMian
     *       ()**; else → falls to d.
     *    d. moving_citie == 1 → m_bgFlag = 1; **moveCiTie()**.
     *    e. dianxian_lian1 == 1 → **THE WIRE PREVIEW**: m_back =
     *       m_screen; VLPainter painter(&m_screen); QColor c;
     *       c.setRgb(150, 150, 250); QPen pen(c, 2, Qt::SolidLine);
     *       setPen; ~pen; **painter.drawLine(dot_x, dot_y, raw584,
     *       raw588)** (the wire from its first point to the cursor —
     *       do_found_lian1's wire); old_x = raw584; old_y = raw588;
     *       painter.end(); **m_original(+188) = m_screen**; repaint;
     *       **m_bgFlag = 1**; return.
     *    f. byte600 == 1 && moving == byte600 → m_bgFlag = moving;
     *       **moveOther()**.
     *    g. else → epilogue.
     * GATE SAFETY: event-driven (the gate exits before app.exec()). */
    QWidget::mouseMoveEvent(e);
    if (!e)
        return;
    QTimer* t204 = m_ptr204;
    int x = e->x();
    int y = e->y();
    *(int*)(void*)&m_coords576[2] = x;     /* +584 raw584 */
    *(int*)(void*)&m_coords576[3] = y;     /* +588 raw588 */
    /* THE THRESHOLD (the +36 = QTimer::id private member — raw read): */
    if (*(int*)((char*)t204 + 36) >= 0) {
        union { double d; unsigned int w[2]; } uk;
        uk.w[0] = 0x53F7CED9;              /* the LSW — @0x5CE1B8 */
        uk.w[1] = 0x403685E3;              /* the MSW — @0x5CE1BC */
        double dx0 = (double)(*(int*)(void*)&m_coords576[4] - x);  /* +592 */
        if (dx0 < 0.0) dx0 = -dx0;         /* the abs.d */
        if (dx0 <= uk.d) {
            double dy0 = (double)(*(int*)(void*)&m_coords576[5] - y);  /* +596 */
            if (dy0 < 0.0) dy0 = -dy0;
            if (dy0 <= uk.d)
                return;                    /* within the threshold */
        }
    }
    t204->stop();
    /* THE fun_graph LOOP: */
    int t1 = 0;
    int kk = 0;
    int drag = 0;
    for (;;) {
        int* fl = (int*)((char*)fun_graph + kk * 384 + 68);
        if (*fl == 0)
            break;                         /* EXIT */
        if (t1 != *(int*)((char*)m_coords576 + 28)) {   /* +604 */
            t1++;
            if (t1 == 10)
                break;
            kk++;
            continue;
        }
        if (((char*)m_coords576)[25] == 0) {            /* byte601 */
            if (t1 == 10)
                break;
            kk++;                                  /* t1 does NOT advance */
            continue;
        }
        drag = 1;                                  /* (t1++; t1-- — net 0) */
        break;
    }
    if (drag) {
        int dx = *(int*)(void*)&m_coords576[2] - old_x;
        int dy = *(int*)(void*)&m_coords576[3] - old_y;
        int* e1 = (int*)((char*)fun_graph + t1 * 384);
        *(float*)((char*)e1 + 28) += (float)dy;
        *(float*)((char*)e1 + 24) += (float)dx;
        old_x = *(int*)(void*)&m_coords576[2];
        old_y = *(int*)(void*)&m_coords576[3];
        make_fun_graph_bitmap(t1);
        m_draw.redrawFunGraph(m_screen);
        QRect r = rect();
        repaint(0, 0, r.width(), r.height(), FALSE);
        return;
    }
    /* THE EXIT DISPATCH: */
    if (make_heihezi == 1 && ((char*)m_coords576)[24] == 1) {
        /* a. THE HHZ RECTANGLE PREVIEW: */
        m_back = m_screen;
        VLPainter painter(&m_screen);
        {
            /* [gp-22480] = 0x646F10 = Qt::black (AUDIT 2026-12-18: a
             * GLOBAL .got entry, idx 2568 >= MIPS_LOCAL_GOTNO 101 →
             * dynsym[2480] = the UND OBJECT _ZN2Qt5blackE, loader-filled
             * — NOT a dead NULL slot as 8gC/§38gq read it). */
            QPen pen(Qt::black, 1, Qt::DashLine);
            painter.setPen(pen);
        }                                   /* ~pen */
        painter.setBrush(Qt::NoBrush);
        old_x = *(int*)(void*)&m_coords576[2];
        old_y = *(int*)(void*)&m_coords576[3];
        painter.Rectangle(heihezi_x1, heihezi_y1,
                          *(int*)(void*)&m_coords576[2],
                          *(int*)(void*)&m_coords576[3]);
        painter.end();
        QRect r = rect();
        repaint(0, 0, r.width(), r.height(), FALSE);
        return;                             /* ~painter at scope exit */
    }
    if (moving_huapian == 1) {
        m_bgFlag = 1;
        moveHuaPian();
        return;
    }
    if (moving_yemian == 1) {
        int* e5 = (int*)((char*)fact_two_obj + adjust_yemian * 312);
        int type = e5[1];                      /* +4 */
        if (type == 84) {
            m_bgFlag = 1;
            moveShuiWeiJiYeMian();
            return;
        }
        if (type == 85) {
            m_bgFlag = 1;
            moveWenDuJiYeMian();
            return;
        }
        /* else falls to d */
    }
    if (moving_citie == 1) {
        m_bgFlag = 1;
        moveCiTie();
        return;
    }
    if (dianxian_lian1 == 1) {
        /* e. THE WIRE PREVIEW: */
        m_back = m_screen;
        VLPainter painter(&m_screen);
        QColor c;
        c.setRgb(150, 150, 250);
        {
            QPen pen(c, 2, Qt::SolidLine);
            painter.setPen(pen);
        }                                   /* ~pen */
        painter.drawLine(dot_x, dot_y,
                         *(int*)(void*)&m_coords576[2],
                         *(int*)(void*)&m_coords576[3]);
        old_x = *(int*)(void*)&m_coords576[2];
        old_y = *(int*)(void*)&m_coords576[3];
        painter.end();
        m_original = m_screen;
        QRect r = rect();
        repaint(0, 0, r.width(), r.height(), FALSE);
        m_bgFlag = 1;
        return;                             /* ~painter at scope exit */
    }
    if (((char*)m_coords576)[24] == 1 && moving == ((char*)m_coords576)[24]) {
        m_bgFlag = moving;
        moveOther();
    }
}

int VLECanvasView::findHeiHeZi(int x, int y)
{
    /* @0x52373c (156 B — DECODED, 8fC REAL): the hit test over heihezi[]
     * — 100 objects × 28 B {flag@0, x@4, y@8, w@12, h@16, ?@20..27}:
     * for each slot with flag != 0: if (obj.x < x < obj.x+obj.w && obj.y
     * < y < obj.y+obj.h) → return the index; after 100 → return -1. The
     * machine: the array ADDRESS via the GOT slot (the vendor's file-static
     * convention — our global decl matches), the stride 28 = 7 ints, the
     * count 100 (li t0,100 @0x523754), the slti chain = the four-sided
     * point-in-rect. */
    int* objs = heihezi;
    for (int i = 0; i < 100; i++, objs += 7) {
        if (objs[0] == 0)      /* the first free entry ends the scan
                                  (2026-12-18; ours skipped it) */
            return -1;
        if (objs[1] < x && x < objs[1] + objs[3] &&
            objs[2] < y && y < objs[2] + objs[4])
            return i;
    }
    return -1;
}

/* The findObject tail's message (the 8gD — do_creat_dianxian's max-nodes
 * warning @0x5D1138): */
#define GBK_MAXNODE_MSG \
    "\xd2\xd1\xb3\xac\xb9\xfd\xd7\xee\xb4\xf3\xbd\xda\xb5\xe3\xca\xfd" \
    "\xa3\xac\xb5\xe7\xcf\xdf\xb4\xb4\xbd\xa8\xce\xde\xd0\xa7" \
    /* 已超过最大节点数，电线创建无效 @0x5D1138 */

int VLECanvasView::findObject(int x, int y)
{
    /* @0x530d90 (1944 B — DECODED REAL 8gD: THE HIT-TEST HUB — mousePress's
     * post-toCreateObject path. FOUR SCAN SECTIONS + THE TAIL. THE
     * MACHINE:
     * 0. ss = show_sign (@0x7656E4 — the [gp-21516] double-deref); the
     *    prologue's t1 = 50 = the hdbzq limit — **AND THE TAIL'S RETURN
     *    VALUE for do_creat_dianxian's ret 1/2 (THE QUIRK: they return
     *    50!)**.
     * 1. THE HDBZQ SCAN (fact_hdbzq, 50 × 224 — walker w = &rec+12, the
     *    flag): flag == 0 → section 2. **THE SHOW_SIGN BRANCH**:
     *    ss == 0 → TEST A: a0 = (int)(float)(*(double*)(rec+40) * 93.0)
     *    (the C-LE double @+40 — {0, 0x40574000} @0x5D0F70); rx = rec+4,
     *    ry = rec+8; **the div-2 = the srl-31/addu/sra TRUNCATING
     *    idiom** (toward zero — plain C / 2): hit when
     *    rx+(a0−53)/2r < x < rx+(a0−39)/2r && ry−17 < y < ry−2.
     *    ss == 1 → TEST B: a0 = (int)(float)(d * 60.0) ({0, 0x404E0000}
     *    @0x5D0EE8); hit when rx+(a0−37)/2r < x < rx+(a0−25)/2r &&
     *    ry−11 < y < ry+2. ss ∉ {0,1} → NO test (the entries just pass).
     *    Hit → moving_huapian = 1; **adjust_key = 12** (the 变阻器 key);
     *    just_obj_no = cnt; adjust_huapian = cnt; return 1.
     * 2. THE TYPE-84 SCAN (fact_two_obj, 200 × 312 — walker w = &rec+8):
     *    flag == 0 → section 3. type@+4 == 84 && xf−25 < x < xf+25
     *    (xf = rec+20) && (val − 22.523) < y < (val + 22.523) — **val =
     *    (double)rec[6] (int @rec+24) + *(double*)(rec+264)** (the
     *    cvt.d.w + add.d chain — the offsets are WALKER-relative, w =
     *    rec+8: lw/lwc1 16(w), 256(w); AUDIT 2026-12-18 corrected the
     *    8gD reading "float@rec+16 + double@rec+256"); K = {0x53F7CED9, 0x403685E3} = 22.523 (the SAME
     *    constant as mouseMove's threshold!). Hit → moving_yemian = 1;
     *    adjust_key = 84; just_obj_no = adjust_yemian = cnt; return 1.
     *    **THE COUNTER QUIRK: the second-comparison miss (0x53106C →
     *    0x530FE0) SKIPS the cnt increment** — cnt can LAG the walker
     *    index (transcribed literally — the hit uses cnt as-is; the
     *    net-zero cnt++/cnt-- pair @0x531070 is a no-op).
     * 3. THE TYPE-85 SCAN: K = 4.0 ({0, 0x40100000} @0x5CFF70); **the
     *    ASYMMETRIC x-box: xf−11 < x < xf−2** (the quirk — 84's is the
     *    symmetric ±25); same val formula, (val−4) < y < (val+4). Hit →
     *    moving_yemian = 1; adjust_key = 85; the indices = cnt; return 1.
     *    (All misses increment here — the clean loop.)
     * 4. THE TYPE-91 SCAN (线圈与磁铁): x-box **xf−16 < x < xf+4**;
     *    **val91 = (double)rec[6] (int @rec+24) − *(double*)(rec+256)**
     *    (the SUBTRACTION — walker-relative 16(w)/248(w), AUDIT
     *    2026-12-18; 8gD read rec+16/rec+248); hit when val91 < y && y <
     *    rec[6]−22. Hit →
     *    moving_citie = 1; **adjust_citie_y = y**; adjust_key = 91; just_obj_no
     *    = adjust_citie = cnt; return 1. (**THE SECOND-COMPARISON MISS
     *    SKIPS THE INCREMENT AGAIN** — 0x531200 → 0x531180.)
     * 5. THE TAIL (@0x531240): creat_key != −1 → **return
     *    find_obj_to_move(x, y)** (the 3836-B stub). creat_key == −1 →
     *    **do_creat_dianxian(x, y)** (the 5936-B stub): ret == 1 →
     *    return 1; ret == 2 → need_redo = 1; creat_key = 0; return 1
     *    (corrected 2026-12-18: the delay-slot li t1,1 overrides the
     *    prologue's t1 = 50); ret == −1 → THE WIRE-CLEANUP: creat_key = 0;
     *    dianxian_lian1 = 0; **dianxian[just_obj_no].+816 = 0** (the
     *    delay-slot store — BEFORE auto_make_dotxy, whose a0 =
     *    just_obj_no setup is DEAD); m_original.resize(0, 0); redraw();
     *    NK2MessageBox::message("", tr('已超过最大节点数，电线创建无效'
     *    @0x5D1138), the [gp-29988] = QString::null button args (the skeleton's
     *    QString() precedent), 0, 0); → find_obj_to_move(x, y). ret
     *    other → find_obj_to_move.
     * GATE SAFETY: event-driven. */
    int ss = show_sign;
    /* --- SECTION 1: the hdbzq scan (the show_sign branch) --- */
    {
        int* w = (int*)((char*)fact_hdbzq + 12);   /* the flag walker */
        int cnt = 0;
        while (cnt < 50) {
            if (*w == 0)
                break;                         /* → section 2 */
            if (ss == 0 || ss == 1) {
                double d = *(double*)((char*)w + 28);   /* rec+40 — C-LE */
                int a0 = (int)(float)(d * (ss == 0 ? 93.0 : 60.0));
                int rx = *(int*)((char*)w - 8);         /* rec+4 */
                int ry = *(int*)((char*)w - 4);         /* rec+8 */
                int lo = (ss == 0) ? 53 : 37;
                int hi = (ss == 0) ? 39 : 25;
                int ylo = (ss == 0) ? 17 : 11;
                int yhi = (ss == 0) ? -2 : 2;
                /* the srl-31/addu/sra sequence = the TRUNCATING div-2
                   idiom (toward zero) — plain C / 2 */
                int q1 = (a0 - lo) / 2;
                int q2 = (a0 - hi) / 2;
                if (rx + q1 < x && x < rx + q2 &&
                    ry - ylo < y && y < ry + yhi) {
                    moving_huapian = 1;
                    adjust_key = 12;            /* the 变阻器 key */
                    just_obj_no = cnt;
                    adjust_huapian = cnt;
                    return 1;
                }
            }
            cnt++;
            w = (int*)((char*)w + 224);   /* AUDIT: a BYTE stride (addiu v1,v1,224) */
        }
    }
    /* --- SECTION 2: the type-84 scan (THE COUNTER QUIRK) --- */
    {
        int cnt = 0;
        int* w = (int*)((char*)fact_two_obj + 8);
        for (;;) {
            if (*w == 0)
                break;                          /* → section 3 */
            int* rec = w - 2;
            if (rec[1] == 84) {                 /* type@+4 */
                int xf = rec[5];                /* +20 */
                if (xf - 25 < x && x < xf + 25) {
                    /* AUDIT 2026-12-18: the vendor's lwc1 16(v1)/256(v1)
                     * are relative to the WALKER w = rec+8 → rec+24 (the
                     * int y, cvt.d.w — not a float) + the double@rec+264
                     * (the level offset moveShuiWei/WenDuJiYeMian write).
                     * 8gD read them as float@rec+16 + double@rec+256. */
                    double val = (double)rec[6]
                               + *(double*)((char*)rec + 264);
                    if (val - 22.523 < (double)y && (double)y < val + 22.523) {
                        moving_yemian = 1;
                        adjust_key = 84;
                        just_obj_no = cnt;
                        adjust_yemian = cnt;
                        return 1;
                    }
                    /* THE 0x53106C QUIRK: no cnt++ */
                    if (cnt == 200)
                        break;
                    w = (int*)((char*)w + 312);   /* AUDIT: a BYTE stride (addiu v1,v1,312) */
                    continue;
                }
            }
            cnt++;
            if (cnt == 200)
                break;
            w = (int*)((char*)w + 312);   /* AUDIT: a BYTE stride (addiu v1,v1,312) */
        }
    }
    /* --- SECTION 3: the type-85 scan (the asymmetric x-box) --- */
    {
        int cnt = 0;
        int* w = (int*)((char*)fact_two_obj + 8);
        for (;;) {
            if (*w == 0)
                break;                          /* → section 4 */
            int* rec = w - 2;
            if (rec[1] == 85) {
                int xf = rec[5];
                if (xf - 11 < x && x < xf - 2) {   /* THE QUIRK box */
                    /* AUDIT 2026-12-18: the vendor's lwc1 16(v1)/256(v1)
                     * are relative to the WALKER w = rec+8 → rec+24 (the
                     * int y, cvt.d.w — not a float) + the double@rec+264
                     * (the level offset moveShuiWei/WenDuJiYeMian write).
                     * 8gD read them as float@rec+16 + double@rec+256. */
                    double val = (double)rec[6]
                               + *(double*)((char*)rec + 264);
                    if (val - 4.0 < (double)y && (double)y < val + 4.0) {
                        moving_yemian = 1;
                        adjust_key = 85;
                        just_obj_no = cnt;
                        adjust_yemian = cnt;
                        return 1;
                    }
                }
            }
            cnt++;
            if (cnt == 200)
                break;
            w = (int*)((char*)w + 312);   /* AUDIT: a BYTE stride (addiu v1,v1,312) */
        }
    }
    /* --- SECTION 4: the type-91 scan (线圈与磁铁) --- */
    {
        int cnt = 0;
        int* w = (int*)((char*)fact_two_obj + 8);
        for (;;) {
            if (*w == 0)
                break;                          /* → the tail */
            int* rec = w - 2;
            if (rec[1] == 91) {
                int xf = rec[5];
                /* AUDIT 2026-12-18: the vendor's lw 16(v1) / lwc1 248(v1)
                 * are WALKER-relative (v1 = w = rec+8) → the int y @rec+24
                 * + the double @rec+256 (the magnet offset Draw_xianquan_
                 * and_citie subtracts) — 8gD read rec+16 / rec+248. */
                int r16 = rec[6];               /* +24 — the y */
                if (xf - 16 < x && x < xf + 4) {
                    double val91 = (double)r16
                                 - *(double*)((char*)rec + 256);
                    if (val91 < (double)y) {
                        if (y < r16 - 22) {
                            moving_citie = 1;
                            adjust_citie_y = y;
                            adjust_key = 91;
                            just_obj_no = cnt;
                            adjust_citie = cnt;
                            return 1;
                        }
                        /* THE QUIRK: the second-comparison miss skips */
                        if (cnt == 200)
                            break;
                        w = (int*)((char*)w + 312);   /* AUDIT: a BYTE stride (addiu v1,v1,312) */
                        continue;
                    }
                }
            }
            cnt++;
            if (cnt == 200)
                break;
            w = (int*)((char*)w + 312);   /* AUDIT: a BYTE stride (addiu v1,v1,312) */
        }
    }
    /* --- THE TAIL --- */
    if (creat_key != -1)
        return find_obj_to_move(x, y);
    int ret = do_creat_dianxian(x, y);
    /* objdump (2026-12-18): both paths return t1 = 1, set by the
     * delay-slot li t1,1 @0x5312c0 / @0x53144c (the old reading kept
     * the prologue's t1 = 50), and ret == 2 also clears creat_key
     * (sw zero,0(s3) @0x531444). */
    if (ret == 1)
        return 1;
    if (ret == 2) {
        need_redo = 1;
        creat_key = 0;
        return 1;
    }
    if (ret == -1) {
        /* THE WIRE-CLEANUP: */
        creat_key = 0;
        int j = just_obj_no;
        dianxian_lian1 = 0;
        *(int*)((char*)dianxian + j * 848 + 816) = 0;  /* the delay-slot store */
        auto_make_dotxy();                      /* (the a0 setup DEAD) */
        m_original.resize(0, 0);
        redraw();
        NK2MessageBox::message("", tr(GBK_MAXNODE_MSG),
                               QString::null, 0, 0);   /* QString("") + the null ref */
    }
    return find_obj_to_move(x, y);
}

/* fotm_collinear — THE 8gW phase-2 collinearity / point-on-segment test
 * (the 0x524834/0x524984/0x524C4C three-sqrt chain): |(int)dist(a,b) −
 * (dist(p,a) + dist(p,b))| <= **1.0** — p lies on the a—b segment within
 * tolerance. **THE 8gAC-fix CORRECTION**: the 8gS/8gW "0.1585732123388423"
 * was the checkpoint's MISLABELED address — the constant pair is de−11344
 * (0x5CD3B0 = **1.0** {0x00000000,0x3FF00000}), NOT de−11440 (0x5CD350 =
 * 0.15857 — which the WHOLE-BINARY scan shows is used ONLY by vlsind
 * (@0x4608b0, the vendor's own double sine)!). The vendor's machine
 * (0x524834-0x524858): FCR dance + cvt.w.d ($f22→int) + cvt.d.w + sub.d
 * ($f20 = dpa+dpb) + **abs.d** + c.le.d ($f26 = the 1.0 via the 0x5246b8
 * load + 0x5246c8 mov.d) — the abs.d = the manual fabs below. The (int)
 * = the cvt.w.d truncation (the 8gAA cvtconv probe). */
static int fotm_collinear(int ax, int ay, int bx, int by, int px, int py)
{
    double dx1 = (double)(ax - bx), dy1 = (double)(ay - by);
    double dx2 = (double)(px - ax), dy2 = (double)(py - ay);
    double dx3 = (double)(px - bx), dy3 = (double)(py - by);
    double dab = sqrt(dx1*dx1 + dy1*dy1);
    double dpa = sqrt(dx2*dx2 + dy2*dy2);
    double dpb = sqrt(dx3*dx3 + dy3*dy3);
    double diff = (double)(int)dab - (dpa + dpb);
    return fabs(diff) <= 1.0;   /* the abs.d + c.le.d ($f26 = de−11344 = 1.0) */
}

/* fotm_hit — THE 8gW common drag-start handler (the 0x525204 block —
 * every array-scan hit converges): adjust_key = <type>; just_obj_no =
 * <idx>; d_x = x−ox, d_y = y−oy; moving = 1; old_x = x; old_y = y. */
static void fotm_hit(int akey, int jobj, int ox, int oy, int x, int y)
{
    adjust_key = akey;
    just_obj_no = jobj;
    d_x = x - ox;
    d_y = y - oy;
    moving = 1;
    old_x = x;
    old_y = y;
}

int VLECanvasView::find_obj_to_move(int x, int y)
{
    /* @0x5244E4 (3836 B — DECODED 8gG, IMPLEMENTED 8gW: THE BIG MULTI-ARRAY
     * HIT-TEST DISPATCHER — findObject's tail target (the creat_key !=
     * −1 path + the ret == −1 cleanup path). **IMPLEMENTED 8gW** (the
     * full ~12-phase transcription below — the phase map that follows
     * is the decode documentation; the code carries the per-phase
     * comments). THE PHASE MAP (checkpoint):
     * PHASE 1 — THE DIANXIAN POINT SCAN (FULLY DECODED): walker =
     *    dianxian+820 (the [+820] field), 500 records, stride 848 (the
     *    847+1 split): [+820] == 1 || == 4 → the point count [+816]
     *    (> 0); each point (walker @+16, +8 stride, [+816] count):
     *    **the ±9 BOX: point.x−9 < x < point.x+9 && point.y−9 < y <
     *    point.y+9** → HIT: adjust_dianxian_no = record n; moving = 1;
     *    **adjust_key = −1** (the wire mode); just_obj_no = the point
     *    index (the net-zero a2++/a2-- quirk — the findObject family
     *    artifact); adjust_dianxian_key = 1; return 1.
     * PHASE 2 — THE WIRE GEOMETRY (the [+820] == 1 && [+816] != 0
     *    records; the 847n/n/105n counter triple at [24/28/32(sp)];
     *    the 8gS re-decode CORRECTS the 8gG constant — see below):
     *    find_dianxian_xy(this, n, 1) + the THREE sqrt distances:
     *    **dist(dianxian_x, point1), dist((x,y), dianxian_x), dist((x,y),
     *    point1)** where point1 = (rec+16, rec+20) (the FIRST point)
     *    and dianxian_x/dianxian_y = *[0x6483A8]/[0x6483AC] (find_dianxian_xy's
     *    outputs — the [gp-32344]/[gp-24432] slots); **the test
     *    (@0x524834): |(int)dist(dianxian_x, point1) − (dist((x,y), dianxian_x)
     *    + dist((x,y), point1))| <= 1.0** — the
     *    **de−11344/−11340 pair = {0x00000000, 0x3FF00000} = 1.0
     *    @0x5CD3B0 (f28/f29 → f26 via mov.d) — the 1.0 constant
     *    SHARED with write_hls/NK2_HLS_fun/fact_to_obj/mouseRelease
     *    (**THE 8gAC-fix**: the 8gS "0.15857 @0x5CD350 / NOT
     *    mouseRelease's K" claim was WRONG — 0x5CD350 = de−11440 =
     *    0.15857 belongs to vlsind ONLY; mouseRelease's K IS the same
     *    de−11344 = 1.0)** — the collinearity / point-on-segment check
     *    ((x,y) lies on the dianxian_x—point1 segment within tolerance);
     *    then find_dianxian_xy(this, n, 2) + the same triple on the
     *    LAST point (the (106n + count − 1)<<3 + dianxian index —
     *    [sp+32] = 105n, [sp+24] = n, +847n/848n the counter triple)
     *    → the hit (the 0x5252A4 target). PLUS the SEGMENT LOOP
     *    (points i → i+1 while i < count−1 — the same |(int)dist −
     *    sum| <= 1.0 test on each consecutive pair → the 0x525370
     *    result). **THE 8gV STRUCTURE (the two-pass + the sub-paths)**:
     *    PHASE 1 (0x524548) and PHASE 2 are TWO PASSES over the SAME
     *    terminated wire list (the mode == 0 → next phase): PHASE 1 =
     *    the ±9 POINT scan (mode 1/4 records only — the point box);
     *    PHASE 2 = the collinearity GEOMETRY (the walker RESTARTS at
     *    dianxian+820). PHASE 2's sub-paths: **mode==1 && count!=0 →
     *    0x524740** (endpoint1 test → endpoint2 test → segment loop);
     *    **count==0 (mode 1 or 4) → 0x524B10** (endpoint1 + endpoint2
     *    tests ONLY — no segment loop; the hit → adjust_dianxian_key = s6 =
     *    1); **mode==4 && count!=0 → SKIP** (the 0x524738 bne s4,1 →
     *    the next record). **THE UNIFIED PHASE-2 HIT (all three
     *    sub-paths): adjust_dianxian_key = 1 (the mode/s6 — always 1 here),
     *    adjust_dianxian_no = n ([sp+24]), adjust_key = −1, return 1** (the
     *    s4/s6 register tangle resolves to 1 consistently — the 8gV
     *    finding). (Phase 1's hit is DIFFERENT: 0x524618 — move_prep_
     *    4c8 = n; moving = 1; adjust_key = −1; just_obj_no = the point
     *    index; adjust_dianxian_key = 1; return 1.)
     * PHASE 3 — THE NOTE-ARRAY BOX SCAN (0x7661E8, 100 × 56; the
     *    8gT re-decode @0x524C88): the flag@0 != 0 gate (the [+0]
     *    walker); **the box: rec+4 (x1), rec+8 (y1), rec+12 (w),
     *    rec+16 (h)**: x1 < x < x1+w && y1 < y < y1+h (the STRICT
     *    slt box) → hit (the 0x525284 target); the a1 = x − x1 drag
     *    delta (the 0x524CE8 subu — the d_x/d_y source); 100 records,
     *    stride 56.
     * PHASE 4 — THE fact_two_obj MOTOR SCAN (200 × 312, the walker
     *    @+8; the 8gT re-decode @0x524D0C): **the [+8] field is
     *    POLYMORPHIC — for the MOTOR records it's the TYPE ∈ {93,
     *    94, 95}** (the v0−93 < 3 sltiu test @0x524DA0 — JLFDJ/
     *    ZLDDJ/ZLFDJ); records with [+8] == 0 or ∉ {93,94,95} SKIP
     *    straight to the next array (the 0x524D24 beqz). **THE
     *    ODDITY (documented, deferred)**: the element index
     *    8×(39i + count−1) with count = the TYPE (93/94/95) →
     *    a2 = rec_i + 736..752 = **rec_{i+2} + 112..120 — OUT OF
     *    RECORD** (the box reads [a2+168]/[a2+172] = rec_{i+2}+280/
     *    +284 — the write_answer phase-3 short-circuit fields!) —
     *    the vendor's polymorphic-layout arithmetic; needs runtime
     *    data to resolve (the connection records — count ≤ 39 — stay
     *    in-record). The box: [a2+168]±(the xf/yf read @0x524D2C
     *    [a3+12] = rec+20) → the 0x525234 hit.
     * PHASE 5 — THE fact_06_3abiao SCAN (0x7F4B28, 200 × 144, the
     *    walker @+32; @0x524DB0): **the origin box: rec+4−30 < x <
     *    rec+4+27 && rec+8−30 < y < rec+8+27** (the ASYMMETRIC −30/
     *    +27 box — the [a1−28]/[a1−24] = rec+4/rec+8 origins) → the
     *    0x525264 hit.
     * PHASE 6 — THE fact_3_15vbiao SCAN (0x7EDAA8, 200 × 144, the
     *    walker @+32; @0x524E28): **the SAME −30/+27 box** → the
     *    0x5251E8 hit.
     * PHASE 7 — THE fact_hdbzq SCAN (0x779A68, 50 × 224, the walker
     *    @+12; @0x524EA0): **the origin box: rec+4−48 < x < rec+4+48
     *    && rec+8−19 < y < rec+8+19** (the −48/+48 x, −19/+19 y box)
     *    → the 0x5253A0 hit.
     * PHASE 8 — THE fact_dcjdq SCAN (0x777FD8, 50 × 136, the walker
     *    @+12; @0x524F18): **the origin box: rec+4−21 < x < rec+4+21
     *    && rec+8−14 < y < rec+8+14** → the 0x525380 hit.
     * PHASE 9 — THE fact_ddszkg SCAN (0x776B88, 50 × 104, the walker
     *    @+12; @0x524F90): **the origin box: rec+4−26 < x < rec+4+26
     *    && rec+8−17 < y < rec+8+17** (the 8gU y-box) → 0x5252E4.
     *    **THE 8gV ddszkg STATION SELECTOR (the 0x5252E4 handler —
     *    the ONLY scan whose hit does more than the common drag-
     *    start)**: adjust_key = 71; just_obj_no = t1; d_x/d_y/old_x/
     *    old_y/moving = 1 (the common); THEN **ddszkg_station ([gp-
     *    20668]→0x64835C) = the 3-way test: y < (a3−10) → 0 (the
     *    0x5253C0); else x < t0 → 1 (the 0x5253D0); else → 2 (the
     *    0x52533C li v1,2)** — the ddszkg (单刀三掷?) station position
     *    from the click's y/x vs the origin.
     * PHASE 10 — THE fact_two_obj CITIE SCAN (200 × 312, walker @+8;
     *    @0x525008): **the [+8] TYPE ∈ {91, 92}** (the v0−91 < 2
     *    sltiu @0x5250A4 — 线圈与磁铁 citie!); the SAME out-of-record
     *    element arithmetic as phase 4; the box [a2+168]/[a2+172] ±
     *    (rec+20 xf, rec+24 yf) → the 0x525234 hit.
     * PHASE 11 — THE fact_two_obj CONNECTION SCAN (200 × 312, walker
     *    @+8; @0x5250A8): **NO type filter — ALL [+8] != 0 records**
     *    (the connections, count ≤ 39 — in-record); the same box →
     *    the 0x5252C8 hit.
     * PHASE 12 — THE pic SCAN (0x648934, 200 × 16, the [gp-21540]
     *    slot; @0x525138): **the CENTER±HALF box** — the [v0] width +
     *    the (v1>>31 + v1)>>1 rounding center → x ∈ [cx−w/2, cx+w/2]
     *    && y ∈ [cy−h/2, cy+h/2] → the 0x525350 hit.
     * **THE COMMON HIT HANDLER (the 8gU drag-start @0x525204 — every
     *    scan's hit converges)**: (1) **adjust_key = <the type value>**
     *    (the per-scan li: 41 = 3_15vbiao/06_3abiao; the two_obj scans
     *    write their type); (2) **just_obj_no = <the record index>**
     *    (the [gp-26912] slot); (3) **d_x = x − origin_x; d_y = y −
     *    origin_y** (the [gp-24960]→0x648370 = d_x, [gp-29204]→
     *    0x648374 = d_y); (4) **moving = 1** (the [gp-25124]→0x64837C);
     *    (5) **old_x = x; old_y = y** (the [gp-25968]/[gp-28448]
     *    slots); (6) **return 1** (the 0x524654 epilogue). (THE
     *    0x525234/0x5252C8 two_obj handlers: **adjust_key = [fact_two_
     *    obj + 8·elem + 4]** (the COMPUTED field — for a count=1
     *    connection that's rec+4 = the record's TYPE; the 8gV finding)
     *    + just_obj_no = t1 (the element index). THE EXACT adjust_key
     *    MAP (8gV): **41 = 3_15vbiao; 51 = 06_3abiao; 1000 = note;
     *    71 = ddszkg (+ the station selector); 4000 = pic; 81 = dcjdq;
     *    12 = hdbzq; two_obj = the computed [rec+8·elem+4]; −1 = the
     *    wire (phases 1/2)**.)
     * (THE 8gU SCAN TABLE — ~12 scans: (1) ±9 dianxian points; (2)
     *    1.0 collinearity wire; (3) note x1/w/y1/h; (4) two_obj
     *    motors 93-95; (5) 06_3abiao −30/+27; (6) 3_15vbiao −30/+27;
     *    (7) hdbzq −48/+48 & −19/+19; (8) dcjdq −21/+21 & −14/+14;
     *    (9) ddszkg −26/+26 & −17/+17 (+ the station); (10) two_obj
     *    citie 91-92; (11) two_obj connections (all); (12) pic
     *    center±half. **THE REAL is deferred (8gV): the phase-4/10
     *    [rec+8]∈{91-95}-vs-flag contradiction (the dead-code oddity)
     *    + the phase-2 two-pass/sub-path tangle + the gate-inert
     *    (mouse-driven) unverifiability — the map is now COMPLETE
     *    (a future REAL is a pure transcription); the runtime data
     *    would settle the phase-4/10 semantics.**
     * THE RESULT BLOCKS: 0x525204 = **THE DRAG START**: d_x = a1,
     *    d_y = a2 (the declared drag deltas @0x648370/74), moving = 1,
     *    old_x = x, old_y = y → return; 0x525380: adjust_key = 81 +
     *    just_obj_no = a3 + a1 = x−?, a2 = y−? → falls into 0x525204.
     * THE DEPS: find_dianxian_xy (**the 8gK REAL** — dianxian_x/dianxian_y its
     *    outputs), sqrt ✓, the declared globals (adjust_dianxian_key/4c8,
     *    moving, d_x/d_y, old_x/old_y, ddszkg_station, adjust_key,
     *    just_obj_no). **THE 8gS SLOT RESOLUTIONS (phase 1 — all
     *    confirmed)**: [gp-21924]→&adjust_dianxian_no (0x6484C8);
     *    [gp-25124]→&moving (0x64837C); [gp-27628]→&adjust_dianxian_key
     *    (0x6484C4); [gp-29680]→&adjust_key; [gp-26912]→&just_obj_no;
     *    [gp-20668]→&ddszkg_station (0x64835C); [gp-32344]→&dianxian_x;
     *    [gp-24432]→&dianxian_y. The net-zero ++/-- hit artifacts (the
     *    findObject family pattern — the 0x524618/0x52461C a2++/a2--
     *    before the just_obj_no store). */
    int i, j;
    int* w;
    int* rec;

    /* PHASE 1 — the ±9 dianxian POINT scan (the mode 1/4 wires; the
     * ±9 STRICT box on each point). Hit (0x524618): adjust_dianxian_no = i;
     * moving = 1; adjust_key = −1; just_obj_no = the point index (the
     * net-zero a2++/a2-- quirk); adjust_dianxian_key = 1; return 1. */
    for (i = 0; i < 500; i++) {
        w = dianxian + i * 212;
        int mode = w[205];              /* +820 */
        if (mode == 0)
            break;                      /* the terminated list → phase 2 */
        if (mode != 1 && mode != 4)
            continue;
        int cnt = w[204];               /* +816 */
        if (cnt <= 0)
            continue;
        {
            int* pts = (int*)((char*)w + 16);
            for (j = 0; j < cnt; j++) {
                int px = pts[2*j], py = pts[2*j + 1];
                if (x > px - 9 && x < px + 9 && y > py - 9 && y < py + 9) {
                    adjust_dianxian_no = i;
                    moving = 1;
                    adjust_key = -1;
                    just_obj_no = j;
                    adjust_dianxian_key = 1;
                    return 1;
                }
            }
        }
    }

    /* PHASE 2 — the collinearity wire GEOMETRY (the mode 1/4 wires;
     * the 1.0 three-sqrt test). THE SUB-PATHS: mode1&&cnt!=0 →
     * endpoint1 + endpoint2 + segment loop; cnt==0 (mode 1 or 4) →
     * anchor1—anchor2 (0x524B10); mode4&&cnt!=0 → skip. THE UNIFIED
     * HIT: adjust_dianxian_key = 1; adjust_dianxian_no = i; adjust_key = −1;
     * return 1. */
    for (i = 0; i < 500; i++) {
        w = dianxian + i * 212;
        int mode = w[205];
        if (mode == 0)
            break;                      /* → phase 3 */
        if (mode != 1 && mode != 4)
            continue;
        int cnt = w[204];
        if (cnt == 0) {
            /* the anchor test (0x524B10): the two find_dianxian_xy
             * anchors, no points */
            find_dianxian_xy(i, 1);
            {
                int a1x = dianxian_x, a1y = dianxian_y;
                find_dianxian_xy(i, 2);
                if (fotm_collinear(a1x, a1y, dianxian_x, dianxian_y, x, y))
                    goto phase2_hit;
            }
        } else if (mode == 1) {
            /* endpoint 1 (point1 = rec+16/rec+20) */
            find_dianxian_xy(i, 1);
            if (fotm_collinear(dianxian_x, dianxian_y, w[4], w[5], x, y))
                goto phase2_hit;
            /* endpoint 2 (the LAST point) */
            find_dianxian_xy(i, 2);
            {
                int* last = (int*)((char*)w + 16 + 8 * (cnt - 1));
                if (fotm_collinear(dianxian_x, dianxian_y, last[0], last[1], x, y))
                    goto phase2_hit;
            }
            /* the segment loop (the consecutive point pairs) */
            {
                int* pts = (int*)((char*)w + 16);
                for (j = 0; j < cnt - 1; j++) {
                    if (fotm_collinear(pts[2*j], pts[2*j + 1],
                                       pts[2*j + 2], pts[2*j + 3], x, y))
                        goto phase2_hit;
                }
            }
        }
        /* mode==4 && cnt!=0 → skip */
    }
    goto phase3_start;
phase2_hit:
    adjust_dianxian_key = 1;
    adjust_dianxian_no = i;
    adjust_key = -1;
    return 1;

phase3_start:
    /* PHASE 3 — the note-array box (0x7661E8, 100×56; the flag@0
     * gate; the x1<y1<w<h STRICT box). adjust_key = 1000. */
    for (i = 0; i < 100; i++) {
        rec = zhu_shi_s + i * 14;      /* 56 B = 14 words */
        if (rec[0] == 0)
            break;                      /* → phase 4 */
        {
            int x1 = rec[1], y1 = rec[2], ww = rec[3], hh = rec[4];
            if (x > x1 && x < x1 + ww && y > y1 && y < y1 + hh) {
                fotm_hit(1000, i, x1, y1, x, y);
                return 1;
            }
        }
    }

    /* PHASE 4 — the fact_two_obj MOTOR scan ([rec+8] ∈ {93,94,95}) —
     * **DEAD (8gV)**: the create* family stores the TYPE at [rec+4],
     * the flag (0/1) at [rec+8]; the flag never matches {93,94,95} →
     * the first record falls through to phase 5. Transcribed
     * faithfully (the box is unreachable). */
    for (i = 0; i < 200; i++) {
        rec = fact_two_obj + i * 78;
        int f = rec[2];                 /* +8 — the flag */
        if (f < 93 || f > 95)
            break;                      /* → phase 5 (always) */
        {
            int* elem = rec + (f - 1) * 2;
            int xf = rec[5], yf = rec[6];
            int rx = elem[42], ry = elem[43];
            if (x > xf - rx && x < xf + rx && y > yf - ry && y < yf + ry) {
                fotm_hit(rec[1], i, xf, yf, x, y);
                return 1;
            }
        }
    }

    /* PHASE 5 — fact_06_3abiao (200×144, the walker @+32; the
     * rec+4−30 < x < rec+4+27 && rec+8−30 < y < rec+8+27 box).
     * adjust_key = 51. */
    for (i = 0; i < 200; i++) {
        rec = fact_06_3abiao + i * 36;
        if (rec[8] == 0)
            break;                      /* → phase 6 */
        {
            int ox = rec[1], oy = rec[2];
            if (x > ox - 30 && x < ox + 27 && y > oy - 30 && y < oy + 27) {
                fotm_hit(51, i, ox, oy, x, y);
                return 1;
            }
        }
    }

    /* PHASE 6 — fact_3_15vbiao (200×144, the SAME −30/+27 box).
     * adjust_key = 41. */
    for (i = 0; i < 200; i++) {
        rec = fact_3_15vbiao + i * 36;
        if (rec[8] == 0)
            break;                      /* → phase 7 */
        {
            int ox = rec[1], oy = rec[2];
            if (x > ox - 30 && x < ox + 27 && y > oy - 30 && y < oy + 27) {
                fotm_hit(41, i, ox, oy, x, y);
                return 1;
            }
        }
    }

    /* PHASE 7 — fact_hdbzq (50×224, the walker @+12; the rec+4−48 <
     * x < rec+4+48 && rec+8−19 < y < rec+8+19 box). adjust_key = 12. */
    for (i = 0; i < 50; i++) {
        rec = fact_hdbzq + i * 56;
        if (rec[3] == 0)
            break;                      /* → phase 8 */
        {
            int ox = rec[1], oy = rec[2];
            if (x > ox - 48 && x < ox + 48 && y > oy - 19 && y < oy + 19) {
                fotm_hit(12, i, ox, oy, x, y);
                return 1;
            }
        }
    }

    /* PHASE 8 — fact_dcjdq (50×136, the walker @+12; the rec+4−21 <
     * x < rec+4+21 && rec+8−14 < y < rec+8+14 box). adjust_key = 81. */
    for (i = 0; i < 50; i++) {
        rec = fact_dcjdq + i * 34;
        if (rec[3] == 0)
            break;                      /* → phase 9 */
        {
            int ox = rec[1], oy = rec[2];
            if (x > ox - 21 && x < ox + 21 && y > oy - 14 && y < oy + 14) {
                fotm_hit(81, i, ox, oy, x, y);
                return 1;
            }
        }
    }

    /* PHASE 9 — fact_ddszkg (50×104, the walker @+12; the rec+4−26 <
     * x < rec+4+26 && rec+8−17 < y < rec+8+17 box). adjust_key = 71
     * + **THE STATION SELECTOR**: y < oy−10 → 0; else x < ox → 1;
     * else → 2. */
    for (i = 0; i < 50; i++) {
        rec = fact_ddszkg + i * 26;
        if (rec[3] == 0)
            break;                      /* → phase 10 */
        {
            int ox = rec[1], oy = rec[2];
            if (x > ox - 26 && x < ox + 26 && y > oy - 17 && y < oy + 17) {
                fotm_hit(71, i, ox, oy, x, y);
                ddszkg_station = (y < oy - 10) ? 0 : (x < ox) ? 1 : 2;
                return 1;
            }
        }
    }

    /* PHASE 10 — the fact_two_obj CITIE scan ([rec+8] ∈ {91,92}) —
     * **DEAD (8gV)**: the flag never matches {91,92} → phase 11. */
    for (i = 0; i < 200; i++) {
        rec = fact_two_obj + i * 78;
        int f = rec[2];
        if (f < 91 || f > 92)
            break;                      /* → phase 11 (always) */
        {
            int* elem = rec + (f - 1) * 2;
            int xf = rec[5], yf = rec[6];
            int rx = elem[42], ry = elem[43];
            if (x > xf - rx && x < xf + rx && y > yf - ry && y < yf + ry) {
                fotm_hit(rec[1], i, xf, yf, x, y);
                return 1;
            }
        }
    }

    /* PHASE 11 — the fact_two_obj CONNECTION scan (**NO type filter —
     * ALL [rec+8] != 0 records**; the variable-radius box xf±[rec+168],
     * yf±[rec+172] — **adjust_key = [rec+4] = the record's TYPE**). */
    for (i = 0; i < 200; i++) {
        rec = fact_two_obj + i * 78;
        int f = rec[2];                 /* +8 — the flag */
        if (f == 0)
            break;                      /* → phase 12 */
        {
            int* elem = rec + (f - 1) * 2;   /* f=1 → rec */
            int xf = rec[5], yf = rec[6];
            int rx = elem[42], ry = elem[43];
            if (x > xf - rx && x < xf + rx && y > yf - ry && y < yf + ry) {
                fotm_hit(rec[1], i, xf, yf, x, y);
                return 1;
            }
        }
    }

    /* PHASE 12 — the pic scan (0x648934, 200×16; the [entry+12] B-ptr
     * guard; **the CENTER±HALF box** — the literal pointer chase
     * [entry+0]→[·]→{+4 width, +8 height} (the 8gW finding: the
     * semantics need saveToFile/loadOriginalImage, but the chase is
     * transcribed literally)). adjust_key = 4000. */
    for (i = 0; i < 200; i++) {
        int* e = pic + i * 4;           /* the 16-B entry */
        if (e[3] == 0)                  /* +12 — the B-ptr guard */
            break;                      /* → return 0 (the last phase) */
        {
            int* P = (int*)e[0];        /* +0 — the image-descriptor ptr */
            int* Q = (int*)P[0];        /* [P+0] — the chase */
            int cx = e[1], cy = e[2];   /* +4, +8 — the center */
            int hw = Q[1] / 2;          /* [Q+4] / 2 — the width/2 */
            int hh = Q[2] / 2;          /* [Q+8] / 2 — the height/2 */
            if (x > cx - hw && x < cx + hw && y > cy - hh && y < cy + hh) {
                fotm_hit(4000, i, cx, cy, x, y);
                return 1;
            }
        }
    }

    return 0;   /* no hit — findObject's tail → find_obj_to_move's 0 */
}

/* The shared terminal-table block (8gJ/8gK — both scan chains): */
extern int fact_dcjdq[];   /* the 8fL definition below — the fwd for
                              both scan chains */

struct DCDTrip { int id; int dx; int dy; };   /* the BYTE offsets */

/* The (id,dx,dy) terminal tables — SHARED by the two scanners:
 * dcd_find_terminal (8gJ — the ±6 hitbox scan) and fdx_scan_array
 * (8gK — find_dianxian_xy's reverse-id resolution). The same six
 * arrays, the same offsets (verified twice — the two functions'
 * handler clusters agree). */
static const DCDTrip t_ddszkg[3] = {
    { 24, 28, 32 }, { 36, 40, 44 }, { 56, 60, 64 } };
static const DCDTrip t_dcjdq[4] = {
    { 40, 44, 48 }, { 52, 56, 60 },
    { 68, 72, 76 }, { 80, 84, 88 } };
static const DCDTrip t_hdbzq[4] = {
    { 96, 100, 104 }, { 124, 116, 120 },
    { 128, 132, 136 }, { 156, 148, 152 } };
static const DCDTrip t_biao[3] = {
    { 40, 44, 48 }, { 64, 68, 72 }, { 76, 80, 84 } };

/* find_dianxian_xy's reverse-id scan — the machine's SIX stages (the
 * same terminated lists + the same id offsets as do_creat_dianxian's
 * chain). On a match it returns 1 with *px/*py = the terminal's SCREEN
 * coordinates (origin + the delta pair — the handler cluster
 * @0x523E7C-0x524454); on no match it returns 0 with *pCount = the
 * stage's loop counter (the machine's tail leftover — dianxian_y's no-match
 * value; the counter = the first zero-guard index, or n on
 * exhaustion). */
static int fdx_scan_array(int* arr, int n, int strideB, int guardB,
                          int idWanted, int* px, int* py,
                          const DCDTrip* terms, int nterms, int* pCount)
{
    int i;
    for (i = 0; i < n; i++, arr += strideB / 4) {
        if (*(int*)((char*)arr + guardB) == 0)
            break;                    /* the terminated list (the beqz) */
        int j;
        for (j = 0; j < nterms; j++) {
            if (idWanted == *(int*)((char*)arr + terms[j].id)) {
                *px = arr[1] + *(int*)((char*)arr + terms[j].dx);  /* +4 + dx */
                *py = arr[2] + *(int*)((char*)arr + terms[j].dy);  /* +8 + dy */
                return 1;
            }
        }
    }
    *pCount = i;
    return 0;
}

int VLECanvasView::find_dianxian_xy(int n, int end)
{
    /* @0x5237D8 (3216 B — DECODED REAL 8gK: THE WIRE-ENDPOINT GEOMETRY
     * RESOLVER — find_obj_to_move's phase-1 wire test calls it
     * (this, n, 1) + (this, n, 2) ×2 pairs. THE MACHINE: dispatch on
     * end (1 → [gp... the b==1 chain @0x523B3C; 2 → the b==2 chain
     * @0x523800; else → **return 2** — the dead path, v0 = 2 from the
     * 0x5237EC delay-slot li). THE TWO CHAINS ARE THE SAME CODE with
     * a different id source: b == 1 compares **wire[+8]** (end1),
     * b == 2 compares **wire[+12]** (end2) — against the six arrays'
     * id fields (the SAME terminated lists + the SAME id offsets as
     * do_creat_dianxian's hitbox chain — the DCDTrip tables shared).
     * ON A MATCH the handler cluster (@0x523E7C-0x524454 — 24 handlers,
     * the per-array/per-terminal coordinate math) computes the
     * terminal's SCREEN coordinates and the shared tail (@0x523B24 /
     * @0x523E64 — the two chains' copies) stores **dianxian_x = x; dianxian_y =
     * y** (the [gp-32344]/[gp-24432] slots → 0x6483A8/AC). THE
     * two_obj handler's SPECIAL (0x523E7C/0x523F00): the element =
     * the LAST one (k = count−1 — **NO show_sign shift here**, unlike
     * do_creat_dianxian's scan); the A-id match → the A-set delta
     * (+40/+44), the B-id match → the B-set (+104/+108); the origin =
     * **+20/+24** (xf/yf — the SAME pair the hitbox scan uses — the
     * 8gJ-fix cross-confirmation). THE NO-MATCH leftover (all six
     * stages exhausted): dianxian_x = **&dianxian[n]** (the record POINTER
     * as the anchor — the caller's |(int)dist((x,y), dianxian_x) − sum| ≤ K
     * test fails on the pointer garbage → inert), dianxian_y = stage 6's
     * loop counter. THE RETURN (v0 = &dianxian_x — the store-sequence
     * leftover) is **DEAD at ALL FOUR call sites** (find_obj_to_move
     * reads dianxian_x/dianxian_y via the slots — 0x52475C/0x524768 etc.). */
    int* wire = dianxian + n * 212;   /* the 848-B stride */
    int idWanted;
    int px = 0, py = 0, cnt = 0, hit = 0;

    if (end == 1)
        idWanted = wire[2];           /* +8 — end1 */
    else if (end == 2)
        idWanted = wire[3];           /* +12 — end2 */
    else
        return 2;                     /* the machine's dead path */

    /* Stage 1 — fact_two_obj (the SPECIAL: the last-element
     * resolution + the A/B dual point sets + the +20/+24 origin). */
    {
        int i;
        for (i = 0; i < 200; i++) {
            int* rec = fact_two_obj + i * 78;
            int cntR = rec[2];               /* +8 — the count */
            char* elem;
            if (cntR == 0)
                break;                       /* the terminator */
            elem = (char*)rec + 8 * (cntR - 1);   /* the LAST element */
            if (idWanted == rec[7]) {        /* +28 — the A id */
                px = rec[5] + *(int*)(elem + 40);   /* xf + dxA */
                py = rec[6] + *(int*)(elem + 44);   /* yf + dyA */
                hit = 1;
                break;
            }
            if (idWanted == rec[8]) {        /* +32 — the B id */
                px = rec[5] + *(int*)(elem + 104);  /* xf + dxB */
                py = rec[6] + *(int*)(elem + 108);  /* yf + dyB */
                hit = 1;
                break;
            }
        }
    }
    /* Stages 2-6 — the (id,dx,dy)-triple arrays (the origins +4/+8). */
    if (!hit) {
        if (fdx_scan_array(fact_ddszkg, 50, 104, 12, idWanted,
                           &px, &py, t_ddszkg, 3, &cnt))
            hit = 1;
        else if (fdx_scan_array(fact_dcjdq, 50, 136, 12, idWanted,
                                &px, &py, t_dcjdq, 4, &cnt))
            hit = 1;
        else if (fdx_scan_array(fact_hdbzq, 50, 224, 12, idWanted,
                                &px, &py, t_hdbzq, 4, &cnt))
            hit = 1;
        else if (fdx_scan_array(fact_3_15vbiao, 200, 144, 32, idWanted,
                                &px, &py, t_biao, 3, &cnt))
            hit = 1;
        else if (fdx_scan_array(fact_06_3abiao, 200, 144, 32, idWanted,
                                &px, &py, t_biao, 3, &cnt))
            hit = 1;
    }
    if (hit) {
        dianxian_x = px;
        dianxian_y = py;
    } else {
        /* the machine's no-match leftover (inert — see above) */
        dianxian_x = (int)wire;
        dianxian_y = cnt;
    }
    return (int)&dianxian_x;    /* the machine's v0 leftover — DEAD at all
                             four call sites */
}

/* The do_creat_dianxian scan chain (8gJ — the wire-creation round): the
 * vendor INLINES six terminated-list scans into the 5936-B body; the
 * helpers below are behaviourally identical (the scan order, the
 * break-on-zero-guard, and the STRICT ±6 box — the slt −6/+6 pairs:
 * x > p−6 && x < p+6). The six arrays + their (id,dx,dy) terminal
 * triples, verified offset-by-offset against the handler cluster
 * @0x530888-0x530CA4 (the a1 = [cursor−off] loads — each handler's
 * cursor offset differs per array, the id offset is the record's):
 *   1. fact_two_obj (200×312) — SPECIAL (dcd_find_terminal's own loop):
 *      the count@+8 doubles as the list terminator; the element index
 *      k = count−1+(show_sign != 0) (the t6 = sltu shift @0x52F6A0 —
 *      the [gp-21516] slot → 0x7656E4 = show_sign); TWO point sets
 *      share k: A @+40+8k (id @+28), B @+104+8k (id @+32); the origins
 *      +20/+24 (xf/yf — the 8gJ-fix: the cursor t2 = rec+8, so the
 *      machine's [t2+12]/[t2+16] = +20/+24 — the SAME origin pair
 *      find_dianxian_xy's handlers read). (The A-hit's y-upper recheck
 *      @0x530054 + the B-hit's @0x530070 are the compiler's split of
 *      the same 4-way box.)
 *   2. fact_ddszkg (50×104): guard +12; origins +4/+8; triples
 *      (24,28,32), (36,40,44), (56,60,64).
 *   3. fact_dcjdq (50×136): guard +12; (40,44,48), (52,56,60),
 *      (68,72,76), (80,84,88).
 *   4. fact_hdbzq (50×224): guard +12; (96,100,104), (124,116,120),
 *      (128,132,136), (156,148,152) — id2/id4 AFTER the pair (the
 *      packed-struct quirk).
 *   5/6. fact_3_15vbiao + fact_06_3abiao (200×144): guard +32;
 *      (40,44,48), (64,68,72), (76,80,84) — the SAME handler targets
 *      (0x530940/0x5308F4/0x5308AC phase A; 0x530A70/0x530A40/0x530A04
 *      phase B — the cursor offsets differ per array).
 * (The guard/stride/count table MATCHES judge_name's 8fR table — the
 * same six arrays, the same flag offsets. The zero-guard = the
 * terminated list: the create* family fills slots contiguously from 0,
 * so the first zero ends the array's scan — the machine's beqz exits
 * the WHOLE array loop, not just the record.) */
static int dcd_scan_terminals(int* arr, int n, int strideB, int guardB,
                              int x, int y,
                              const DCDTrip* trips, int ntrips, int* pid)
{
    int i;
    for (i = 0; i < n; i++, arr += strideB / 4) {
        if (*(int*)((char*)arr + guardB) == 0)
            break;                    /* the terminated list (the beqz) */
        int ox = arr[1];              /* +4 — the origin x */
        int oy = arr[2];              /* +8 — the origin y */
        int j;
        for (j = 0; j < ntrips; j++) {
            int px = ox + *(int*)((char*)arr + trips[j].dx);
            int py = oy + *(int*)((char*)arr + trips[j].dy);
            if (x > px - 6 && x < px + 6 && y > py - 6 && y < py + 6) {
                *pid = *(int*)((char*)arr + trips[j].id);
                return 1;
            }
        }
    }
    return 0;
}

static int dcd_find_terminal(int x, int y, int* pid)
{
    /* Scan 1 — fact_two_obj (the count-guard + the show_sign k-shift +
     * the A/B dual point sets). */
    int i;
    for (i = 0; i < 200; i++) {
        int* rec = fact_two_obj + i * 78;       /* the 312-B stride */
        int cnt = rec[2];                       /* +8 — the count */
        if (cnt == 0)
            break;                              /* the terminator */
        int k = cnt - 1 + (show_sign != 0);     /* the t6 shift */
        int* pA = rec + 10 + k * 2;             /* +40 + 8k */
        int* pB = rec + 26 + k * 2;             /* +104 + 8k */
        int xA = rec[5] + pA[0];                /* +20 (xf) + dxA — the
                                                   8gJ-fix: the machine's
                                                   cursor t2 = rec+8, so
                                                   [t2+12] = +20, NOT +12 */
        int yA = rec[6] + pA[1];                /* +24 (yf) + dyA */
        int xB = rec[5] + pB[0];
        int yB = rec[6] + pB[1];
        if (x > xA - 6 && x < xA + 6 && y > yA - 6 && y < yA + 6) {
            *pid = rec[7];                      /* +28 — the A id */
            return 1;
        }
        if (x > xB - 6 && x < xB + 6 && y > yB - 6 && y < yB + 6) {
            *pid = rec[8];                      /* +32 — the B id */
            return 1;
        }
    }
    /* Scans 2-6 — the (id,dx,dy)-triple shape (the tables at the top —
     * shared with fdx_scan_array). */
    {
        if (dcd_scan_terminals(fact_ddszkg, 50, 104, 12, x, y,
                               t_ddszkg, 3, pid))
            return 1;
        if (dcd_scan_terminals(fact_dcjdq, 50, 136, 12, x, y,
                               t_dcjdq, 4, pid))
            return 1;
        if (dcd_scan_terminals(fact_hdbzq, 50, 224, 12, x, y,
                               t_hdbzq, 4, pid))
            return 1;
        if (dcd_scan_terminals(fact_3_15vbiao, 200, 144, 32, x, y,
                               t_biao, 3, pid))
            return 1;
        if (dcd_scan_terminals(fact_06_3abiao, 200, 144, 32, x, y,
                               t_biao, 3, pid))
            return 1;
    }
    return 0;
}

/* The no-free-wire message (the Phase B exhaustion path — @0x5D111C,
 * 25 B — the ASCII '!' tail \x21, NOT the fullwidth ！): */
#define GBK_DAOXIAN_QUANYONG \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xbc\xcf\xdf" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\x21" \
    /* 实验室中的导线已经用完了! @0x5D111C */

int VLECanvasView::do_creat_dianxian(int x, int y)
{
    /* @0x52F660 (5936 B — DECODED REAL 8gJ: THE WIRE CREATION —
     * findObject's creat_key == −1 tail. THE TWO PHASES, gated on
     * dianxian_lian1 (@0x52F68C — the [gp-32036] slot → 0x648378):
     *
     * PHASE B (lian1 == 0 — THE FIRST ENDPOINT): scan the 500 wires'
     * mode field (+820 — do_found_lian2's 0xff9696fa marker vs 0 =
     * free); **THE slti-498 QUIRK** (@0x52F6C0 → the merge @0x5300E8 —
     * the delay-slot slti OVERWRITES the zero v0 before the branch):
     * the found slot is accepted only if index < 498 (slots 498/499 →
     * the message path!); no free slot in 0..499 → the message path:
     * caption "" (@0x5CF380 — the de−3200 QString ctor) +
     * tr('实验室中的导线已经用完了!') + warning(this, caption, msg,
     * QString(), QString(), QString(), 0, −1) — the machine's THREE
     * identical [slot 0x6451BC] loads = the CSE'd empty-QString + the
     * INLINED defaults (sel1 = 0, sel2 = −1); the 28(sp) −1 spill =
     * the 8th arg) → **return 0**. Else just_obj_no = idx (the
     * [gp-26912] slot → 0x7656F4 — THE WIRE-INDEX GLOBAL — stored at
     * 0x53010C in the b's delay slot); THE SCAN CHAIN
     * (dcd_find_terminal); terminal hit → **[wire+8] = id** (THE FIRST
     * ENDPOINT — the handler cluster's sw ...,8(v1) delay-slot stores)
     * + do_found_lian1(x, y) (the adoption — it sets lian1 = 1) →
     * **return 1**; no hit → **return 0** (the click is ignored).
     *
     * PHASE A (lian1 != 0 — THE SECOND ENDPOINT / BEND POINTS): the
     * scan chain directly; terminal hit → THE COMMON TAIL (@0x5308B4):
     * **[wire+12] = id ALWAYS** (the 0x5308E0 delay-slot store); if
     * ([wire+8] != id) → do_found_lian2() (the connection COMPLETE —
     * it zeroes lian1 + writes the +820 marker + the +824 jie_dot_no
     * counter) → **return 2**; else (the SAME endpoint — the self-
     * click) → **return 1**. NO hit → THE BEND PATH (@0x52FFB4):
     * cnt = [wire+816]; **if (cnt >= 99) → THE RESET (the slti-99
     * @0x52FFEC — the 100-point cap): [wire+820] = 0; dianxian_lian1
     * = 0; [wire+816] = 0; m_original.resize(0, 0) (the this+188
     * QPixmap @0x530914) → return −1** (findObject's tail → the
     * '已超过最大节点数，电线创建无效' message); else **the count
     * store FIRST** ([wire+816] = cnt+1 @0x53001C), then the point
     * (x, y) @ +16+8·cnt, then do_found_lian1(x, y) → return 1.
     *
     * The 848-stride wire record: name@+0, the +4 sentinel
     * 0xff9696fa, +8 = end1 id, +12 = end2 id, points@+16 (100×(x,y)),
     * +816 = the point count, +820 = the mode/marker, +824 = the
     * counter. (The 848·idx multiplies — the compiler's shift chains
     * (a<<7 − a<<3 + a)<<3 − ... + a — are just ×848.) */
    int id = 0;
    int* w;
    if (dianxian_lian1) {
        /* PHASE A — the second endpoint / the bend points */
        if (dcd_find_terminal(x, y, &id)) {
            w = dianxian + just_obj_no * 212;   /* the 848-B stride */
            w[3] = id;                          /* +12 = end2 (ALWAYS) */
            if (w[2] != id) {                   /* +8 = end1 */
                do_found_lian2();
                return 2;
            }
            return 1;                           /* the self-click */
        }
        w = dianxian + just_obj_no * 212;
        int cnt = w[204];                       /* +816 */
        if (cnt >= 99) {                        /* the 100-point cap */
            w[205] = 0;                         /* +820 — the reset */
            dianxian_lian1 = 0;
            w[204] = 0;
            m_original.resize(0, 0);
            return -1;
        }
        w[204] = cnt + 1;                       /* the count FIRST */
        {
            int* p = (int*)((char*)w + 16 + cnt * 8);
            p[0] = x;
            p[1] = y;
        }
        do_found_lian1(x, y);
        return 1;
    }
    /* PHASE B — the first endpoint: the free-slot search */
    {
        int idx = -1;
        int i;
        for (i = 0; i < 500; i++) {
            if (dianxian[i * 212 + 205] == 0) {
                idx = i;
                break;
            }
        }
        if (idx < 0 || idx >= 498) {            /* the slti-498 quirk */
            QString caption("");
            QString msg = tr(GBK_DAOXIAN_QUANYONG);
            NK2MessageBox::warning(this, caption, msg, QString(),
                                   QString(), QString(), 0, -1);
            return 0;
        }
        just_obj_no = idx;
    }
    if (dcd_find_terminal(x, y, &id)) {
        w = dianxian + just_obj_no * 212;
        w[2] = id;                              /* +8 = end1 */
        do_found_lian1(x, y);
        return 1;
    }
    return 0;
}

void VLECanvasView::moveCiTie()
{
    /* @0x525EE4 (516 B — DECODED REAL 8gH: THE 磁贴 (type-91 citie) DRAG —
     * mouseMove's moving_citie target. THE MACHINE:
     * rec = &fact_two_obj[adjust_citie] (the 312 stride); dy = raw588 −
     * adjust_citie_y; **d2 = dbl@rec+256 − (double)dy** (the drag delta on the
     * physical quantity); THE CLAMP (the half-store quirk!): w256[0] =
     * d2's LSW UNCONDITIONALLY; then if (97.5 < d2) → dbl256 = **97.0**
     * ({0, 0x40584000} @0x5D0EE0); else if (d2 < 60.0) → dbl256 = 60.0
     * ({0, 0x404E0000} @0x5D0EE8); ELSE (60.0 <= d2 <= 97.5) → **the
     * HALF-STORE state** (d2's LSW @256 + the OLD MSW @260 — the
     * compiler's split FP-pair stores around the branches — transcribed
     * via the word-level union). Then: frac = newdbl256 − (double)
     * (int)olddbl256 (the cvt.w.d + cvt.d.w round-trip); **dbl@rec+240
     * = ((−frac) × dbl@264 × dbl@272) / 200.0** ({0, 0x40690000} @
     * 0x5D0EF0 — the explicit mul/div chain); adjust_citie_y = raw588; THE HLS
     * PRELUDE (fact_to_obj → make_dlk_link → NK2_Write_hls → **J =
     * I (the DELAY-SLOT store @0x526064 — BEFORE NK2_HLS_fun)** →
     * NK2_HLS_fun → write_answer → make_dlk_apart → redraw tail).
     * (dbl@240 — procTiming phase 7's auto-clear field! |dbl240| >
     * 4.434e-05 → zeroed.) */
    int* rec = (int*)((char*)fact_two_obj + adjust_citie * 312);
    int raw588 = *(int*)(void*)&m_coords576[3];
    int dy = raw588 - adjust_citie_y;
    unsigned int* w256 = (unsigned int*)((char*)rec + 256);
    union { double d; unsigned int w[2]; } uo, un, uc, ur;
    uo.w[0] = w256[0]; uo.w[1] = w256[1];     /* the old dbl256 */
    un.d = uo.d - (double)dy;                 /* d2 */
    w256[0] = un.w[0];                        /* the LSW — unconditional */
    if (97.5 < un.d) {
        uc.d = 97.0;
        w256[0] = uc.w[0]; w256[1] = uc.w[1];
    } else if (un.d < 60.0) {
        uc.d = 60.0;
        w256[0] = uc.w[0]; w256[1] = uc.w[1];
    }
    /* else: THE HALF-STORE state (the quirk) */
    ur.w[0] = w256[0]; ur.w[1] = w256[1];     /* the read-back */
    double frac = ur.d - (double)(int)uo.d;
    double r = -frac;
    r = r * *(double*)((char*)rec + 264);
    r = r * *(double*)((char*)rec + 272);
    r = r / 200.0;
    *(double*)((char*)rec + 240) = r;
    adjust_citie_y = raw588;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;                            /* the delay-slot store */
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

void VLECanvasView::moveWenDuJiYeMian()
{
    /* @0x5260E8 (448 B — DECODED REAL 8gH: THE 温度计 (type-85) DRAG —
     * mouseMove's moving_yemian + type 85 target. THE MACHINE: rec =
     * &fact_two_obj[adjust_yemian]; **d = (double)(raw588 − rec[6]
     * (+24))**; THE CLEAN CLAMP: if (46.0 < d) → dbl@264 = 46.0
     * ({0, 0x40470000} @0x5D0EF8); else dbl264 = d; then if (d < −45.0)
     * → dbl264 = −45.0 ({0, 0xC0468000} @0x5D0F00) — i.e.
     * dbl264 = clamp(d, −45.0, 46.0); then **rec+16 (INT) =
     * (dbl@256 < dbl@264) ? 1 : 0** (the comparison flag); THE HLS
     * PRELUDE + redraw. */
    int* rec = (int*)((char*)fact_two_obj + adjust_yemian * 312);
    int raw588 = *(int*)(void*)&m_coords576[3];
    double d = (double)(raw588 - rec[6]);     /* +24 */
    if (d > 46.0)
        d = 46.0;
    else if (d < -45.0)
        d = -45.0;
    *(double*)((char*)rec + 264) = d;
    *(int*)((char*)rec + 16) =
        (*(double*)((char*)rec + 256) < d) ? 1 : 0;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

void VLECanvasView::moveShuiWeiJiYeMian()
{
    /* @0x5262A8 (416 B — DECODED REAL 8gH: THE 水位计 (type-84) DRAG —
     * mouseMove's moving_yemian + type 84 target. THE MACHINE: the same
     * clamp shape as moveWenDuJiYeMian with **34.0** ({0, 0x40410000} @
     * 0x5D0F08) / **−19.0** ({0, 0xC0330000} @0x5D0F10): dbl@264 =
     * clamp((double)(raw588 − rec[6]), −19.0, 34.0); then **rec+16 =
     * ((dbl@256 + 0.008566864) < dbl@264) ? 1 : 0** — **the K double
     * ({0x054FD1AC, 0x3F818B81} @0x5CD2B0/B4 — the mouseRelease/find_
     * obj_to_move pair — the add.d BEFORE the compare)**; THE HLS
     * PRELUDE + redraw. */
    int* rec = (int*)((char*)fact_two_obj + adjust_yemian * 312);
    int raw588 = *(int*)(void*)&m_coords576[3];
    double d = (double)(raw588 - rec[6]);     /* +24 */
    if (d > 34.0)
        d = 34.0;
    else if (d < -19.0)
        d = -19.0;
    *(double*)((char*)rec + 264) = d;
    union { double d; unsigned int w[2]; } uk;
    uk.w[0] = 0x054FD1AC;                     /* the LSW — @0x5CD2B0 */
    uk.w[1] = 0x3F818B81;                     /* the MSW — @0x5CD2B4 */
    *(int*)((char*)rec + 16) =
        (*(double*)((char*)rec + 256) + uk.d < d) ? 1 : 0;
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

void VLECanvasView::moveHuaPian()
{
    /* @0x526448 (456 B — DECODED REAL 8gH: THE 滑片 (hdbzq — type-12
     * 变阻器 slider) DRAG — mouseMove's moving_huapian target. THE
     * MACHINE (the 8fE note confirmed: the lwc1 $f6,584 @0x526470 —
     * raw584): rec = &fact_hdbzq[adjust_huapian] (the 224 stride);
     * **t = ((double)(float)raw584 − ((double)(float)rec[1] (+4) −
     * 23.0)) / 46.0 × 100.0** (the cvt.s.w/cvt.d.s chain — {0,
     * 0x40370000} = 23.0 @0x5D0F18; 46.0 @0x5D0EF8; 100.0 {0,
     * 0x40590000} @0x5CDDC0); i = (int)t (cvt.w.d); **f = (float)i /
     * 100.0f** ({0x42C80000} @0x5D1BD4 — the div.s); THEN THE TRIPLE
     * CLAMP (the FLOAT compares): f < 0.0 → **dbl@rec+40 = 0.0** (the
     * mtc1-zero pair); f > **1.0f** ({0x3F800000} @0x5CD9F8) →
     * **dbl@rec+40 = 0.008566864** (the K pair @0x5CD2B0/B4 — the
     * ODD upper clamp); else dbl@rec+40 = (double)f. **THE rec+40
     * DOUBLE — findObject's hdbzq hitbox driver (the a0 = (int)
     * (float)(d × 93.0/60.0) slider scale!)** — the drag moves the
     * hitbox. THE HLS PRELUDE + redraw. */
    int* rec = (int*)((char*)fact_hdbzq + adjust_huapian * 224);
    int raw584 = *(int*)(void*)&m_coords576[2];
    int r4 = rec[1];                          /* +4 */
    double t = ((double)(float)raw584
                - ((double)(float)r4 - 23.0)) / 46.0 * 100.0;
    float f = (float)(int)t / 100.0f;
    double* pd = (double*)((char*)rec + 40);
    if (f < 0.0f) {
        *pd = 0.0;
    } else {
        union { double d; unsigned int w[2]; } uk;
        uk.w[0] = 0x054FD1AC;                 /* the LSW — @0x5CD2B0 */
        uk.w[1] = 0x3F818B81;                 /* the MSW — @0x5CD2B4 */
        if (1.0f < f)
            *pd = uk.d;                       /* the odd upper clamp */
        else
            *pd = (double)f;
    }
    fact_to_obj();
    make_dlk_link();
    NK2_Write_hls();
    J = I;
    NK2_HLS_fun();
    write_answer();
    make_dlk_apart();
    redraw();
}

void VLECanvasView::moveOther()
{
    /* @0x526EA4 (2140 B — DECODED 8gI, COMMENT-ONLY: THE GENERIC DRAG
     * RENDERER — mouseMove's byte600/moving target. WHY COMMENT-ONLY:
     * the 504-line branch tree with **14 VLPainter::Rectangle call
     * sites** (527024/527094/527128/52719c/5273f4/527430/527490/
     * 5274cc/52753c/527590/5275e8/527624/52767c/5276b8) — the full
     * per-path coordinate math lands with the render round. THE
     * STRUCTURE (checkpoint):
     * 0. adjust_key == −1 → THE WIRE-POINT PATH (0x527260): if
     *    adjust_dianxian_key == 1 → 0x527338; else the wire-point draw (the
     *    dianxian base + adjust_dianxian_no + just_obj_no — the wire-mode
     *    point being dragged).
     * 1. THE SETUP: **m_back = m_screen** (QPixmap::operator= @0x526EF4
     *    — the drag ghost base); VLPainter painter(sp+40, &m_screen);
     *    QColor c(sp+32); **c.setRgb(0, 255, 255) — CYAN**;
     *    painter.setPen(**the QColor overload** — NOT QPen!
     *    _ZN8QPainter6setPenERK6QColor @0x526F48); setBrush(NoBrush).
     * 2. THE DISPATCH on adjust_key (the slti-52 DEAD quirk —
     *    overwritten by slti-86): == −1 → the wire path; < 56 →
     *    0x5270AC (whose bnez → 0x5272FC ALWAYS — v0 = 1 held); < 86
     *    → 0x5272CC; == 1000 → 0x5274E4 (the note); < 1001 → 0x5273A0;
     *    == 4000 → **THE PIC PATH** (0x526FB0 — decoded); else →
     *    0x5271C4.
     * 3. THE PIC PATH (adjust_key == 4000 — THE PICTURE OBJECT —
     *    FULLY DECODED): j = just_obj_no; **pic[j] (the 16-B entries —
     *    [pic+j*16] → the image struct: +4 = w, +8 = h)**; the
     *    centering halves: (w + (w>>31... the srl/addu/sra ROUNDING
     *    idiom))/2 — **THE AXES TRANSPOSED (the quirk): the x-span uses
     *    ± h/2 and the y-span uses ± w/2**; TWO RECTANGLES per image —
     *    **the drag GHOST**: Rectangle((old_x−d_x)−h/2, (old_y−d_y)−
     *    w/2, (old_x−d_x)+h/2, (old_y−d_y)+w/2) — the OLD position —
     *    then Rectangle((raw584−d_x)−h/2, (raw588−d_y)−w/2, ...+h/2,
     *    ...+w/2) — the CURRENT position; then b 0x5271B0.
     * 4. THE TAILS: repaint(0, 0, crect.w, crect.h, FALSE) @0x527208
     *    (the rect().width()/height() identity — the 8gC pattern);
     *    redraw() @0x5272B0; the QPainter destructor ×2 (the painter
     *    teardown sites).
     * THE DEPS: VLPainter (8eE REAL ✓), QColor ✓, QPixmap ✓, repaint ✓,
     * pic/old_x/old_y/d_x/d_y declared ✓ — NOTHING blocks it; the
     * comment-only status is PURELY the 14-path math volume. */
}

int VLECanvasView::createObject()
{
    /* @0x553f2c (1108 B — DECODED via the 8fC mini-emulator trace): the
     * creat_key dispatcher — the vendor's binary-search switch over the
     * key global (creat_key @0x7656E8) with the 26 machine-verified cases
     * (the enum E_CREATE_KEY) → the create* tail calls (jr t9). The
     * default: return (the epilogue move v0,zero @0x5540ec — the void
     * return with the zeroed v0 artifact). The vendor's tree also carries
     * the DEAD li artifacts (2,3,5,13,21,22,51,82,83,86,96,2001,3000 —
     * they trace to the default — not cases). */
    switch (creat_key) {
    case E_KEY_1:    return createDianZhuShi();      
    case E_KEY_4:    return createShuZiFuTeBiao();   
    case E_KEY_6:    return createDengPao();         
    case E_KEY_7:    return createDanDanKaiGuan();   
    case E_KEY_8:    return createBaoXianShi();      
    case E_KEY_12:   return createBianZhuQi();       
    case E_KEY_14:   return createBianZhuXiang();    
    case E_KEY_23:   return createGanDianChiZhu();   
    case E_KEY_24:   return createXuDianChiZhu();    
    case E_KEY_25:   return createDianChi9V();       
    case E_KEY_41:   return createPuTongFuTeBiao();  
    case E_KEY_52:   return createDianLiuJi();       
    case E_KEY_53:   return createShuZiOuMuBiao();   
    case E_KEY_54:   return createWanYongBiao();     
    case E_KEY_55:   return createWeiAnBiao();       
    case E_KEY_61:   return createXinHaoDeng();      
    case E_KEY_62:   return createDianLing();        
    case E_KEY_81:   return createJiDianQi();        
    case E_KEY_84:   return createShuiWeiJi();       
    case E_KEY_85:   return createWenDuJi();         
    case E_KEY_91:   return createXianQuanChiTie();  
    case E_KEY_94:   return createZhiLiuDianDongJi();
    case E_KEY_95:   return createZhiLiuFaDianJi();  
    case E_KEY_1000: return createZhuShi();          
    case E_KEY_2000: return createHeiHeZi();         
    case E_KEY_4000: return createTuPian();          
    default: return 0;  /* @0x5540e8 — move v0,zero; jr ra — the INT 0 */
    }
    return 0;   /* unreachable-with-empty-cases — the create* chain's value
                   (the int assumption — §38en) */
}


int judge_name(const QString&);   /* fwd decl — the definition is below (8fR);
                                   * HOISTED here in 8fT so the create-family
                                   * implementations among the stubs can call it */

/* The 26 create* stubs — the createObject dispatch targets (the bodies
 * land in the create-family rounds; the names/addresses per the header). */
#define GBK_DIANZHUSI \
    "\xb5\xe7\xd7\xe8\xcb\xbf" /* 电阻丝 @0x5CEB28 — the resistance wire name */

#define GBK_DIANZHUSI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xd7\xe8\xcb\xbf" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的电阻丝已经用完了。 @0x5D1398 (已经用完了) */

int VLECanvasView::createDianZhuShi()
{
    /* @0x5479f4 (2164 B — DECODED 8fX). THE MACHINE: the same
     * fact_two_obj claim + name-uniqueness loop as the family (8fS..8fW).
     * THE CLAIM: [4]=13 (the type — NOT the dispatcher's key 1!);
     * [20]/[24] = raw584/588; the attribute block ([40]=-14, [48]=-14,
     * [44]=1, [52]=1, [104]=13, [108]=1, [112]=13, [116]=1 — THE ONES
     * that use 1 where every other component used 0; [224]=5, [228]=17,
     * the {17,5} mid-block-swap block [168..220] — the DianLing SHAPE:
     * 17,5,17,5,5,17,5,17,17,5,17,5,5,17); name = the name-uniqueness
     * loop (电阻丝 + number(s1); the vendor REBUILDS in the store phase —
     * the skeleton's reuse is equivalent, §38fh). THE TAIL: jd tail
     * [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1; [16]=0; just_obj_no=i;
     * make_fact_two_obj_pici(); dingyibl(i, creat_key) [STUBBED];
     * creat_key=0; return 1. THE FLOAT FIELDS (§38fk — the type-confused
     * double words): +256/+260 = +272/+276 (THE NEW FIELDS) = the words
     * of double 1e-6 @0x5CD200 (0xa0b5ed8d = -3.081979e-19f, 0x3eb0c6f7
     * = 0.34526798f — DIRTY, union bit-casts); +232/+236 = +264/+268 =
     * the words of double 1.0 @0x5CD3B0 (0.0f / 1.875f — clean). NO
     * +240/+244, NO QImage, NO +580. THE FAIL PATH: caption "", text
     * 电阻丝 message @0x5D1398, warning(...) — the same NULL-global
     * [gp-29988] = QString::null (params 4-6 — equivalent to the QString() temps), return 0. */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 13;                  /* +4 — the type (NOT key 1!) */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[10] = -14; e[12] = -14;   /* +40/48 — BOTH -14 */
                e[11] = 1;  e[13] = 1;      /* +44/52 — THE ONES that use 1 */
                e[26] = 13; e[27] = 1;      /* +104/108 */
                e[28] = 13; e[29] = 1;      /* +112/116 */
                e[56] = 5;  e[57] = 17;     /* +224/228 */
                e[42] = 17; e[43] = 5; e[44] = 17; e[45] = 5;
                e[46] = 5;  e[47] = 17; e[48] = 5;  e[49] = 17;
                e[50] = 17; e[51] = 5; e[52] = 17; e[53] = 5;
                e[54] = 5;  e[55] = 17;     /* +168..220 — the {17,5} swap block */
                /* THE NAME-UNIQUENESS LOOP (§38fd..§38fk): name = 电阻丝 +
                 * number(s1), judge_name polls; s1++ until judge_name
                 * returns 0 (available). The skeleton's arrays are empty
                 * so judge_name returns 0 on the first try (s1 stays 1). */
                int s1 = 1;
                QString name;
                for (;;) {
                    name = tr(GBK_DIANZHUSI);
                    name += QString::number(s1, 10);
                    if (judge_name(name) == 0)
                        break;
                    s1++;
                }
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                /* THE TYPE-CONFUSED DOUBLE WORDS (§38fk) — +256/+260 =
                 * +272/+276 = the words of double 1e-6 @0x5CD200: */
                union { int i; float f; } fb;
                fb.i = (int)0xa0b5ed8d;     /* the low word — -3.081979e-19f */
                *(float*)&e[64] = fb.f;     /* +256 */
                *(float*)&e[68] = fb.f;     /* +272 — the new fields, same pair */
                fb.i = (int)0x3eb0c6f7;     /* the high word — 0.34526798f */
                *(float*)&e[65] = fb.f;     /* +260 */
                *(float*)&e[69] = fb.f;     /* +276 */
                /* +232/+236 = +264/+268 = the words of double 1.0
                 * @0x5CD3B0 (bit-clean: 0.0f / 1.875f): */
                *(float*)&e[58] = 0.0f;     /* +232 */
                *(float*)&e[59] = 1.875f;   /* +236 */
                *(float*)&e[66] = 0.0f;     /* +264 */
                *(float*)&e[67] = 1.875f;   /* +268 */
                e[4] = 0;                   /* +16 */
                just_obj_no = i;
                make_fact_two_obj_pic(i);  /* 8fr CORRECTION: a0 = i is LIVE —
                                            the mangled _Z21make_fact_two_obj_pici
                                            = the 21-char name + the int param */
                dingyibl(i, creat_key);      /* registers the object's variables */
                creat_key = 0;
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_DIANZHUSI_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}
/* @0x54CECC (3152 B): the 数字伏特表 (type 4). vleYiBiaoPan picks the
 * terminal direction; its getType() (1 or 2) becomes the in-use flag
 * and selects the picture and terminal palette. Notes 16 §76. */
int VLECanvasView::createShuZiFuTeBiao()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),   /* 实验室中的数字伏特表已经用完了。 */
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    FOBJ(i).type = 4;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[32] = 18;
    FOBJ(i).pal[33] = 17;
    FOBJ(i).pal[34] = 18;
    FOBJ(i).pal[35] = 17;
    int n;
    for (n = 1; judge_name(tr("\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10)); n++)
        ;                                               /* 数字伏特表 */
    FOBJ(i).name = tr("\xca\xfd\xd7\xd6\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    just_obj_no = i;
    FOBJ(i).d232 = 100000000.0;        /* the meter's resistance */
    FOBJ(i).d240 = 0.0;
    FOBJ(i).w16 = 0;
    vleYiBiaoPan dlg(YB_SHUZI_FUTEBIAO, parentWidget(), 0);
    if (dlg.exec() != 1) {
        FOBJ(i).flag = 0;
        adjust_key = 0;
        adjustObject(0);
    } else {
        FOBJ(i).flag = dlg.getType();
        QImage* img = new QImage;
        bmp_fact_two_obj[i] = (int)img;
        if (FOBJ(i).flag == 1) {
            FOBJ(i).pal[0] = -8;
            FOBJ(i).pal[1] = 15;
            FOBJ(i).pal[2] = -8;
            FOBJ(i).pal[3] = 15;
            FOBJ(i).pal[16] = 9;
            FOBJ(i).pal[17] = 15;
            FOBJ(i).pal[18] = 9;
            FOBJ(i).pal[19] = 15;
            *img = bmp_dianyabiao.copy();
        } else if (FOBJ(i).flag == 2) {
            FOBJ(i).pal[0] = 9;
            FOBJ(i).pal[1] = 15;
            FOBJ(i).pal[2] = 9;
            FOBJ(i).pal[3] = 15;
            FOBJ(i).pal[4] = 9;
            FOBJ(i).pal[5] = 15;
            FOBJ(i).pal[16] = -8;
            FOBJ(i).pal[17] = 15;
            FOBJ(i).pal[18] = -8;
            FOBJ(i).pal[19] = 15;
            FOBJ(i).pal[20] = -8;
            FOBJ(i).pal[21] = 15;
            *img = bmp_dianyabiao2.copy();
        }
        dingyibl(i, creat_key);
    }
    creat_key = 0;
    return 1;
}

/* @0x5534E4 (2632 B): the 电灯 (type 6). The bulb picture is copied
 * before vleBulbChoice runs; cancel frees it and drops the record.
 * Both outcomes return 1. Notes 16 §75. */
int VLECanvasView::createDengPao()
{
    int i;
    int* p = &FOBJ(0).flag;           /* the vendor walks the in-use flags */
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {                    /* the last two records stay spare */
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xb5\xc6"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    FOBJ(i).type = 6;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[0] = -7;
    FOBJ(i).pal[16] = 9;
    FOBJ(i).pal[47] = 10;
    FOBJ(i).pal[17] = 4;
    FOBJ(i).pal[2] = -12;
    FOBJ(i).pal[18] = 12;
    FOBJ(i).pal[19] = 0;
    FOBJ(i).pal[32] = 10;
    FOBJ(i).pal[33] = 10;
    FOBJ(i).pal[34] = 10;
    FOBJ(i).pal[35] = 10;
    FOBJ(i).pal[36] = 10;
    FOBJ(i).pal[37] = 10;
    FOBJ(i).pal[38] = 10;
    FOBJ(i).pal[39] = 10;
    FOBJ(i).pal[40] = 10;
    FOBJ(i).pal[41] = 10;
    FOBJ(i).pal[42] = 10;
    FOBJ(i).pal[43] = 10;
    FOBJ(i).pal[44] = 10;
    FOBJ(i).pal[45] = 10;
    FOBJ(i).pal[1] = 4;
    FOBJ(i).pal[3] = 0;
    FOBJ(i).pal[46] = 10;     /* statement order picked for the store schedule */
    int n;
    for (n = 1; judge_name(tr("\xb5\xe7\xb5\xc6") + QString::number(n, 10)); n++)
        ;                                               /* 电灯 */
    FOBJ(i).name = tr("\xb5\xe7\xb5\xc6") + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).flag = 1;
    FOBJ(i).d248 = 1.5;
    FOBJ(i).jd[2] = jd + 3;
    just_obj_no = i;
    FOBJ(i).d272 = 10.0;
    FOBJ(i).d264 = 8.0;
    FOBJ(i).w16 = 0;
    FOBJ(i).d232 = 10.0;
    FOBJ(i).d256 = 10.0;
    QImage* img = new QImage;
    bmp_fact_two_obj[i] = (int)img;
    *img = bmp_deng[0].copy();
    vleBulbChoice dlg(parentWidget(), 0);
    if (dlg.exec() != 1) {
        QImage* q = (QImage*)bmp_fact_two_obj[i];
        if (q) {
            delete q;
            bmp_fact_two_obj[i] = 0;
        }
        FOBJ(i).flag = 0;
        adjust_key = 0;
        adjustObject(0);
    } else {
        make_fact_two_obj_pic(i);
        dingyibl(i, creat_key);
    }
    creat_key = 0;
    return 1;
}
#define GBK_DANDANKAIGUAN \
    "\xb5\xa5\xb5\xb6\xb5\xa5\xd6\xc0\xbf\xaa\xb9\xd8" /* 单刀单掷开关 @0x5D10E4 — the SPST switch name */

#define GBK_DANDANKAIGUAN_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xa5\xb5\xb6\xb5\xa5\xd6\xc0\xbf\xaa\xb9\xd8" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的单刀单掷开关已经用完了。 @0x5D10C0 (已经用完了) */

int VLECanvasView::createDanDanKaiGuan()
{
    /* @0x52eaa4 (1196 B — DECODED REAL 8fi — THE SIMPLEST create*: no
     * dialog, no dingyibl, no pici, and NO NAME LOOP). THE MACHINE:
     * - THE CLAIM (i < 198): [4]=7 (the type — E_KEY_7); [20]/[24] =
     *   raw584/588 (directly via this — s1 = a0, no sp-save).
     * - **NO NAME-UNIQUENESS LOOP**: name = tr(单刀单掷开关 @0x5D10E4)
     *   ALONE — NO number(s1) concatenation, NO judge_name poll (the
     *   only create* without them — the switch's name is fixed). The
     *   operator= @+0 stores the bare tr().
     * - THE ATTRIBUTE BLOCK ([40]=-18, [44]=8, [48]=-18, [52]=8,
     *   [104]=16, [108]=8, [112]=16, [116]=8, [224]=14, [228]=23, the
     *   {23,14} mid-block-swap block [168..220] — the DianLing SHAPE:
     *   23,14,23,14,14,23,14,23,23,14,23,14,14,23).
     * - THE TAIL: +28=jd+1, +32=jd+2, jie_dot_no=jd+3, +36=jd+3;
     *   [8]=1; [16]=1 (NOT 0); +232/+236 = the words of double 1e-80
     *   @0x5D0F68 (0x174d6123 / 0x2f52f8ac — DIRTY, union casts — the
     *   WenDuJi/ShuiWeiJi pair; NO other float fields); creat_key = 0;
     *   just_obj_no=i; bmp_fact_two_obj[i] = new QImage — PLAIN (no
     *   copy leg — the DianLiuJi shape); return 1. NO dingyibl, NO
     *   pici, NO +240..+276, NO +580.
     * - THE FAIL PATH: caption "", text 单刀单掷开关 message @0x5D10C0,
     *   warning(...) — the QString::null [gp-29988] args, return 0. */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 7;                   /* +4 — the type (E_KEY_7) */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                /* NO NAME LOOP — the bare tr() (the only create* without
                 * the number(s1) + judge_name poll) */
                QString name = tr(GBK_DANDANKAIGUAN);
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                /* THE TYPE-CONFUSED DOUBLE WORDS (§38fk): */
                union { int i; float f; } fb;
                fb.i = (int)0x174d6123;     /* the low word of double 1e-80 */
                *(float*)&e[58] = fb.f;     /* +232 */
                fb.i = (int)0x2f52f8ac;     /* the high word of double 1e-80 */
                *(float*)&e[59] = fb.f;     /* +236 */
                e[4] = 1;                   /* +16 — NOT 0 */
                e[10] = -18; e[12] = -18;   /* +40/48 */
                e[11] = 8;   e[13] = 8;     /* +44/52 */
                e[26] = 16;  e[27] = 8;     /* +104/108 */
                e[28] = 16;  e[29] = 8;     /* +112/116 */
                e[56] = 14;  e[57] = 23;    /* +224/228 */
                e[42] = 23; e[43] = 14; e[44] = 23; e[45] = 14;
                e[46] = 14; e[47] = 23; e[48] = 14; e[49] = 23;
                e[50] = 23; e[51] = 14; e[52] = 23; e[53] = 14;
                e[54] = 14; e[55] = 23;     /* +168..220 — the {23,14} swap block */
                just_obj_no = i;
                creat_key = 0;
                bmp_fact_two_obj[i] = (int)new QImage;  /* PLAIN — no copy leg */
                /* NO dingyibl, NO pici — the vendor calls NEITHER */
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_DANDANKAIGUAN_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}
#define GBK_BAOXIANSHI \
    "\xb1\xa3\xcf\xd5\xcb\xbf" /* 保险丝 @0x5CE9B8 — the fuse name */

#define GBK_BAOXIANSHI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb1\xa3\xcf\xd5\xcb\xbf" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的保险丝已经用完了。 @0x5D1270 */

int VLECanvasView::createBaoXianShi()
{
    /* @0x533770 (1216 B — DECODED, 8fO REAL): the fuse (保险丝 — fuse!)
     * creation — the createJiuLiuFaDianJi template (the fact_two_obj claim,
     * flag @+8, i < 198 — the slti @0x5337d4). THE CLAIM: [4] = 8 (the
     * type); [20]/[24] = raw584/588; name = tr("保险丝" @0x5CE9B8) @+0;
     * [228/188/196/212/220] = 18; [208/168/176/200] = 17; [224/172/180/
     * 184/192/204/216] = 3; [48]/[40] = -14; [112]/[104] = 14; [44/108/
     * 52/116] = 0; THE TAIL (byte-identical to the JiuLiu tail): jd =
     * jie_dot_no; [28] = jd+1; [32] = jd+2; [36] = jd+3; jie_dot_no = jd+3;
     * [8] = 1; [248] = 0.0f, [252] = 1.875f (the 'de'-11344 pair); [232]/
     * [236] = the RAW WORDS 0x174d6123/0x2f52f8ac (the 'de'+3944 pair —
     * the machine's lwc1/swc1 pair, NOT floats: the float views are 6.6e-25
     * /1.9e-10 — stored literally as words); [16] = 0; creat_key = 0;
     * just_obj_no = i; bmp_fact_two_obj[i] = new QImage; +580 WORD += 1;
     * return 1. THE FAIL PATH (@0x5339a8): caption = QString("") (literal
     * @0x5CF380), text = tr("实验室中的保险丝已经用完了。" @0x5D1270),
     * NK2MessageBox::warning(..., 0, -1); return 0 (TRACED — the
     * move v0,zero @0x533aa4 before the epilogue). */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 8;                   /* +4 — the type */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[57] = 18; e[47] = 18; e[49] = 18; e[53] = 18; e[55] = 18;
                e[52] = 17; e[42] = 17; e[44] = 17; e[50] = 17;
                e[56] = 3; e[43] = 3; e[45] = 3; e[46] = 3; e[48] = 3;
                e[51] = 3; e[54] = 3;
                e[12] = -14; e[10] = -14;
                e[28] = 14; e[26] = 14;
                e[11] = 0; e[27] = 0; e[13] = 0; e[29] = 0;
                QString name = tr(GBK_BAOXIANSHI);
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                *(float*)&e[62] = 0.0f;     /* +248 */
                *(float*)&e[63] = 1.875f;   /* +252 */
                *(unsigned int*)&e[58] = 0x174d6123u;  /* +232 (lo of the 'de'+3944 pair) */
                *(unsigned int*)&e[59] = 0x2f52f8acu;  /* +236 (hi) */
                e[4] = 0;                   /* +16 */
                just_obj_no = i;
                creat_key = 0;
                bmp_fact_two_obj[i] = (int)new QImage;
                *(int*)&m_coords576[1] += 1;  /* +580 */
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_BAOXIANSHI_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — TRACED 8fO (move v0,zero @0x533aa4) */
}
#define GBK_HDBZQ \
    "\xbf\xc9\xb1\xe4\xb5\xe7\xb3\xd8" /* 可变电阻 @0x5D13DC — the variable-resistor name */

#define GBK_HDBZQ_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xbb\xac\xb6\xaf\xb1\xe4\xd7\xe8\xc6\xf7" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的滑动变阻器已经用完了。 @0x5D13B8 — NOTE the vendor's
     * wording split: the DISPLAY name is 可变电阻 but the message says
     * 滑动变阻器 (the array's name) — transcribed literally */

int VLECanvasView::createBianZhuQi()
{
    /* @0x548268 (2300 B — DECODED 8fa). THE MACHINE: NOT the
     * fact_two_obj family — a DIFFERENT array: fact_hdbzq (50 × 224 B
     * entries, flag @+12, i < 49; the 滑动变阻器 slide-rheostat array —
     * deleteObject/saveDataList read the same layout). THE CLAIM: +4/+8 =
     * raw584/588 (NO type field — the different object model); name =
     * the name-uniqueness loop (可变电阻 + number(s1), judge_name polls —
     * the skeleton's reuse is equivalent, §38fh; the store phase rebuilds
     * like the family). THE ENTRY FIELDS: the jd refs +80=jd+3, +84=jd+6,
     * +88=jd+9, +92=jd+12, +96=jd+1, +108=jd+2, +112=jd+4, +124=jd+5,
     * +128=jd+7, +140=jd+8, +144=jd+10, +156=jd+11 (TWELVE dot refs —
     * the rheostat's terminals); the floats +24/+28 = 0.0f/3.140625f
     * (the words of double 50.0 @0x5D0F98 — §38fk; the count itself!)
     * and +40/+44 = 0.0f/1.75f (the words of double 0.5 — DianLing's
     * pair). THE TAIL: jie_dot_no = jd+12 (the machine's delay-slot
     * store before the scan); THE DIANXIAN SCAN — the first free wire
     (flag @+820 == 0, limit 500; EXHAUSTED → k=500 → the writes run
     * past dianxian[502] — the vendor bug, reproduced literally); then
     * THREE wire slots claimed: w0=dianxian[k]: +824=jd+13, +8=jd+2,
     * +820=2, +12=jd+10; w1=dianxian[k+1]: +824=jd+14, +8=jd+4, +820=2,
     * +12=jd+10; w2=dianxian[k+2]: +824=jd+15, +8=jd+8, +820=2, +12=
     * jd+10 (the +8/+12 values READ BACK from the entry's own fields —
     * the machine's register copies); the entry flag +12=1; jie_dot_no =
     * jd+15 (the FINAL — the intermediate +12 unobservable);
     * just_obj_no=i; NO pici, NO QImage, NO +580; dingyibl(i, creat_key)
     * [STUBBED]; creat_key=0; return 1. THE FAIL PATH: caption "", text
     * 滑动变阻器 message @0x5D13B8, warning(...) — the same NULL-global
     * [gp-29988] = QString::null (params 4-6 — equivalent to the QString() temps), return 0. */
    for (int i = 0; i < 50; i++) {
        int* e = (int*)((char*)fact_hdbzq + i * 224);
        if (e[3] == 0) {                  /* +12 — the scan flag */
            if (i < 49) {
                e[1] = *(int*)&m_coords576[2];  /* +4 = raw584 */
                e[2] = *(int*)&m_coords576[3];  /* +8 = raw588 */
                /* THE NAME-UNIQUENESS LOOP (§38fd..§38fn): name = 可变电阻
                 * + number(s1), judge_name polls; s1++ until judge_name
                 * returns 0 (available). The skeleton's arrays are empty
                 * so judge_name returns 0 on the first try (s1 stays 1). */
                int s1 = 1;
                QString name;
                for (;;) {
                    name = tr(GBK_HDBZQ);
                    name += QString::number(s1, 10);
                    if (judge_name(name) == 0)
                        break;
                    s1++;
                }
                *(QString*)e = name;      /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                *(float*)&e[6] = 0.0f;      /* +24 — the double-50.0 words */
                *(float*)&e[7] = 3.140625f; /* +28 (bit-clean) */
                e[32] = jd + 7;             /* +128 */
                e[39] = jd + 11;            /* +156 */
                e[24] = jd + 1;             /* +96 */
                e[27] = jd + 2;             /* +108 */
                e[20] = jd + 3;             /* +80 */
                e[28] = jd + 4;             /* +112 */
                e[31] = jd + 5;             /* +124 */
                e[21] = jd + 6;             /* +84 */
                e[35] = jd + 8;             /* +140 */
                e[22] = jd + 9;             /* +88 */
                e[36] = jd + 10;            /* +144 */
                e[23] = jd + 12;            /* +92 */
                *(float*)&e[10] = 0.0f;     /* +40 — the double-0.5 words */
                *(float*)&e[11] = 1.75f;    /* +44 (DianLing's pair) */
                jie_dot_no = jd + 12;       /* the machine's delay-slot store */
                /* THE DIANXIAN SCAN — the first free wire (flag @+820 ==
                 * 0, limit 500; exhausted → k=500 → the writes below run
                 * past dianxian[502] — the vendor bug, faithful) */
                int k = 0;
                while (k < 500 && dianxian[k * 212 + 205] != 0)
                    k++;
                int* w0 = dianxian + k * 212;
                int* w1 = w0 + 212;         /* dianxian[k+1] */
                int* w2 = w0 + 424;         /* dianxian[k+2] */
                w0[206] = jd + 13;          /* +824 */
                e[3] = 1;                   /* +12 — the entry flag */
                w0[2] = e[27];              /* +8 = jd+2 (read back) */
                w1[206] = jd + 14;          /* +824 */
                w2[206] = jd + 15;          /* +824 */
                jie_dot_no = jd + 15;       /* the FINAL (the +12 unobservable) */
                w1[2] = e[28];              /* +8 = jd+4 */
                just_obj_no = i;
                w0[205] = 2;                /* +820 = 2 — the wire flag */
                w0[3] = e[36];              /* +12 = jd+10 */
                w1[205] = 2;
                w1[3] = e[36];
                w2[2] = e[35];              /* +8 = jd+8 */
                w2[205] = 2;
                w2[3] = e[36];
                dingyibl(i, creat_key);      /* registers the object's variables */
                creat_key = 0;
                return 1;
            }
            break;   /* the free slot at i >= 49 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_HDBZQ_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}
#define GBK_BIANZHUXIANG \
    "\xb1\xe4\xd7\xe8\xcf\xe4" /* 变阻箱 @0x5CEB30 — the resistance box name */

#define GBK_BIANZHUXIANG_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb1\xe4\xd7\xe8\xcf\xe4" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的变阻箱已经用完了。 @0x5D15A4 (已经用完了) */

int VLECanvasView::createBianZhuXiang()
{
    /* @0x55097c (2140 B — DECODED 8fY). THE MACHINE: the same
     * fact_two_obj claim + name-uniqueness loop as the family (8fS..8fX).
     * THE CLAIM: [4]=14 (the type — E_KEY_14); [20]/[24] = raw584/588;
     * the attribute block ([40]=-19, [44]=-7, [48]=0, [52]=-15,
     * [104]=-19, [108]=8, [112]=0, [116]=15 — the DianLing-ish -19/8/15
     * values SHUFFLED among the slots; [224]=16, [228]=21, the {21,16}
     * mid-block-swap block [168..220] — the DianLing SHAPE:
     * 21,16,21,16,16,21,16,21,21,16,21,16,16,21); name = the
     * name-uniqueness loop (变阻箱 + number(s1); the vendor REBUILDS in
     * the store phase — the skeleton's reuse is equivalent, §38fh).
     * THE TAIL: jd tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1;
     * [232]/[236] = 0.0f/2.890625f — the words of double 25.0
     * @0x5D0FC8 (§38fk; bit-clean literals); [16]=0; just_obj_no=i;
     * make_fact_two_obj_pici(); dingyibl(i, creat_key) [STUBBED];
     * creat_key=0; return 1. THE ONLY float pair of the whole function
     * (swc1 ×2) — NO +240/+244, NO +256/+260, NO +264/+268, NO
     * +272/+276, NO QImage, NO +580. THE FAIL PATH: caption "", text
     * 变阻箱 message @0x5D15A4, warning(...) — the same NULL-global
     * [gp-29988] = QString::null (params 4-6 — equivalent to the QString() temps), return 0. */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 14;                  /* +4 — the type (E_KEY_14) */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[10] = -19; e[12] = 0;     /* +40/48 */
                e[11] = -7;  e[13] = -15;   /* +44/52 */
                e[26] = -19; e[27] = 8;     /* +104/108 */
                e[28] = 0;   e[29] = 15;    /* +112/116 */
                e[56] = 16;  e[57] = 21;    /* +224/228 */
                e[42] = 21; e[43] = 16; e[44] = 21; e[45] = 16;
                e[46] = 16; e[47] = 21; e[48] = 16; e[49] = 21;
                e[50] = 21; e[51] = 16; e[52] = 21; e[53] = 16;
                e[54] = 16; e[55] = 21;     /* +168..220 — the {21,16} swap block */
                /* THE NAME-UNIQUENESS LOOP (§38fd..§38fl): name = 变阻箱 +
                 * number(s1), judge_name polls; s1++ until judge_name
                 * returns 0 (available). The skeleton's arrays are empty
                 * so judge_name returns 0 on the first try (s1 stays 1). */
                int s1 = 1;
                QString name;
                for (;;) {
                    name = tr(GBK_BIANZHUXIANG);
                    name += QString::number(s1, 10);
                    if (judge_name(name) == 0)
                        break;
                    s1++;
                }
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                *(float*)&e[58] = 0.0f;     /* +232 — the double-25.0 words */
                *(float*)&e[59] = 2.890625f;/* +236 (bit-clean) */
                e[4] = 0;                   /* +16 */
                just_obj_no = i;
                make_fact_two_obj_pic(i);  /* 8fr CORRECTION: a0 = i is LIVE —
                                            the mangled _Z21make_fact_two_obj_pici
                                            = the 21-char name + the int param */
                dingyibl(i, creat_key);      /* registers the object's variables */
                creat_key = 0;
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_BIANZHUXIANG_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}
#define GBK_GANDIANCHIZHU \
    "\xb8\xc9\xb5\xe7\xb3\xd8\xd7\xe9" /* 干电池组 @0x5CDEB4 — the dry-battery-pack name */

#define GBK_GANDIANCHIZU_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb8\xc9\xb5\xe7\xb3\xd8" \
    "\xd7\xe9\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的干电池组已经用完了。 @0x5D148C (已经用完了, not 使用完了) */

int VLECanvasView::createGanDianChiZhu()
{
    /* @0x54b52c (2160 B — DECODED 8fT). THE MACHINE: the same
     * fact_two_obj claim + name-uniqueness loop as createDianLing (8fS),
     * with a DIFFERENT attribute palette (type 23: the {23,9,24} block
     * instead of DianLing's {21,22}) and different tail floats. THE
     * CLAIM: [4]=23 (the type — E_KEY_23); [20]/[24] = raw584/588; the
     * attribute block ([40]=-24, [48]=-24, [44]=0, [52]=0, [104]=24,
     * [108]=0, [112]=24, [116]=0, [208]=23, [224]=9, [228]=24, the
     * 23/9/24 block [168..220]); name = the name-uniqueness loop (the
     * vendor REBUILDS tr("干电池组")+number(s1) in the store phase — the
     * loop's temps are destroyed; the skeleton's reuse is equivalent).
     * THE TAIL: jd tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1;
     * [240]/[244] = 0.0f/2.375f (the vendor loads them from
     * [de-3536]/[de-3532] @0x5CF230/234); [256]/[260] = 0.0f/2.25f (from
     * [de-144]/[de-140] @0x5CFF70/74 — DianLing's pair was 1.75f from
     * 0x5CD250); [232]/[236] = INTEGER zeros (DianLing had the float
     * pair 0.0f/2.8125f from 0x5CF240/244 here); the EXTRA zero fields
     * [264]=0 and [268]=0 (DianLing has neither); [16]=0; just_obj_no=i;
     * make_fact_two_obj_pici(); dingyibl(i, creat_key) [STUBBED];
     * creat_key=0; return 1. NO QImage, NO +580. THE FAIL PATH: caption
     * "", text 干电池组 message @0x5D148C, warning(...) — the vendor
     * passes [gp-29988] = QString::null (a loader-bound import — AUDIT 2026-12-18; not a NULL global) as the three
     * QString params 4-6 (an unreachable-path quirk; the skeleton's
     * QString() temps are gate-inert), return 0. */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 23;                  /* +4 — the type (E_KEY_23) */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[10] = -24; e[12] = -24;   /* +40/48 */
                e[11] = 0;  e[13] = 0;      /* +44/52 */
                e[26] = 24; e[27] = 0;      /* +104/108 */
                e[28] = 24; e[29] = 0;      /* +112/116 */
                e[52] = 23; e[56] = 9;      /* +208 / +224 */
                e[57] = 24;                 /* +228 */
                e[42] = 23; e[43] = 9; e[44] = 23; e[45] = 9;
                e[46] = 9;  e[47] = 24; e[48] = 9;  e[49] = 24;
                e[50] = 23; e[51] = 9; e[53] = 9;  e[54] = 9;
                e[55] = 24;                 /* +168..220 — the {23,9,24} block */
                /* THE NAME-UNIQUENESS LOOP (§38fd/§38fg): name = 干电池组 +
                 * number(s1), judge_name polls; s1++ until judge_name
                 * returns 0 (available). The skeleton's arrays are empty
                 * so judge_name returns 0 on the first try (s1 stays 1). */
                int s1 = 1;
                QString name;
                for (;;) {
                    name = tr(GBK_GANDIANCHIZHU);
                    name += QString::number(s1, 10);
                    if (judge_name(name) == 0)
                        break;
                    s1++;
                }
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                *(float*)&e[60] = 0.0f;     /* +240 */
                *(float*)&e[61] = 2.375f;   /* +244 */
                *(float*)&e[64] = 0.0f;     /* +256 */
                *(float*)&e[65] = 2.25f;    /* +260 */
                e[58] = 0;                  /* +232 — the INTEGER zero (not DianLing's float pair) */
                e[59] = 0;                  /* +236 — the INTEGER zero (DianLing: 2.8125f) */
                e[66] = 0;                  /* +264 — the extra zero field */
                e[4] = 0;                   /* +16 */
                e[67] = 0;                  /* +268 — the extra zero field */
                just_obj_no = i;
                make_fact_two_obj_pic(i);  /* 8fr CORRECTION: a0 = i is LIVE —
                                            the mangled _Z21make_fact_two_obj_pici
                                            = the 21-char name + the int param */
                dingyibl(i, creat_key);      /* registers the object's variables */
                creat_key = 0;
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_GANDIANCHIZU_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}
#define GBK_XUDIANCHIZHU \
    "\xd0\xee\xb5\xe7\xb3\xd8\xd7\xe9" /* 蓄电池组 @0x5CDEC0 — the storage-battery-pack name */

#define GBK_XUDIANCHIZHU_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xd0\xee\xb5\xe7\xb3\xd8" \
    "\xd7\xe9\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的蓄电池组已经用完了。 @0x5D144C (已经用完了) */

int VLECanvasView::createXuDianChiZhu()
{
    /* @0x54a474 (2172 B — DECODED 8fU). THE MACHINE: the same
     * fact_two_obj claim + name-uniqueness loop as createDianLing (8fS) /
     * createGanDianChiZhu (8fT), with ITS OWN attribute palette (type 24:
     * the {25,24} STRICTLY-ALTERNATING block — no DianLing-style mid-block
     * swap) and its own tail floats. THE CLAIM: [4]=24 (the type —
     * E_KEY_24); [20]/[24] = raw584/588; the attribute block
     * ([40]=-17, [44]=-13, [48]=-17, [52]=0, [104]=15, [108]=-21,
     * [112]=17, [116]=0, [224]=25, [228]=24, the 25/24 block
     * [168..220]); name = the name-uniqueness loop (蓄电池组 + number(s1);
     * the vendor REBUILDS in the store phase — the skeleton's reuse is
     * equivalent, §38fh). THE TAIL: jd tail [28]/[32]/[36] +
     * jie_dot_no=jd+3; [8]=1; [240]/[244] = 0.0f/2.375f (THE SAME floats
     * as GDCZ — [de-3536]/[de-3532] @0x5CF230/234, shared); [256]/[260] =
     * 0.0f/2.125f (from [de-7736]/[de-7732] @0x5CE1C8/CC — GDCZ's pair
     * was 2.25f @0x5CFF70/74); [232]/[236] = INTEGER zeros; the EXTRA
     * zero fields [264]=0, [268]=0 (the GDCZ shape); [16]=0;
     * just_obj_no=i; make_fact_two_obj_pici(); dingyibl(i, creat_key)
     * [STUBBED]; creat_key=0; return 1. NO QImage, NO +580. THE FAIL
     * PATH: caption "", text 蓄电池组 message @0x5D144C, warning(...) —
     * the same QString::null [gp-29988] args as GDCZ/DianLing (params 4-6;
     * unreachable path, gate-inert), return 0. */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 24;                  /* +4 — the type (E_KEY_24) */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[10] = -17; e[12] = -17;   /* +40/48 — BOTH -17 */
                e[11] = -13; e[13] = 0;     /* +44/52 */
                e[26] = 15; e[27] = -21;    /* +104/108 */
                e[28] = 17; e[29] = 0;      /* +112/116 */
                e[56] = 25; e[57] = 24;     /* +224/228 */
                e[42] = 25; e[43] = 24; e[44] = 25; e[45] = 24;
                e[46] = 25; e[47] = 24; e[48] = 25; e[49] = 24;
                e[50] = 25; e[51] = 24; e[52] = 25; e[53] = 24;
                e[54] = 25; e[55] = 24;     /* +168..220 — the {25,24} block */
                /* THE NAME-UNIQUENESS LOOP (§38fd/§38fg/§38fh): name =
                 * 蓄电池组 + number(s1), judge_name polls; s1++ until
                 * judge_name returns 0 (available). The skeleton's arrays
                 * are empty so judge_name returns 0 on the first try
                 * (s1 stays 1). */
                int s1 = 1;
                QString name;
                for (;;) {
                    name = tr(GBK_XUDIANCHIZHU);
                    name += QString::number(s1, 10);
                    if (judge_name(name) == 0)
                        break;
                    s1++;
                }
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                *(float*)&e[60] = 0.0f;     /* +240 — the GDCZ-shared pair */
                *(float*)&e[61] = 2.375f;   /* +244 */
                *(float*)&e[64] = 0.0f;     /* +256 */
                *(float*)&e[65] = 2.125f;   /* +260 */
                e[58] = 0;                  /* +232 — the INTEGER zero */
                e[59] = 0;                  /* +236 — the INTEGER zero */
                e[66] = 0;                  /* +264 — the extra zero field */
                e[4] = 0;                   /* +16 */
                e[67] = 0;                  /* +268 — the extra zero field */
                just_obj_no = i;
                make_fact_two_obj_pic(i);  /* 8fr CORRECTION: a0 = i is LIVE —
                                            the mangled _Z21make_fact_two_obj_pici
                                            = the 21-char name + the int param */
                dingyibl(i, creat_key);      /* registers the object's variables */
                creat_key = 0;
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_XUDIANCHIZHU_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}
#define GBK_DIANCHI9V \
    "\xbe\xc5\xb7\xfc\xb5\xe7\xb3\xd8" /* 九伏电池 @0x5D1440 — the 9-volt battery name */

#define GBK_DIANCHI9V_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xbe\xc5\xb7\xfc\xb5\xe7\xb3\xd8" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的九伏电池已经用完了。 @0x5D1420 (已经用完了) */

int VLECanvasView::createDianChi9V()
{
    /* @0x549c20 (2132 B — DECODED 8fV). THE MACHINE: the same
     * fact_two_obj claim + name-uniqueness loop as the battery family
     * (8fS/8fT/8fU), with the {10,20} mid-block-swap palette (the
     * DianLing block SHAPE) and THE SHORTEST TAIL of the family. THE
     * CLAIM: [4]=25 (the type — E_KEY_25); [20]/[24] = raw584/588; the
     * attribute block ([40]=-4, [44]=-17, [48]=-4, [52]=0, [104]=4,
     * [108]=-17, [112]=4, [116]=0, [224]=20, [228]=10, the 10/20 block
     * [168..220] with the DianLing-style mid-block swap:
     * 10,20,10,20,20,10,20,10,10,20,10,20,20,10); name = the
     * name-uniqueness loop (九伏电池 + number(s1); the vendor REBUILDS in
     * the store phase — the skeleton's reuse is equivalent, §38fh).
     * THE TAIL — THE SHORTEST: jd tail [28]/[32]/[36] + jie_dot_no=jd+3;
     * [8]=1; [240]/[244] = 0.0f/2.53125f (the vendor loads from
     * [de+4000]/[de+4004] @0x5D0FA0/A4 — a DIFFERENT region from the
     * battery packs' 0x5CF230/234); [16]=0; just_obj_no=i;
     * make_fact_two_obj_pici(); dingyibl(i, creat_key) [STUBBED];
     * creat_key=0; return 1. NO [232]/[236], NO [256]/[260], NO
     * [264]/[268] (the GDCZ/XDCZ extras), NO QImage, NO +580. THE FAIL
     * PATH: caption "", text 九伏电池 message @0x5D1420, warning(...) —
     * the same QString::null [gp-29988] args (params 4-6; unreachable,
     * gate-inert), return 0. */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 25;                  /* +4 — the type (E_KEY_25) */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[10] = -4;  e[12] = -4;    /* +40/48 — BOTH -4 */
                e[11] = -17; e[13] = 0;     /* +44/52 */
                e[26] = 4;   e[27] = -17;   /* +104/108 */
                e[28] = 4;   e[29] = 0;     /* +112/116 */
                e[56] = 20;  e[57] = 10;    /* +224/228 */
                e[42] = 10; e[43] = 20; e[44] = 10; e[45] = 20;
                e[46] = 20; e[47] = 10; e[48] = 20; e[49] = 10;
                e[50] = 10; e[51] = 20; e[52] = 10; e[53] = 20;
                e[54] = 20; e[55] = 10;     /* +168..220 — the {10,20} swap block */
                /* THE NAME-UNIQUENESS LOOP (§38fd..§38fh): name = 九伏电池 +
                 * number(s1), judge_name polls; s1++ until judge_name
                 * returns 0 (available). The skeleton's arrays are empty
                 * so judge_name returns 0 on the first try (s1 stays 1). */
                int s1 = 1;
                QString name;
                for (;;) {
                    name = tr(GBK_DIANCHI9V);
                    name += QString::number(s1, 10);
                    if (judge_name(name) == 0)
                        break;
                    s1++;
                }
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                *(float*)&e[60] = 0.0f;     /* +240 */
                *(float*)&e[61] = 2.53125f; /* +244 */
                e[4] = 0;                   /* +16 */
                just_obj_no = i;
                make_fact_two_obj_pic(i);  /* 8fr CORRECTION: a0 = i is LIVE —
                                            the mangled _Z21make_fact_two_obj_pici
                                            = the 21-char name + the int param */
                dingyibl(i, creat_key);      /* registers the object's variables */
                creat_key = 0;
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_DIANCHI9V_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}
/* @0x54F740 (2336 B): the 伏特表 (a fact_3_15vbiao record, 144 B).
 * Six junction ids plus one dianxian wire between the +52 and +64
 * junctions; vleYiBiaoPan's getType() becomes the in-use flag and the
 * terminals come from initPuTongFuTeBiaoJieXianZhu. If all 500 wires
 * are in use the scan ends at 500 and the writes overrun (vendor, kept).
 * Notes 16 §77. */
struct F3Obj {           /* one fact_3_15vbiao record, 144 B */
    QString name;        /* +0 */
    int     w[35];       /* word k (+4k) is w[k - 1] */
};
#define F3REC(i)    ((*(F3Obj (*)[200])fact_3_15vbiao)[i])
#define F3W(i, k)   (F3REC(i).w[(k) - 1])
struct DxObj { int w[212]; };   /* one dianxian wire record, 848 B */
#define DXW(j, k)   ((*(DxObj (*)[500])dianxian)[j].w[k])
int VLECanvasView::createPuTongFuTeBiao()
{
    int i;
    int* p = &F3W(0, 8);
    for (i = 0; i < 200; i++, p += 36)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb7\xfc\xcc\xd8\xb1\xed"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),   /* 实验室中的伏特表已经用完了。 */
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    F3W(i, 1) = m_icoords576[2];                        /* +4 x */
    F3W(i, 2) = m_icoords576[3];                        /* +8 y */
    int n;
    for (n = 1; judge_name(tr("\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10)); n++)
        ;                                               /* 伏特表 */
    F3REC(i).name = tr("\xb7\xfc\xcc\xd8\xb1\xed") + QString::number(n, 10);
    int jd = jie_dot_no;
    F3W(i, 10) = jd + 1;                                /* +40 */
    F3W(i, 13) = jd + 2;                                /* +52 */
    F3W(i, 30) = jd + 3;                                /* +120 */
    F3W(i, 16) = jd + 4;                                /* +64 */
    F3W(i, 19) = jd + 5;                                /* +76 */
    int t = jd + 6;
    F3W(i, 31) = t;                                     /* +124 */
    jie_dot_no = t;
    int j;
    int* q = &DXW(0, 205);
    for (j = 0; j < 500; j++, q += 212)
        if (*q == 0)
            break;
    DXW(j, 205) = 2;                                    /* +820 the wire flag */
    DXW(j, 206) = jie_dot_no = t + 1;                   /* +824 */
    DXW(j, 2) = F3W(i, 13);
    DXW(j, 3) = F3W(i, 16);
    just_obj_no = i;
    vleYiBiaoPan dlg(YB_FUTEBIAO, parentWidget(), 0);
    if (dlg.exec() == 1) {
        F3W(i, 8) = dlg.getType();                      /* +32 the flag */
        initPuTongFuTeBiaoJieXianZhu(i);
        F3W(i, 9) = 4;                                  /* +36 */
        dingyibl(i, creat_key);
    } else {
        F3W(i, 8) = 0;
        adjust_key = 0;
        adjustObject(0);
    }
    creat_key = 0;
    return 1;
}
/* @0x54ED84 (2492 B): the 灵敏电流计 (type 52). Vendor quirk: the
 * record's QImage is allocated after dingyibl and left blank (no
 * picture is copied). Notes 16 §77. */
int VLECanvasView::createDianLiuJi()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),   /* 实验室中的灵敏电流计已经用完了。 */
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    FOBJ(i).type = 52;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[32] = 30;
    FOBJ(i).pal[33] = 27;
    FOBJ(i).pal[34] = 30;
    FOBJ(i).pal[35] = 27;
    int n;
    for (n = 1; judge_name(tr("\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6") + QString::number(n, 10)); n++)
        ;                                               /* 灵敏电流计 */
    FOBJ(i).name = tr("\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6") + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    just_obj_no = i;
    FOBJ(i).d232 = 95.0;
    FOBJ(i).d256 = 1.0;
    FOBJ(i).w16 = 0;
    vleYiBiaoPan dlg(YB_LINGMINDIANLIUJI, parentWidget(), 0);
    if (dlg.exec() == 1) {
        FOBJ(i).flag = dlg.getType();
        if (FOBJ(i).flag == 1) {
            FOBJ(i).pal[0] = -18;
            FOBJ(i).pal[1] = 25;
            FOBJ(i).pal[2] = -18;
            FOBJ(i).pal[3] = 25;
            FOBJ(i).pal[16] = 17;
            FOBJ(i).pal[17] = 25;
            FOBJ(i).pal[18] = 17;
            FOBJ(i).pal[19] = 25;
        } else if (FOBJ(i).flag == 2) {
            FOBJ(i).pal[0] = 17;
            FOBJ(i).pal[1] = 25;
            FOBJ(i).pal[2] = 17;
            FOBJ(i).pal[3] = 25;
            FOBJ(i).pal[4] = 17;
            FOBJ(i).pal[5] = 25;
            FOBJ(i).pal[16] = -18;
            FOBJ(i).pal[17] = 25;
            FOBJ(i).pal[18] = -18;
            FOBJ(i).pal[19] = 25;
            FOBJ(i).pal[20] = -18;
            FOBJ(i).pal[21] = 25;
        }
        dingyibl(i, creat_key);
        bmp_fact_two_obj[i] = (int)new QImage;
    } else {
        FOBJ(i).flag = 0;
        adjust_key = 0;
        adjustObject(0);
    }
    creat_key = 0;
    return 1;
}
#define GBK_SHUZIOUMUBIAO \
    "\xca\xfd\xd7\xd6\xc5\xb7\xc4\xb7\xb1\xed" /* 数字欧姆表 @0x5CE12C — the digital ohmmeter name */

#define GBK_SHUZIOUMUBIAO_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xca\xfd\xd7\xd6\xc5\xb7\xc4\xb7\xb1\xed" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的数字欧姆表已经用完了。 @0x5D14D4 (已经用完了) */

int VLECanvasView::createShuZiOuMuBiao()
{
    /* @0x54c5ec (2272 B — DECODED 8fZ). THE MACHINE: the fact_two_obj
     * claim + name-uniqueness loop (8fS..8fY family) with THREE
     * DEVIATIONS: (1) THE TINY ATTRIBUTE BLOCK — only [168]=18/[172]=17
     * (NO +224/+228, NO full [168..220] block); (2) NO
     * make_fact_two_obj_pici() call (the family all call it — SZOMB
     * does NOT); (3) THE QImage LEG (the WYB/XQCT 8fP/8fQ shape). THE
     * CLAIM: [4]=53 (the type — E_KEY_53); [20]/[24] = raw584/588; the
     * attribute block ([40]=-8, [44]=15, [48]=-8, [52]=15, [104]=9,
     * [108]=15, [112]=9, [116]=15, [168]=18, [172]=17); name = the
     * name-uniqueness loop (数字欧姆表 + number(s1); the vendor REBUILDS
     * in the store phase — the skeleton's reuse is equivalent, §38fh).
     * THE TAIL: jd tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1;
     * [232]/[236] = 0.0f/2.5625f — the words of double 10.0
     * @0x5CDDC8 (§38fk; bit-clean); [240]/[244] = 0.0f/1.875f — the
     * words of double 1.0 @0x5CD3B0 (the XHD/DZS pair); [16]=0;
     * just_obj_no=i; NO pici; bmp_fact_two_obj[i] = new QImage — the
     * MACHINE additionally assigns it a COPY of the [gp-27388] source
     * (new(4) + QImage() then QImage::operator=(SRC.copy()) + ~QImage,
     * @0x54c9fc-54ca70). THE SOURCE RESOLVED (8fa — the 8fZ "mystery"
     * was an arithmetic slip in the slot addresses): [gp-27388] = slot
     * 0x645BE4 → 0x648528 = bmp_oumubiao (the dynsym OBJECT — the
     * ohmmeter bitmap global, null until the resource load; copy() on
     * it is harmless). WYB's [gp-32032] = slot 0x6449C0 → 0x64852C =
     * bmp_wanyongbiao (§38fb was RIGHT; the 8fZ "correction" is
     * RETRACTED — see §38fo). The copy is DEFERRED with the resource
     * round (8fP/8fQ pattern — the skeleton's (int)new QImage is
     * gate-inert);
     * dingyibl(i, creat_key) [STUBBED]; creat_key=0; return 1. NO +580,
     * NO +256..+276. THE FAIL PATH: caption "", text 数字欧姆表 message
     * @0x5D14D4, warning(...) — the same QString::null [gp-29988] args
     * (params 4-6; unreachable, gate-inert), return 0. */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 53;                  /* +4 — the type (E_KEY_53) */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[10] = -8;  e[12] = -8;    /* +40/48 — BOTH -8 */
                e[11] = 15;  e[13] = 15;    /* +44/52 */
                e[26] = 9;   e[27] = 15;    /* +104/108 */
                e[28] = 9;   e[29] = 15;    /* +112/116 */
                e[42] = 18;  e[43] = 17;    /* +168/172 — THE TINY BLOCK */
                /* (NO +176..+228 writes — the attribute block ENDS here) */
                /* THE NAME-UNIQUENESS LOOP (§38fd..§38fm): name =
                 * 数字欧姆表 + number(s1), judge_name polls; s1++ until
                 * judge_name returns 0 (available). The skeleton's arrays
                 * are empty so judge_name returns 0 on the first try
                 * (s1 stays 1). */
                int s1 = 1;
                QString name;
                for (;;) {
                    name = tr(GBK_SHUZIOUMUBIAO);
                    name += QString::number(s1, 10);
                    if (judge_name(name) == 0)
                        break;
                    s1++;
                }
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                *(float*)&e[58] = 0.0f;     /* +232 — the double-10.0 words */
                *(float*)&e[59] = 2.5625f;  /* +236 (bit-clean) */
                *(float*)&e[60] = 0.0f;     /* +240 — the double-1.0 words */
                *(float*)&e[61] = 1.875f;   /* +244 */
                e[4] = 0;                   /* +16 */
                just_obj_no = i;
                /* NO make_fact_two_obj_pici() — the family DEVIATION */
                bmp_fact_two_obj[i] = (int)new QImage;  /* + the bmp_oumubiao
                                     * source copy (new(4)+QImage()+
                                     * operator=(SRC.copy())+~QImage) —
                                     * DEFERRED with the resource round
                                     * (the source resolved above; the
                                     * function is dead behind the gate) */
                dingyibl(i, creat_key);      /* registers the object's variables */
                creat_key = 0;
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_SHUZIOUMUBIAO_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}
#define GBK_WANYONGBIAO \
    "\xcd\xf2\xd3\xc3\xb1\xed" /* 万用表 @0x5D1114 — the multimeter name */

#define GBK_WANYONGBIAO_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xcd\xf2\xd3\xc3\xb1\xed" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的万用表已经用完了。 @0x5D11F4 */

int VLECanvasView::createWanYongBiao()
{
    /* @0x52ef50 (1300 B — DECODED, 8fP REAL): the multimeter (万用表)
     * creation — the createJiuLiuFaDianJi template (fact_two_obj claim,
     * flag @+8, i < 198 — the slti @0x52efb4) with the component-specific
     * attribute block and the multimeter-bitmap copy. THE CLAIM: [4] = 54
     * (the type); [20]/[24] = raw584/588; name = tr("万用表" @0x5D1114)
     * @+0; [40]/[48]/[104]/[112] = 74; [224] = 78, [228] = 80; [52] = 33,
     * [116] = 60; [44] = 33, [108] = 60; the 78/80 alternating block
     * [168..220]; THE TAIL (differs from the JiuLiu tail): jd = jie_dot_no;
     * [28] = jd+1; [32] = jd+2; [36] = jd+3; jie_dot_no = jd+3; [8] = 1;
     * [256] = 0.0f, [260] = 2.375f (the 'de'-3536 pair); [16] = 1 (NOT 0 —
     * the JiuLiu template has 0); [240]/[244] = 0; [232]/[236] = 0 (plain
     * int zeros — NOT the JiuLiu float pairs); creat_key = 0; just_obj_no =
     * i; bmp_fact_two_obj[i] = new QImage — but the MACHINE additionally
     * assigns it a COPY of the bmp_wanyongbiao global (the multimeter
     * bitmap: new(4) + QImage() then QImage::operator=(bmp_wanyongbiao
     * .copy()) + ~QImage — @0x52f148-52f198). NO +580 WORD increment here
     * (the JiuLiu template increments it — the multimeter does NOT).
     * return 1. THE FAIL PATH (@0x52f1c8): caption = QString("") (literal
     * @0x5CF380), text = tr("实验室中的万用表已经用完了。" @0x5D11F4),
     * NK2MessageBox::warning(..., 0, -1); return 0 (TRACED — the
     * move v0,zero @0x52f2c4 before the epilogue).
     * THE bmp_wanyongbiao COPY: the skeleton uses the sibling pattern
     * ((int)new QImage) — the multimeter-bitmap copy + the bmp_wanyongbiao
     * global's runtime loading are deferred with the resource round (the
     * function is dead behind the gate; the integer data model above is the
     * faithful part). */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 54;                  /* +4 — the type */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[10] = 74; e[12] = 74;     /* +40/48 */
                e[26] = 74; e[28] = 74;     /* +104/112 */
                e[56] = 78; e[57] = 80;     /* +224/228 */
                e[13] = 33;                 /* +52 */
                e[29] = 60;                 /* +116 */
                e[11] = 33; e[27] = 60;     /* +44/108 */
                e[42] = 78; e[43] = 80;     /* +168/172 */
                e[44] = 78; e[45] = 80;     /* +176/180 */
                e[46] = 78; e[47] = 80;     /* +184/188 */
                e[48] = 78; e[49] = 80;     /* +192/196 */
                e[50] = 78; e[51] = 80;     /* +200/204 */
                e[52] = 78; e[53] = 80;     /* +208/212 */
                e[54] = 78; e[55] = 80;     /* +216/220 */
                QString name = tr(GBK_WANYONGBIAO);
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                *(float*)&e[64] = 0.0f;     /* +256 */
                *(float*)&e[65] = 2.375f;   /* +260 */
                e[4] = 1;                   /* +16 — NOT 0 (the JiuLiu template) */
                e[60] = 0; e[61] = 0;       /* +240/244 */
                e[58] = 0; e[59] = 0;       /* +232/236 — plain zeros */
                just_obj_no = i;
                creat_key = 0;
                bmp_fact_two_obj[i] = (int)new QImage;  /* + the bmp_wanyongbiao
                                     * copy — deferred (the comment above) */
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_WANYONGBIAO_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — TRACED 8fP (move v0,zero @0x52f2c4) */
}
/* @0x54E36C (2584 B): the 微安表 (type 55). Like createShuZiFuTeBiao,
 * but the terminals come from initWeiAnBiaoJieXianZhu. Vendor quirk:
 * the "used up" warning names the 灵敏电流计. Notes 16 §77. */
int VLECanvasView::createWeiAnBiao()
{
    int i;
    int* p = &FOBJ(0).flag;
    for (i = 0; i < 200; i++, p += 78)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xc1\xe9\xc3\xf4\xb5\xe7\xc1\xf7\xbc\xc6"
               "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"),   /* 实验室中的灵敏电流计已经用完了。 */
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    FOBJ(i).type = 55;
    FOBJ(i).x = m_icoords576[2];
    FOBJ(i).y = m_icoords576[3];
    FOBJ(i).pal[32] = 30;
    FOBJ(i).pal[33] = 27;
    FOBJ(i).pal[34] = 30;
    FOBJ(i).pal[35] = 27;
    int n;
    for (n = 1; judge_name(tr("\xce\xa2\xb0\xb2\xb1\xed") + QString::number(n, 10)); n++)
        ;                                               /* 微安表 */
    FOBJ(i).name = tr("\xce\xa2\xb0\xb2\xb1\xed") + QString::number(n, 10);
    int jd = jie_dot_no;
    FOBJ(i).jd[0] = jd + 1;
    FOBJ(i).jd[1] = jd + 2;
    jie_dot_no = jd + 3;
    FOBJ(i).jd[2] = jd + 3;
    just_obj_no = i;
    FOBJ(i).d232 = 100.0;
    FOBJ(i).d256 = 1.0;
    FOBJ(i).d240 = 0.0;
    vleYiBiaoPan dlg(YB_WEIANBIAO, parentWidget(), 0);
    if (dlg.exec() != 1) {
        FOBJ(i).flag = 0;
        adjust_key = 0;
        adjustObject(0);
    } else {
        FOBJ(i).flag = dlg.getType();
        initWeiAnBiaoJieXianZhu(i);
        QImage* img = new QImage;
        bmp_fact_two_obj[i] = (int)img;
        if (FOBJ(i).flag == 1)
            *img = bmp_haoanbiao.copy();
        else if (FOBJ(i).flag == 2)
            *img = bmp_haoanbiao2.copy();
        dingyibl(i, creat_key);
    }
    creat_key = 0;
    return 1;
}
#define GBK_XINHAODENG \
    "\xd0\xc5\xba\xc5\xb5\xc6" /* 信号灯 @0x5D1658 — the signal lamp name */

#define GBK_XINHAODENG_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xd0\xc5\xba\xc5\xb5\xc6" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的信号灯已经用完了。 @0x5D1638 (已经用完了) */

int VLECanvasView::createXinHaoDeng()
{
    /* @0x552c74 (2160 B — DECODED 8fW). THE MACHINE: the same
     * fact_two_obj claim + name-uniqueness loop as the family (8fS..8fV).
     * THE CLAIM: [4]=61 (the type — E_KEY_61); [20]/[24] = raw584/588;
     * the attribute block ([40]=-20, [44]=0, [48]=-12, [52]=0,
     * [104]=20, [108]=0, [112]=10, [116]=0, [224]=9, [228]=20, the
     * {20,9} mid-block-swap block [168..220] — the DianLing SHAPE:
     * 20,9,20,9,9,20,9,20,20,9,20,9,9,20); name = the name-uniqueness
     * loop (信号灯 + number(s1); the vendor REBUILDS in the store phase —
     * the skeleton's reuse is equivalent, §38fh). THE TAIL: jd tail
     * [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1; [16]=0; just_obj_no=i;
     * make_fact_two_obj_pici(); dingyibl(i, creat_key) [STUBBED];
     * creat_key=0; return 1. NO +240/+244. THE FLOAT PAIRS — THE
     * TYPE-CONFUSED DOUBLE LOADS (§38fk): the sources are DOUBLES in the
     * 0x5CD1F0+ table (π, 3π/2, 1e-6, 0.1, …, 0.5 @0x5CD250, …, 1.0
     * @0x5CD3B0) and the machine lwc1's their WORDS as floats:
     * +256/+260 = the words of double 0.1 @0x5CD208 (0x9999999a =
     * -1.588187e-23f, 0x3fb99999 = 1.4499999f — NOT 1.45f!); +232/+236
     * = +264/+268 = the SAME f2/f3 pair = the words of double 1.0
     * @0x5CD3B0 (0.0f / 1.875f). DianLing's "0.0f/1.75f" and "0.0f/
     * 2.8125f" were the same phenomenon (the words of double 0.5 /
     * double 20.0 — deceptively clean). NO QImage, NO +580. THE FAIL
     * PATH: caption "", text 信号灯 message @0x5D1638, warning(...) —
     * the same QString::null [gp-29988] args (params 4-6; unreachable,
     * gate-inert), return 0. */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 61;                  /* +4 — the type (E_KEY_61) */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[10] = -20; e[12] = -12;   /* +40/48 */
                e[11] = 0;  e[13] = 0;      /* +44/52 */
                e[26] = 20; e[27] = 0;      /* +104/108 */
                e[28] = 10; e[29] = 0;      /* +112/116 */
                e[56] = 9;  e[57] = 20;     /* +224/228 */
                e[42] = 20; e[43] = 9; e[44] = 20; e[45] = 9;
                e[46] = 9;  e[47] = 20; e[48] = 9;  e[49] = 20;
                e[50] = 20; e[51] = 9; e[52] = 20; e[53] = 9;
                e[54] = 9;  e[55] = 20;     /* +168..220 — the {20,9} swap block */
                /* THE NAME-UNIQUENESS LOOP (§38fd..§38fj): name = 信号灯 +
                 * number(s1), judge_name polls; s1++ until judge_name
                 * returns 0 (available). The skeleton's arrays are empty
                 * so judge_name returns 0 on the first try (s1 stays 1). */
                int s1 = 1;
                QString name;
                for (;;) {
                    name = tr(GBK_XINHAODENG);
                    name += QString::number(s1, 10);
                    if (judge_name(name) == 0)
                        break;
                    s1++;
                }
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                /* THE TYPE-CONFUSED DOUBLE WORDS (§38fk) — +256/+260 =
                 * the words of double 0.1 @0x5CD208: */
                union { int i; float f; } fb;
                fb.i = (int)0x9999999a;     /* the low word — -1.588187e-23f */
                *(float*)&e[64] = fb.f;     /* +256 */
                fb.i = (int)0x3fb99999;     /* the high word — 1.4499999f, NOT 1.45f */
                *(float*)&e[65] = fb.f;     /* +260 */
                /* +232/+236 = +264/+268 = the words of double 1.0
                 * @0x5CD3B0 (bit-clean: 0.0f / 1.875f): */
                *(float*)&e[58] = 0.0f;     /* +232 */
                *(float*)&e[59] = 1.875f;   /* +236 */
                *(float*)&e[66] = 0.0f;     /* +264 — the SAME pair */
                *(float*)&e[67] = 1.875f;   /* +268 */
                e[4] = 0;                   /* +16 */
                just_obj_no = i;
                make_fact_two_obj_pic(i);  /* 8fr CORRECTION: a0 = i is LIVE —
                                            the mangled _Z21make_fact_two_obj_pici
                                            = the 21-char name + the int param */
                dingyibl(i, creat_key);      /* registers the object's variables */
                creat_key = 0;
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_XINHAODENG_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}

#define GBK_DIANLING \
    "\xb5\xe7\xc1\xe5" /* 电铃 @0x5D1630 — the electric bell name */

#define GBK_DIANLING_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xc1\xe5" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的电铃已经用完了。 @0x5D1614 */

int VLECanvasView::createDianLing()
{
    /* @0x552404 (2160 B — DECODED 8fS, the dingyibl call STUBBED). THE
     * MACHINE: the fact_two_obj claim (flag @+8, i < 198) with the
     * name-uniqueness loop. THE CLAIM: [4]=62 (the type); [20]/[24] =
     * raw584/588; the attribute block ([40]=-14, [48]=-9, [44]=-19,
     * [52]=0, [104]=15, [108]=-19, [112]=8, [116]=0, [224]=22, [228]=21,
     * the 21/22 block [168..220]); name = the name-uniqueness loop. THE
     * TAIL: jd tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1; [256]/[260]
     * = 0.0f/1.75f; [232]/[236] = 0.0f/2.8125f; [16]=0; just_obj_no=i;
     * make_fact_two_obj_pici(); dingyibl(i, creat_key) [STUBBED]; creat_key
     * = 0; return 1. NO QImage, NO +580 (unlike the JiuLiu family). THE
     * FAIL PATH: caption "", text 电铃 message @0x5D1614, warning(...),
     * return 0. */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 62;                  /* +4 — the type */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[10] = -14; e[12] = -9;    /* +40/48 */
                e[11] = -19; e[13] = 0;     /* +44/52 */
                e[26] = 15; e[27] = -19;    /* +104/108 */
                e[28] = 8; e[29] = 0;       /* +112/116 */
                e[56] = 22; e[57] = 21;     /* +224/228 */
                e[42] = 21; e[43] = 22; e[44] = 21; e[45] = 22;
                e[46] = 22; e[47] = 21; e[48] = 22; e[49] = 21;
                e[50] = 21; e[51] = 22; e[52] = 21; e[53] = 22;
                e[54] = 22; e[55] = 21;     /* +168..220 */
                /* THE NAME-UNIQUENESS LOOP (§38fd): name = 电铃 +
                 * number(s1), judge_name polls; s1++ until judge_name
                 * returns 0 (available). The skeleton's arrays are empty
                 * so judge_name returns 0 on the first try (s1 stays 1). */
                int s1 = 1;
                QString name;
                for (;;) {
                    name = tr(GBK_DIANLING);
                    name += QString::number(s1, 10);
                    if (judge_name(name) == 0)
                        break;
                    s1++;
                }
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                *(float*)&e[64] = 0.0f;     /* +256 */
                *(float*)&e[65] = 1.75f;    /* +260 */
                *(float*)&e[58] = 0.0f;     /* +232 */
                *(float*)&e[59] = 2.8125f;  /* +236 */
                e[4] = 0;                   /* +16 */
                just_obj_no = i;
                make_fact_two_obj_pic(i);  /* 8fr CORRECTION: a0 = i is LIVE —
                                            the mangled _Z21make_fact_two_obj_pici
                                            = the 21-char name + the int param */
                dingyibl(i, creat_key);      /* registers the object's variables */
                creat_key = 0;
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_DIANLING_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}
/* @0x777FD8 (6800 B = 50 × 136) — the relay (继电器 — "ji dian qi") slot
 * array: the fact_dcjdq global (the 8fL claim target of createJiDianQi). */
int fact_dcjdq[1700];

void new_all_data()
{
    /* @0x5912D4 (2976 B): reset the whole canvas data model
     * (np1501 notes 16 §48). */
    creat_key = 0;
    jie_dot_no = 0;
    for (int i = 0; i < 100; i++) {                 /* heihezi, 28 B */
        heihezi[i * 7 + 0] = 0;
        *(QString*)(void*)(heihezi + i * 7 + 6) = "";
    }
    for (int i = 0; i < 100; i++) {                 /* notes, 56 B */
        zhu_shi_s[i * 14 + 0] = 0;
        ((QStringList*)(void*)(zhu_shi_s + i * 14 + 12))->clear();
        ((char*)zhu_shi_s)[i * 56 + 52] = 0;
    }
    for (int i = 0; i < 200; i++) {                 /* two-object, 312 B */
        *(QString*)(void*)(fact_two_obj + i * 78) = "";
        fact_two_obj[i * 78 + 1] = 0;
        fact_two_obj[i * 78 + 2] = 0;
        fact_two_obj[i * 78 + 3] = 0;
        fact_two_obj[i * 78 + 4] = 0;
        fact_two_obj[i * 78 + 7] = 0;
        fact_two_obj[i * 78 + 8] = 0;
        fact_two_obj[i * 78 + 9] = 0;
        fact_two_obj[i * 78 + 58] = 0;
        fact_two_obj[i * 78 + 59] = 0;
        fact_two_obj[i * 78 + 60] = 0;
        fact_two_obj[i * 78 + 61] = 0;
        fact_two_obj[i * 78 + 62] = 0;
        fact_two_obj[i * 78 + 63] = 0;
        fact_two_obj[i * 78 + 64] = 0;
        fact_two_obj[i * 78 + 65] = 0;
        fact_two_obj[i * 78 + 66] = 0;
        fact_two_obj[i * 78 + 67] = 0;
        fact_two_obj[i * 78 + 68] = 0;
        fact_two_obj[i * 78 + 69] = 0;
        fact_two_obj[i * 78 + 70] = 0;
        fact_two_obj[i * 78 + 71] = 0;
        fact_two_obj[i * 78 + 72] = 0;
        fact_two_obj[i * 78 + 73] = 0;
        fact_two_obj[i * 78 + 74] = 0;
        fact_two_obj[i * 78 + 75] = 0;
        fact_two_obj[i * 78 + 76] = 0;
        fact_two_obj[i * 78 + 77] = 0;
    }
    for (int i = 0; i < 500; i++) {                 /* wires, 848 B */
        *(QString*)(void*)(dianxian + i * 212) = "";
        dianxian[i * 212 + 1] = 0xFF323296;          /* the vendor's word, kept as-is */
        dianxian[i * 212 + 2] = 0;
        dianxian[i * 212 + 3] = 0;
        for (int k = 0; k < 100; k++) {
            dianxian[i * 212 + 4 + 2 * k] = 0;
            dianxian[i * 212 + 5 + 2 * k] = 0;
        }
        dianxian[i * 212 + 204] = 0;
        dianxian[i * 212 + 205] = 0;
        dianxian[i * 212 + 206] = 0;
    }
    for (int i = 0; i < 50; i++) {                  /* relay switch, 104 B */
        fact_ddszkg[i * 26 + 3] = 0;
        fact_ddszkg[i * 26 + 5] = 0;
        fact_ddszkg[i * 26 + 4] = 0;
        fact_ddszkg[i * 26 + 6] = 0;
        fact_ddszkg[i * 26 + 9] = 0;
        fact_ddszkg[i * 26 + 13] = 0;
        fact_ddszkg[i * 26 + 14] = 0;
        fact_ddszkg[i * 26 + 12] = 0;
        fact_ddszkg[i * 26 + 17] = 0;
        fact_ddszkg[i * 26 + 7] = -24;
        fact_ddszkg[i * 26 + 8] = 4;
        fact_ddszkg[i * 26 + 10] = 0;
        fact_ddszkg[i * 26 + 11] = 13;
        fact_ddszkg[i * 26 + 15] = 23;
        fact_ddszkg[i * 26 + 16] = 4;
    }
    for (int i = 0; i < 50; i++) {                  /* relay, 136 B */
        fact_dcjdq[i * 34 + 3] = 0;
        fact_dcjdq[i * 34 + 5] = 0;
        fact_dcjdq[i * 34 + 4] = 0;
        fact_dcjdq[i * 34 + 6] = 0;
        fact_dcjdq[i * 34 + 7] = 0;
        fact_dcjdq[i * 34 + 8] = 0;
        fact_dcjdq[i * 34 + 9] = 0;
        fact_dcjdq[i * 34 + 10] = 0;
        fact_dcjdq[i * 34 + 13] = 0;
        fact_dcjdq[i * 34 + 17] = 0;
        fact_dcjdq[i * 34 + 20] = 0;
        fact_dcjdq[i * 34 + 16] = 0;
        fact_dcjdq[i * 34 + 23] = 0;
        fact_dcjdq[i * 34 + 11] = -17;
        fact_dcjdq[i * 34 + 12] = 12;
        fact_dcjdq[i * 34 + 14] = -5;
        fact_dcjdq[i * 34 + 15] = 12;
        fact_dcjdq[i * 34 + 18] = 19;
        fact_dcjdq[i * 34 + 19] = -2;
        fact_dcjdq[i * 34 + 21] = 19;
        fact_dcjdq[i * 34 + 22] = 6;
    }
    for (int i = 0; i < 50; i++) {                  /* rheostat, 224 B */
        fact_hdbzq[i * 56 + 3] = 0;
        fact_hdbzq[i * 56 + 4] = 0;
        fact_hdbzq[i * 56 + 24] = 0;
        fact_hdbzq[i * 56 + 27] = 0;
        fact_hdbzq[i * 56 + 28] = 0;
        fact_hdbzq[i * 56 + 31] = 0;
        fact_hdbzq[i * 56 + 32] = 0;
        fact_hdbzq[i * 56 + 35] = 0;
        fact_hdbzq[i * 56 + 36] = 0;
        fact_hdbzq[i * 56 + 39] = 0;
        if (show_sign == 0) {
            fact_hdbzq[i * 56 + 25] = -31;
            fact_hdbzq[i * 56 + 26] = -7;
            fact_hdbzq[i * 56 + 29] = 31;
            fact_hdbzq[i * 56 + 30] = -7;
            fact_hdbzq[i * 56 + 33] = -15;
            fact_hdbzq[i * 56 + 34] = 7;
            fact_hdbzq[i * 56 + 37] = 14;
            fact_hdbzq[i * 56 + 38] = 7;
        } else if (show_sign == 1) {
            fact_hdbzq[i * 56 + 25] = -31;
            fact_hdbzq[i * 56 + 26] = -7;
            fact_hdbzq[i * 56 + 29] = 31;
            fact_hdbzq[i * 56 + 30] = -7;
            fact_hdbzq[i * 56 + 33] = -31;
            fact_hdbzq[i * 56 + 34] = 3;
            fact_hdbzq[i * 56 + 37] = 31;
            fact_hdbzq[i * 56 + 38] = 3;
        }
    }
    for (int i = 0; i < 200; i++) {                 /* voltmeter, 144 B */
        *(QString*)(void*)(fact_3_15vbiao + i * 36) = "";
        fact_3_15vbiao[i * 36 + 9] = 0;
        fact_3_15vbiao[i * 36 + 1] = 0;
        fact_3_15vbiao[i * 36 + 2] = 0;
        *(double*)(fact_3_15vbiao + i * 36 + 4) = 990.0;
        *(double*)(fact_3_15vbiao + i * 36 + 6) = 4000.0;
        fact_3_15vbiao[i * 36 + 8] = 0;
        fact_3_15vbiao[i * 36 + 10] = 0;
        fact_3_15vbiao[i * 36 + 13] = 0;
        fact_3_15vbiao[i * 36 + 16] = 0;
        fact_3_15vbiao[i * 36 + 19] = 0;
        fact_3_15vbiao[i * 36 + 30] = 0;
        fact_3_15vbiao[i * 36 + 31] = 0;
        fact_3_15vbiao[i * 36 + 22] = 0;
        fact_3_15vbiao[i * 36 + 23] = 0;
        fact_3_15vbiao[i * 36 + 24] = 0;
        fact_3_15vbiao[i * 36 + 25] = 0;
        fact_3_15vbiao[i * 36 + 26] = 0;
        fact_3_15vbiao[i * 36 + 27] = 0;
        fact_3_15vbiao[i * 36 + 28] = 0;
        fact_3_15vbiao[i * 36 + 29] = 0;
        initPuTongFuTeBiaoJieXianZhu(i);
    }
    for (int i = 0; i < 200; i++) {                 /* ammeter, 144 B */
        *(QString*)(void*)(fact_06_3abiao + i * 36) = "";
        fact_06_3abiao[i * 36 + 1] = 0;
        fact_06_3abiao[i * 36 + 2] = 0;
        *(double*)(fact_06_3abiao + i * 36 + 4) = 0.025;
        *(double*)(fact_06_3abiao + i * 36 + 6) = -0.0001892877874286383;
        fact_06_3abiao[i * 36 + 8] = 0;
        fact_06_3abiao[i * 36 + 9] = 0;
        fact_06_3abiao[i * 36 + 10] = 0;
        fact_06_3abiao[i * 36 + 13] = 0;
        fact_06_3abiao[i * 36 + 16] = 0;
        fact_06_3abiao[i * 36 + 19] = 0;
        fact_06_3abiao[i * 36 + 30] = 0;
        fact_06_3abiao[i * 36 + 31] = 0;
        fact_06_3abiao[i * 36 + 22] = 0;
        fact_06_3abiao[i * 36 + 23] = 0;
        fact_06_3abiao[i * 36 + 24] = 0;
        fact_06_3abiao[i * 36 + 25] = 0;
        fact_06_3abiao[i * 36 + 26] = 0;
        fact_06_3abiao[i * 36 + 27] = 0;
        fact_06_3abiao[i * 36 + 28] = 0;
        fact_06_3abiao[i * 36 + 29] = 0;
        initPuTongAnPeiBiaoJieXianZhu(i);
    }
    for (int i = 0; i < 500; i++) {                 /* resistors, 80 B: +4 kept */
        dianzu[i * 20 + 0] = 0;
        dianzu[i * 20 + 2] = 0;
        dianzu[i * 20 + 3] = 0;
        dianzu[i * 20 + 4] = 0;
        dianzu[i * 20 + 5] = 0;
        dianzu[i * 20 + 6] = 0;
        dianzu[i * 20 + 7] = 0;
        dianzu[i * 20 + 8] = 0;
        dianzu[i * 20 + 9] = 0;
        dianzu[i * 20 + 10] = 0;
        dianzu[i * 20 + 11] = 0;
        dianzu[i * 20 + 12] = 0;
        dianzu[i * 20 + 13] = 0;
        dianzu[i * 20 + 14] = 0;
        dianzu[i * 20 + 15] = 0;
        dianzu[i * 20 + 16] = 0;
        dianzu[i * 20 + 17] = 0;
        dianzu[i * 20 + 18] = 0;
        dianzu[i * 20 + 19] = 0;
    }
    myallbl.clear();
    for (int i = 0; i < 10; i++) {                  /* function graphs, 384 B */
        if (fun_graph[i * 96 + 17] == 1)
            fun_graph_map[i] = 0;
        fun_graph[i * 96 + 8] = -1;
        fun_graph[i * 96 + 10] = 0x00FF0000;
        fun_graph[i * 96 + 16] = 2;
        ((char*)fun_graph)[i * 384 + 60] = 1;
        ((char*)fun_graph)[i * 384 + 44] = 1;
        ((char*)fun_graph)[i * 384 + 45] = 1;
        ((char*)fun_graph)[i * 384 + 52] = 1;
        *(double*)(fun_graph + i * 96 + 2) = 0.008566863989451466;
        *(float*)(fun_graph + i * 96 + 5) = 30.0f;
        *(float*)(fun_graph + i * 96 + 6) = -60.0f;
        *(float*)(fun_graph + i * 96 + 7) = 60.0f;
        fun_graph[i * 96 + 17] = 0;
        *(double*)(fun_graph + i * 96 + 0) = 0.008566863989451466;
        *(float*)(fun_graph + i * 96 + 4) = 30.0f;
        fun_graph[i * 96 + 9] = 0;
        *(QString*)(void*)(fun_graph + i * 96 + 12) =
            QObject::tr("\xcd\xf8\xb8\xf1");        /* GBK "网格" */
        *(QString*)(void*)(fun_graph + i * 96 + 14) =
            QObject::tr("\xb1\xea\xb3\xdf");        /* GBK "标尺" */
        fun_graph[i * 96 + 21] = 2;
        for (int k = 0; k < 5; k++) {
            fun_graph[i * 96 + 22 + k] = 0xFF000000;
            fun_graph[i * 96 + 27 + k] = 1;
            fun_graph[i * 96 + 42 + k] = 0;
            *(QString*)(void*)(fun_graph + i * 96 + 32 + k) =
                QObject::tr("\xce\xde\xb1\xe4\xc1\xbf");  /* GBK "无变量" */
            *(double*)(fun_graph + i * 96 + 48 + 2 * k) = 0;
            *(double*)(fun_graph + i * 96 + 58 + 2 * k) = 0;
            fun_graph[i * 96 + 68 + k] = 0;
            *(QString*)(void*)(fun_graph + i * 96 + 37 + k) =
                QObject::tr("\xce\xde\xb1\xe4\xc1\xbf");  /* GBK "无变量" */
            *(double*)(fun_graph + i * 96 + 74 + 2 * k) = 0;
            *(double*)(fun_graph + i * 96 + 84 + 2 * k) = 0;
        }
        *(double*)(fun_graph + i * 96 + 94) = 0;
    }
    for (int i = 0; i < 200; i++) {
        bmp_fact_two_obj[i] = 0;
        pic[i * 4] = 0;
        pic[i * 4 + 3] = 0;
        pic[i * 4 + 1] = 0;
        pic[i * 4 + 2] = 0;
    }
    myallcx.clearmyallcx();
}

/* judge_name's six scan arrays (8fR) — the name-uniqueness check's targets.
 * ALL SIX now live in the globals area (fact_two_obj + fact_dcjdq at the
 * top; fact_hdbzq moved up in 8fa; fact_3_15vbiao/fact_06_3abiao in 8fg;
 * fact_ddszkg in 8fp — the create-family + the init functions +
 * procLongPress need them above this point). Sizes verified against the
 * vendor .bss: fact_ddszkg 5200 B (50 × 104). */

/* judge_name — @0x5900d0 (588 B) — the name-availability check the
 * createDianLing name-uniqueness loop polls. THE MACHINE: it scans SIX
 * object arrays; for each it GATES on the FIRST entry's scan-flag — the
 * s0 pointer is advanced ONLY on the flag==0 path, which exits the array,
 * so the gate is entry[0]'s flag (set iff the array holds any object; the
 * create* family fills slots contiguously from 0) — then compares `name`
 * against every entry's name (@+0) via QString::operator==
 * (_ZeqRK7QStringS1_). Returns 1 if any entry matches (the name is taken —
 * the `li v0,1` @0x5902f8), 0 if not (the `move v0,zero` @0x5902f4). The
 * per-array (count, stride, flag-offset), verified from the six unrolled
 * loops: fact_two_obj (200, 312, +8), fact_ddszkg (50, 104, +12),
 * fact_dcjdq (50, 136, +12), fact_hdbzq (50, 224, +12), fact_3_15vbiao
 * (200, 144, +32), fact_06_3abiao (200, 144, +32). The table below is
 * behaviourally identical to the vendor's six unrolled loops (the gate is
 * constant during a scan — entry[0]'s flag — so checking it once per array
 * ≡ the machine re-checking it each iteration). */
int judge_name(const QString& name)
{
    /* @0x5900d0 (588 B), 2026-12-18 (Ghidra + objdump). Six scans in
     * this order; each stops at the FIRST entry whose in-use flag is 0
     * and returns 1 if an in-use entry's name (QString at +0) equals
     * name. The old form tested only entry 0's flag and then compared
     * every entry, including stale names in freed slots.
     * Array (count, stride in ints, flag index): fact_two_obj (200, 78,
     * 2), fact_ddszkg (50, 26, 3), fact_dcjdq (50, 34, 3), fact_hdbzq
     * (50, 56, 3), fact_3_15vbiao (200, 36, 8), fact_06_3abiao (200,
     * 36, 8). Codegen: same size (588 B); the vendor's loop counter
     * steps by 1 where ours steps by the stride (IV choice; probably
     * struct-typed arrays in the vendor source). */
#define JUDGE_SCAN(arr, count, stride, flag) \
    for (int i = 0; i < (count); i++) { \
        if ((arr)[i * (stride) + (flag)] == 0) \
            break; \
        if (*(QString*)&(arr)[i * (stride)] == name) \
            return 1; \
    }
    JUDGE_SCAN(fact_two_obj, 200, 78, 2)
    JUDGE_SCAN(fact_ddszkg, 50, 26, 3)
    JUDGE_SCAN(fact_dcjdq, 50, 34, 3)
    JUDGE_SCAN(fact_hdbzq, 50, 56, 3)
    JUDGE_SCAN(fact_3_15vbiao, 200, 36, 8)
    JUDGE_SCAN(fact_06_3abiao, 200, 36, 8)
#undef JUDGE_SCAN
    return 0;
}

#define GBK_DIANCI_JIDIANQI \
    "\xb5\xe7\xb4\xc5\xbc\xcc\xb5\xe7\xc6\xf7" /* 电磁继电器 @0x5CE9FC */

#define GBK_DIANCI_JIDIANQI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb5\xe7\xb4\xc5\xbc\xcc" \
    "\xb5\xe7\xc6\xf7\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb" \
    "\xa1\xa3" /* 实验室中的电磁继电器已经用完了。 @0x5D1244 */

int VLECanvasView::createJiDianQi()
{
    /* @0x532f44 (996 B — DECODED, 8fL REAL): the relay (电磁继电器)
     * creation — the fact_dcjdq claim (the createErJiGuan pattern on a
     * 50-slot array of 136-B entries: the flag @+12 == 0 = free). THE
     * MACHINE: scan i = 0..49 (the loop bound is 50 — the "i < 49"
     * claim test below is the off-by-one the vendor wrote: the slti @
     * 0x532fa8 rejects i == 49 with the warning). THE CLAIM (i < 49):
     * [4] = raw584 (x), [8] = raw588 (y) (the type-confusion pattern —
     * the raw coords), name = tr("电磁继电器" @0x5CE9FC) → the QString
     * @+0, [12] = 1 (the scan flag), [20] = 0, [24] = 0.0f (word 0),
     * [28] = 1.875f (word 0x3FF00000), [32] = the bit pattern 0x9999999A
     * and [36] = 0x3FB99999 — THE DOUBLE 0.1 (0x3FB999999999999A) READ AS
     * TWO LWC1 HALVES (the machine's lwc1 pair at [0x5CD208]/[0x5CD20C] —
     * the raw words, NOT floats: -1.588e-23 and 1.45 are the bit patterns'
     * float views — stored literally); the jd tail: jd = jie_dot_no;
     * [40] = jd+1; [52] = jd+2; [64] = jd+3; [68] = jd+4; [80] = jd+5;
     * [92] = jd+6; jie_dot_no = jd+6; creat_key = 0; just_obj_no = i;
     * return 1. NO bmp_fact_two_obj QImage here (unlike the 200-slot
     * family). THE FULL / i >= 49 PATH (@0x5330cc): caption = QString("")
     * (the literal empty string — not the null QString), text =
     * tr("实验室中的电磁继电器已经用完了。" @0x5D1244), NK2MessageBox::
     * warning(this, "", text, null×3, 0, -1); return 0 (TRACED — the
     * epilogue's move v0,zero @0x5331c8). */
    for (int i = 0; i < 50; i++) {
        int* e = fact_dcjdq + i * 34;          /* 136-B entries */
        if (e[3] == 0) {                       /* +12 — the scan flag */
            if (i < 49) {
                e[1] = *(int*)&m_coords576[2]; /* +4 = raw584 */
                e[2] = *(int*)&m_coords576[3]; /* +8 = raw588 */
                QString name = tr(GBK_DIANCI_JIDIANQI);
                *(QString*)e = name;           /* the name @+0 */
                e[3] = 1;                      /* +12 — the scan flag */
                e[5] = 0;                      /* +20 */
                *(float*)&e[6] = 0.0f;         /* +24 */
                *(float*)&e[7] = 1.875f;       /* +28 */
                *(unsigned int*)&e[8] = 0x9999999Au;  /* +32 (lo of 0.1) */
                *(unsigned int*)&e[9] = 0x3FB99999u;  /* +36 (hi of 0.1) */
                int jd = jie_dot_no;
                e[10] = jd + 1;                /* +40 */
                e[13] = jd + 2;                /* +52 */
                e[16] = jd + 3;                /* +64 */
                e[17] = jd + 4;                /* +68 */
                e[20] = jd + 5;                /* +80 */
                e[23] = jd + 6;                /* +92 */
                jie_dot_no = jd + 6;
                creat_key = 0;
                just_obj_no = i;
                return 1;
            }
            break;   /* the free slot at i == 49 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_DIANCI_JIDIANQI_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;
}
#define GBK_SHUIWEIJI \
    "\xcb\xae\xce\xbb\xbc\xc6" /* 水位计 @0x5D160C — the water-level gauge name */

#define GBK_SHUIWEIJI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xcb\xae\xce\xbb\xbc\xc6" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的水位计已经用完了。 @0x5D15EC (已经用完了) */

int VLECanvasView::createShuiWeiJi()
{
    /* @0x551aec (2328 B — DECODED 8fc). THE MACHINE: the fact_two_obj
     * template with the WENDUJI (8fb) DEVIATION SET: (1) i < **199**
     * (slti 199 — NOT the family's 198); (2) the claim writes NO type —
     * the type 84 (E_KEY_84) is written in THE TAIL (+4 @0x551e58);
     * (3) NO dingyibl, NO make_fact_two_obj_pici; (4) THE QImage LEG —
     * bmp_shuiweiji's copy ([gp-27736] = slot 0x645A88 → 0x648590 =
     * bmp_shuiweiji, the dynsym OBJECT; deferred, 8fP/8fQ pattern) with
     * creat_key = 0 BEFORE it. THE CLAIM: [20]/[24] = raw584/588; name =
     * the name-uniqueness loop (水位计 + number(s1); the store-phase
     * rebuild as §38fh). THE TAIL: [4]=84; jd tail [28]/[32]/[36] +
     * jie_dot_no=jd+3; [8]=1 (the flag — a tail write); [16]=1 (NOT 0);
     * the attribute block ([40]=-11, [44]=-34, [48]=-11, [52]=-34,
     * [104]=11, [108]=-34, [112]=11, [116]=-34, [224]=36, [228]=26, the
     * {26,36} block [168..220] — the WENDUJI SHAPE (the DianLing
     * mid-swap, e[52..55] = 26,26,36,26); the floats (§38fk): +232/+236
     * = the words of double 1e-80 @0x5D0F68 (WENduJI's DIRTY pair —
     * union casts); +256/+260 = 0.0f/2.0f — the words of double **2.0**
     * @0x5CE1C0 (bit-clean); +264/+268 = 0.0f/2.53125f — the words of
     * double 9.0 @0x5D0FA0 (9V's pair; bit-clean). NO +240/+244.
     * just_obj_no=i; return 1. THE FAIL PATH: caption "", text 水位计
     * message @0x5D15EC, warning(...) — the same QString::null [gp-29988]
     * args (params 4-6; unreachable, gate-inert), return 0. */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 199) {                  /* NOT 198 — the vendor's slti 199 */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                /* (NO type write in the claim — the type 84 is in the tail) */
                /* THE NAME-UNIQUENESS LOOP (§38fd..§38fp): name = 水位计 +
                 * number(s1), judge_name polls; s1++ until judge_name
                 * returns 0 (available). The skeleton's arrays are empty
                 * so judge_name returns 0 on the first try (s1 stays 1). */
                int s1 = 1;
                QString name;
                for (;;) {
                    name = tr(GBK_SHUIWEIJI);
                    name += QString::number(s1, 10);
                    if (judge_name(name) == 0)
                        break;
                    s1++;
                }
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[1] = 84;                  /* +4 — the type (THE TAIL WRITE) */
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[9] = jd + 3;              /* +36 */
                e[4] = 1;                   /* +16 — NOT 0 */
                e[56] = 36; e[57] = 26;     /* +224/228 */
                e[10] = -11; e[12] = -11;   /* +40/48 */
                e[11] = -34; e[13] = -34;   /* +44/52 */
                e[26] = 11;  e[27] = -34;   /* +104/108 */
                e[28] = 11;  e[29] = -34;   /* +112/116 */
                e[42] = 26; e[43] = 36; e[44] = 26; e[45] = 36;
                e[46] = 36; e[47] = 26; e[48] = 36; e[49] = 26;
                e[50] = 26; e[51] = 36; e[52] = 26; e[53] = 26;
                e[54] = 36; e[55] = 26;     /* +168..220 — the {26,36} block,
                                             * the WENDUJI shape (e[52..55]
                                             * = 26,26,36,26) */
                e[2] = 1;                   /* +8 — the flag (tail write) */
                /* THE TYPE-CONFUSED DOUBLE WORDS (§38fk): */
                union { int i; float f; } fb;
                fb.i = (int)0x174d6123;     /* the low word of double 1e-80 */
                *(float*)&e[58] = fb.f;     /* +232 — WENduJI's pair */
                fb.i = (int)0x2f52f8ac;     /* the high word of double 1e-80 */
                *(float*)&e[59] = fb.f;     /* +236 */
                *(float*)&e[66] = 0.0f;     /* +264 — the double-9.0 words */
                *(float*)&e[67] = 2.53125f; /* +268 (9V's pair, bit-clean) */
                *(float*)&e[64] = 0.0f;     /* +256 — the double-2.0 words */
                *(float*)&e[65] = 2.0f;     /* +260 (bit-clean) */
                just_obj_no = i;
                creat_key = 0;              /* BEFORE the QImage leg */
                bmp_fact_two_obj[i] = (int)new QImage;  /* + the bmp_shuiweiji
                                     * source copy (new(4)+QImage()+
                                     * operator=(SRC.copy())+~QImage) —
                                     * DEFERRED with the resource round
                                     * (the function is dead behind the gate) */
                /* NO dingyibl, NO pici — the vendor calls NEITHER */
                return 1;
            }
            break;   /* the free slot at i >= 199 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_SHUIWEIJI_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}
#define GBK_WENDUJI \
    "\xce\xc2\xb6\xc8\xbc\xc6" /* 温度计 @0x5D15E4 — the thermometer name */

#define GBK_WENDUJI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xce\xc2\xb6\xc8\xbc\xc6" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的温度计已经用完了。 @0x5D15C4 (已经用完了) */

int VLECanvasView::createWenDuJi()
{
    /* @0x5511d8 (2324 B — DECODED 8fb). THE MACHINE: the fact_two_obj
     * claim + name-uniqueness loop with FOUR DEVIATIONS: (1) the claim
     * limit is i < **199** (slti 199 — NOT the family's 198!); (2) the
     * claim writes NO type — the type 85 (E_KEY_85) is written in THE
     * TAIL (+4 @0x55154c); (3) NO dingyibl, NO make_fact_two_obj_pici
     * (neither is called); (4) THE QImage LEG (bmp_wenduji's copy —
     * [gp-25524] = slot 0x64632C → 0x648598 = bmp_wenduji, the dynsym
     * OBJECT; the 8fa-resolved slot mechanism; deferred with the
     * resource round, 8fP/8fQ pattern) and creat_key = 0 happens
     * BEFORE the leg. THE CLAIM: [20]/[24] = raw584/588; name = the
     * name-uniqueness loop (温度计 + number(s1); the store-phase rebuild
     * as §38fh). THE TAIL: [4]=85; jd tail [28]/[32]/[36] +
     * jie_dot_no=jd+3; [8]=1 (the flag — also a tail write);
     * [16]=1 (NOT 0); the attribute block ([40]=26, [44]=-55, [48]=26,
     * [52]=-55, [104]=26, [108]=57, [112]=26, [116]=57, [224]=69,
     * [228]=26, the {26,69} block [168..220] — the DianLing SHAPE but
     * with the UNIQUE e[52..55] = 26,26,69,26); the floats (§38fk —
     * the type-confused double words): +232/+236 = the words of double
     * 1e-80 @0x5D0F68 (0x174d6123 = 6.636e-25f, 0x2f52f8ac = 1.919e-10f
     * — DIRTY, union casts); +256/+260 = 0.0f/-2.71875f — the words of
     * double **-15.0** @0x5D0FC0 (the FIRST NEGATIVE pair; bit-clean);
     * +264/+268 = 0.0f/2.890625f — the words of double 25.0 @0x5D0FC8
     * (BZX's pair; bit-clean). NO +240/+244. just_obj_no=i; return 1.
     * THE FAIL PATH: caption "", text 温度计 message @0x5D15C4,
     * warning(...) — the same QString::null [gp-29988] args (params 4-6;
     * unreachable, gate-inert), return 0. */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 199) {                  /* NOT 198 — the vendor's slti 199 */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                /* (NO type write in the claim — the type 85 is in the tail) */
                /* THE NAME-UNIQUENESS LOOP (§38fd..§38fo): name = 温度计 +
                 * number(s1), judge_name polls; s1++ until judge_name
                 * returns 0 (available). The skeleton's arrays are empty
                 * so judge_name returns 0 on the first try (s1 stays 1). */
                int s1 = 1;
                QString name;
                for (;;) {
                    name = tr(GBK_WENDUJI);
                    name += QString::number(s1, 10);
                    if (judge_name(name) == 0)
                        break;
                    s1++;
                }
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[1] = 85;                  /* +4 — the type (THE TAIL WRITE) */
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[9] = jd + 3;              /* +36 */
                e[4] = 1;                   /* +16 — NOT 0 */
                e[56] = 69; e[57] = 26;     /* +224/228 */
                e[10] = 26;  e[12] = 26;    /* +40/48 */
                e[11] = -55; e[13] = -55;   /* +44/52 */
                e[26] = 26;  e[27] = 57;    /* +104/108 */
                e[28] = 26;  e[29] = 57;    /* +112/116 */
                e[42] = 26; e[43] = 69; e[44] = 26; e[45] = 69;
                e[46] = 69; e[47] = 26; e[48] = 69; e[49] = 26;
                e[50] = 26; e[51] = 69; e[52] = 26; e[53] = 26;
                e[54] = 69; e[55] = 26;     /* +168..220 — the {26,69} block,
                                             * the UNIQUE e[52..55] = 26,26,69,26 */
                e[2] = 1;                   /* +8 — the flag (tail write) */
                /* THE TYPE-CONFUSED DOUBLE WORDS (§38fk): */
                union { int i; float f; } fb;
                fb.i = (int)0x174d6123;     /* the low word of double 1e-80 */
                *(float*)&e[58] = fb.f;     /* +232 — 6.636e-25f */
                fb.i = (int)0x2f52f8ac;     /* the high word of double 1e-80 */
                *(float*)&e[59] = fb.f;     /* +236 — 1.919e-10f */
                *(float*)&e[66] = 0.0f;     /* +264 — the double-25.0 words */
                *(float*)&e[67] = 2.890625f;/* +268 (BZX's pair, bit-clean) */
                *(float*)&e[64] = 0.0f;     /* +256 — the double-15.0 words */
                *(float*)&e[65] = -2.71875f;/* +260 — THE FIRST NEGATIVE pair */
                just_obj_no = i;
                creat_key = 0;              /* BEFORE the QImage leg */
                bmp_fact_two_obj[i] = (int)new QImage;  /* + the bmp_wenduji
                                     * source copy (new(4)+QImage()+
                                     * operator=(SRC.copy())+~QImage) —
                                     * DEFERRED with the resource round
                                     * (the function is dead behind the gate) */
                /* NO dingyibl, NO pici — the vendor calls NEITHER */
                return 1;
            }
            break;   /* the free slot at i >= 199 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_WENDUJI_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — the standard 0 */
}
#define GBK_XIANQUAN_CHITIE \
    "\xcf\xdf\xc8\xa6\xd3\xeb\xb4\xc5\xcc\xfa" /* 线圈与磁铁 @0x5CE6C0 — the coil-and-magnet name */

#define GBK_XIANQUAN_CHITIE_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xcf\xdf\xc8\xa6\xba\xcd\xb4\xc5\xcc\xfa" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中线圈和磁铁已经用完了。 @0x5D12CC — note: 实验室中 (no 的)
     * and 和 (not 与) — the vendor's literal wording */

int VLECanvasView::createXianQuanChiTie()
{
    /* @0x534ff0 (1336 B — DECODED, 8fQ REAL): the coil-and-magnet (线圈与
     * 磁铁) creation — the createJiuLiuFaDianJi template (fact_two_obj
     * claim, flag @+8, i < 198 — the slti @0x535054) with the
     * component-specific attribute block and the rich float layout. THE
     * CLAIM: [4] = 91 (the type); [20]/[24] = raw584/588; [52]/[44] = -15;
     * name = tr("线圈与磁铁" @0x5CE6C0) @+0; [228] = 22, [112] = 20,
     * [116] = 11; the 22 block [168..224] (15 slots); [40]/[104]/[48] =
     * 20, [108] = 11; THE TAIL: jd = jie_dot_no; [28] = jd+1; [32] = jd+2;
     * [36] = jd+3; jie_dot_no = jd+3; [8] = 1; [232]/[236] = 0.0f/1.875f
     * (the 'de'-11344 pair); [256]/[260] = 0.0f/3.3828125f (the 'de'+3976/
     * 3980 pair); [264]/[268] = 0.0f/2.375f and [272]/[276] = 0.0f/2.375f
     * (the 'de'-3536/3532 pair, stored TWICE); [16]/[240]/[244] = 0;
     * creat_key = 0; just_obj_no = i; bmp_fact_two_obj[i] = new QImage —
     * the MACHINE additionally assigns it a COPY of the bmp_xianquan0
     * global (@0x53520c-535258, the same copy shape as createWanYongBiao's
     * bmp_wanyongbiao). NO +580 WORD increment. return 1. THE bmp_xianquan0
     * COPY is deferred with the resource round (the skeleton uses the
     * sibling (int)new QImage pattern; the function is dead behind the
     * gate). THE FAIL PATH (@0x53528c): caption = QString("") (literal
     * @0x5CF380), text = tr("实验室中线圈和磁铁已经用完了。" @0x5D12CC —
     * the vendor's wording: 实验室中 (no 的) + 和), NK2MessageBox::warning
     * (..., 0, -1); return 0 (TRACED — the move v0,zero @0x535388). */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 91;                  /* +4 — the type */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[13] = -15; e[11] = -15;   /* +52/44 */
                e[57] = 22;                 /* +228 */
                e[28] = 20; e[29] = 11;     /* +112/116 */
                e[42] = 22; e[43] = 22; e[44] = 22; e[45] = 22;
                e[46] = 22; e[47] = 22; e[48] = 22; e[49] = 22;
                e[50] = 22; e[51] = 22; e[52] = 22; e[53] = 22;
                e[54] = 22; e[55] = 22; e[56] = 22;  /* +168..224 */
                e[10] = 20; e[26] = 20; e[12] = 20;  /* +40/104/48 */
                e[27] = 11;                 /* +108 */
                QString name = tr(GBK_XIANQUAN_CHITIE);
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                *(float*)&e[58] = 0.0f;     /* +232 */
                *(float*)&e[59] = 1.875f;   /* +236 */
                *(float*)&e[64] = 0.0f;     /* +256 */
                *(float*)&e[65] = 3.3828125f; /* +260 */
                *(float*)&e[66] = 0.0f;     /* +264 */
                *(float*)&e[67] = 2.375f;   /* +268 */
                *(float*)&e[68] = 0.0f;     /* +272 */
                *(float*)&e[69] = 2.375f;   /* +276 */
                e[4] = 0;                   /* +16 */
                e[60] = 0; e[61] = 0;       /* +240/244 */
                just_obj_no = i;
                creat_key = 0;
                bmp_fact_two_obj[i] = (int)new QImage;  /* + the bmp_xianquan0
                                     * copy — deferred (the comment above) */
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");
    QString msg = tr(GBK_XIANQUAN_CHITIE_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — TRACED 8fQ (move v0,zero @0x535388) */
}
/* the GENERIC device-full message (@0x5D1290 — the same bytes as
 * GBK_JIULIUFADIJI_FULL below; defined here because the 8fM functions
 * precede the 8fK block) */
#define GBK_DEVICE_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xc6\xf7\xbc\xfe" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3"

#define GBK_ZHILIU_DIANDONGJI \
    "\xd6\xb1\xc1\xf7\xb5\xe7\xb6\xaf\xbb\xfa" /* 直流电动机 @0x5D12AC */

int VLECanvasView::createZhiLiuDianDongJi()
{
    /* @0x534608 (1260 B — DECODED, 8fM REAL): the DC motor (直流电动机)
     * creation — the createJiuLiuFaDianJi template (the fact_two_obj claim,
     * flag @+8, i < 198 — the slti @0x534184). THE CLAIM: [4] = 94 (the
     * type); [20]/[24] = raw584/588; [40]/[48] = 1 (the JiuLiu template has
     * 3 — the vendor's literal 1); name = tr("直流电动机") @+0; [224]=41,
     * [228]=28; [52]=36 and [44]=36 (the JiuLiu template has 33); [112]=-6,
     * [116]=47, [104]=-6, [108]=47; the 41/28 alternating block [168..220];
     * THE TAIL (byte-identical to the JiuLiu tail): jd = jie_dot_no; [28] =
     * jd+1; [32] = jd+2; [36] = jd+3; jie_dot_no = jd+3; [8] = 1; [272] =
     * f2 (the 'de'+3960 pair), [276] = f3; [232] = 0.0f, [236] = 1.875f;
     * [16] = 0; [240]/[244]/[256]/[260] = 0; [264] = f2, [268] = f3;
     * creat_key = 0; just_obj_no = i; bmp_fact_two_obj[i] = new QImage;
     * +580 WORD += 1; return 1. THE FAIL PATH (@0x534380): caption =
     * QString("") (literal), text = tr("实验室中的器件已经用完了。" @0x5D1290 —
     * the GENERIC device message), NK2MessageBox::warning(...), return 0
     * (TRACED — the epilogue's move v0,zero @0x53447c). */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {
            if (i < 198) {
                e[1] = 94;                       /* +4 — the type */
                e[5] = *(int*)&m_coords576[2];   /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];   /* +24 = raw588 */
                e[12] = 1; e[10] = 1;            /* +48/40 */
                QString name = tr(GBK_ZHILIU_DIANDONGJI);
                *(QString*)e = name;             /* the name @+0 */
                e[56] = 41; e[57] = 28;          /* +224/228 */
                e[13] = 36;                      /* +52 */
                e[28] = -6; e[29] = 47;          /* +112/116 */
                e[42] = 41; e[43] = 28;          /* +168/172 */
                e[44] = 41; e[45] = 28;          /* +176/180 */
                e[46] = 41; e[47] = 28;          /* +184/188 */
                e[48] = 41; e[49] = 28;          /* +192/196 */
                e[50] = 41; e[51] = 28;          /* +200/204 */
                e[52] = 41; e[53] = 28;          /* +208/212 */
                e[54] = 41; e[55] = 28;          /* +216/220 */
                e[11] = 36; e[26] = -6; e[27] = 47;  /* +44/104/108 */
                int jd = jie_dot_no;
                e[7] = jd + 1;                   /* +28 */
                e[8] = jd + 2;                   /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                        /* +8 */
                e[9] = jd + 3;                   /* +36 */
                *(float*)&e[68] = 0.0f;          /* +272 = f2 */
                *(float*)&e[69] = 2.3125f;       /* +276 = f3 */
                creat_key = 0;
                just_obj_no = i;
                *(float*)&e[58] = 0.0f;          /* +232 = f0 */
                *(float*)&e[59] = 1.875f;        /* +236 = f1 */
                e[4] = 0;                        /* +16 */
                e[60] = 0; e[61] = 0;            /* +240/244 */
                e[64] = 0; e[65] = 0;            /* +256/260 */
                *(float*)&e[66] = 0.0f;          /* +264 = f2 */
                *(float*)&e[67] = 2.3125f;       /* +268 = f3 */
                bmp_fact_two_obj[i] = (int)new QImage;
                *(int*)&m_coords576[1] += 1;     /* +580 */
                return 1;
            }
            break;
        }
    }
    QString caption("");
    QString msg = tr(GBK_DEVICE_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;
}

#define GBK_ZHILIU_FADIANJI \
    "\xd6\xb1\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa" /* 直流发电机 @0x5CE904 */

int VLECanvasView::createZhiLiuFaDianJi()
{
    /* @0x53411c (1260 B — DECODED, 8fM REAL): the DC generator (直流发电机)
     * creation — the createJiuLiuFaDianJi template (the fact_two_obj claim,
     * flag @+8, i < 198 — the slti @0x534184). THE CLAIM: [4] = 95 (the
     * type); [20]/[24] = raw584/588; [40]/[48] = 1 (the JiuLiu template has
     * 3 — the vendor's literal 1); name = tr("直流发电机") @+0; [224]=41,
     * [228]=28; [52]=36 and [44]=36 (the JiuLiu template has 33); [112]=-6,
     * [116]=47, [104]=-6, [108]=47; the 41/28 alternating block [168..220];
     * THE TAIL (byte-identical to the JiuLiu tail): jd = jie_dot_no; [28] =
     * jd+1; [32] = jd+2; [36] = jd+3; jie_dot_no = jd+3; [8] = 1; [272] =
     * f2 (the 'de'+3960 pair), [276] = f3; [232] = 0.0f, [236] = 1.875f;
     * [16] = 0; [240]/[244]/[256]/[260] = 0; [264] = f2, [268] = f3;
     * creat_key = 0; just_obj_no = i; bmp_fact_two_obj[i] = new QImage;
     * +580 WORD += 1; return 1. THE FAIL PATH (@0x534380): caption =
     * QString("") (literal), text = tr("实验室中的器件已经用完了。" @0x5D1290 —
     * the GENERIC device message), NK2MessageBox::warning(...), return 0
     * (TRACED — the epilogue's move v0,zero @0x53447c). */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {
            if (i < 198) {
                e[1] = 95;                       /* +4 — the type */
                e[5] = *(int*)&m_coords576[2];   /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];   /* +24 = raw588 */
                e[12] = 1; e[10] = 1;            /* +48/40 */
                QString name = tr(GBK_ZHILIU_FADIANJI);
                *(QString*)e = name;             /* the name @+0 */
                e[56] = 41; e[57] = 28;          /* +224/228 */
                e[13] = 36;                      /* +52 */
                e[28] = -6; e[29] = 47;          /* +112/116 */
                e[42] = 41; e[43] = 28;          /* +168/172 */
                e[44] = 41; e[45] = 28;          /* +176/180 */
                e[46] = 41; e[47] = 28;          /* +184/188 */
                e[48] = 41; e[49] = 28;          /* +192/196 */
                e[50] = 41; e[51] = 28;          /* +200/204 */
                e[52] = 41; e[53] = 28;          /* +208/212 */
                e[54] = 41; e[55] = 28;          /* +216/220 */
                e[11] = 36; e[26] = -6; e[27] = 47;  /* +44/104/108 */
                int jd = jie_dot_no;
                e[7] = jd + 1;                   /* +28 */
                e[8] = jd + 2;                   /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                        /* +8 */
                e[9] = jd + 3;                   /* +36 */
                *(float*)&e[68] = 0.0f;          /* +272 = f2 */
                *(float*)&e[69] = 2.3125f;       /* +276 = f3 */
                creat_key = 0;
                just_obj_no = i;
                *(float*)&e[58] = 0.0f;          /* +232 = f0 */
                *(float*)&e[59] = 1.875f;        /* +236 = f1 */
                e[4] = 0;                        /* +16 */
                e[60] = 0; e[61] = 0;            /* +240/244 */
                e[64] = 0; e[65] = 0;            /* +256/260 */
                *(float*)&e[66] = 0.0f;          /* +264 = f2 */
                *(float*)&e[67] = 2.3125f;       /* +268 = f3 */
                bmp_fact_two_obj[i] = (int)new QImage;
                *(int*)&m_coords576[1] += 1;     /* +580 */
                return 1;
            }
            break;
        }
    }
    QString caption("");
    QString msg = tr(GBK_DEVICE_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;
}
/* @0x53259C (1196 B): a 注释 (note box). Claims a zhu_shi_s record
 * (100 × 56 B; flag +0, x/y +4/+8, the text lines +48), clears its
 * lines and opens vleNoteEdit on it (vleNoteEdit reads just_obj_no).
 * The vendor writes 0 to the flag here, not 1 (statement order after
 * clear() is what matches the register allocation). Notes 16 §78. */
struct ZssObj {
    int         flag;    /* +0 */
    int         x, y;    /* +4/+8 */
    int         w[9];    /* +12..+47 */
    QStringList lines;   /* +48 */
    int         w52;     /* +52 */
};
#define ZSS(i)      ((*(ZssObj (*)[100])zhu_shi_s)[i])
int VLECanvasView::createZhuShi()
{
    int i;
    int* p = &ZSS(0).flag;
    for (i = 0; i < 100; i++, p += 14)
        if (*p == 0)
            break;
    if (i >= 98) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xc4\xfa\xd2\xd1\xbe\xad\xca\xb9\xd3\xc3\xcd\xea\xc1\xcb" "100"
               "\xb8\xf6\xd7\xa2\xca\xcd\xbf\xf0\xa1\xa3"),   /* 您已经使用完了100个注释筐。 (sic) */
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    ZSS(i).lines.clear();
    ZSS(i).flag = 0;
    ZSS(i).x = m_icoords576[2];
    ZSS(i).y = m_icoords576[3];
    just_obj_no = i;
    vleNoteEdit dlg(parentWidget(), "");
    dlg.exec();
    creat_key = 0;
    return 1;
}

#define GBK_JIULIUFADIANJI \
    "\xbd\xbb\xc1\xf7\xb7\xa2\xb5\xe7\xbb\xfa" /* 交流发电机 @0x5CE8F8 */

#define GBK_JIULIUFADIJI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xc6\xf7\xbc\xfe" \
    "\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xa1\xa3" \
    /* 实验室中的器件已经用完了。 @0x5D1290 — the GENERIC device warning */

#define GBK_ERJI_GUAN \
    "\xb6\xfe\xbc\xab\xb9\xdc" /* 二极管 @0x5D1268 — the diode name */

#define GBK_ERJI_GUAN_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xb6\xfe\xbc\xab" \
    "\xb9\xdc\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb" \
    "\xa1\xa3" /* 实验室中的二极管已经用完了。 @0x5D121C */

#define GBK_HEIHEZI_FULL \
    "\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xba\xda\xba\xd0" \
    "\xd7\xd3\xd2\xd1\xbe\xad\xca\xb9\xd3\xc3\xcd\xea\xc1\xcb" \
    "\xa1\xa3" /* 实验中的黑盒子已经使用完了。 @0x5D11E0 */

int VLECanvasView::createHeiHeZi()
{
    /* @0x532328 (628 B — DECODED, 8fI REAL): the heihezi[] slot probe.
     * THE MACHINE: for (v1 = heihezi; v1 != heihezi+2800; v1 += 28)
     * — the FIRST free slot (flag@+0 == 0) → { make_heihezi = 1
     * (@0x532388); old_x = word584; old_y = word588; heihezi_x1 =
     * word584; heihezi_y1 = word588 (the raw m_coords576 words — the
     * type-confusion pattern); return 1 }; the array full → the
     * warning: NK2MessageBox::warning(this, "" , tr("实验中的黑盒子
     * 已经使用完了。" GBK @0x5D11E0), null×3, 0, -1) — the caption/
     * text slot pair ("" @sp+44, tr @sp+40 — the two destructor runs
     * @0x532428/0x532470 prove both constructed). The warning path's
     * RETURN untraced (the skeleton returns 0 — documented). */
    for (int i = 0; i < 100; i++) {
        if (((int*)((char*)heihezi + i * 28))[0] == 0) {   /* the flag */
            make_heihezi = 1;
            old_x = *(int*)&m_coords576[2];    /* +584 — raw */
            old_y = *(int*)&m_coords576[3];    /* +588 — raw */
            heihezi_x1 = old_x;
            heihezi_y1 = old_y;
            return 1;
        }
    }
    QString msg = tr(GBK_HEIHEZI_FULL);
    NK2MessageBox::warning(this, QString(), msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — untraced (approximation) */
}
/* @0x5319E0 (1572 B): a 图片 object. Claims a pic record (200 × 16 B:
 * QImage* +0, x/y +4/+8, flag +12), lets the user pick a picture under
 * VLE_PICTURE_DIR and loads it. Notes 16 §78. */
extern QString VLE_PICTURE_DIR;   /* vlfile.cpp, 0x6484AC */
struct PicObj {
    QImage* img;   /* +0 */
    int     x, y;  /* +4/+8 */
    int     flag;  /* +12 */
};
#define PIC(i)      ((*(PicObj (*)[200])pic)[i])
int VLECanvasView::createTuPian()
{
    int i;
    int* p = &PIC(0).flag;
    for (i = 0; i < 200; i++, p += 4)
        if (*p == 0)
            break;
    if (i >= 198) {
        NK2MessageBox::warning(this, QString(""),
            tr("\xc4\xfa\xd2\xd1\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xca\xb5\xd1\xe9\xca\xd2\xd6\xd0"
               "\xb5\xc4\xcd\xbc\xc6\xac\xb6\xd4\xcf\xf3\xa1\xa3"),   /* 您已经用完了实验室中的图片对象。 */
            QString::null, QString::null, QString::null, 0, -1);
        return 0;
    }
    NMFileBrowser* fb = new NMFileBrowser(this, 0, TRUE, 0);
    fb->setMultiSelection(FALSE);
    fb->changeCaption(tr("\xd1\xa1\xd4\xf1\xcd\xbc\xc6\xac"));   /* 选择图片 */
    fb->setDir(VLE_PICTURE_DIR);
    fb->setNameFilter(QString("*.bmp;*.png;*.gif;*.jpg"));
    if (fb->exec(FALSE) == 1) {
        QString path = ((NMFileItem*)fb->selectedItem())->getFilePath();
        QImage* img = new QImage;
        PIC(i).img = img;
        img->load(path, 0);
        PIC(i).flag = 1;
        PIC(i).x = m_icoords576[2];
        PIC(i).y = m_icoords576[3];
        just_obj_no = i;
    } else {
        adjust_key = 0;
        adjustObject(0);
    }
    delete fb;
    creat_key = 0;
    return 1;
}

void VLECanvasView::changePictureOrSymbol()
{
    /* @0x5267fc (180 B — DECODED, 8fE REAL): the show_sign TOGGLE + the
     * pici loop + the redraw tail. THE MACHINE: if (show_sign != 0) →
     * path B @0x5268a8 { show_sign = 0 (the delay-slot store @0x5268ac);
     * b → the loop }; else { show_sign = 1 (@0x526840); fall into the
     * loop } — both paths run the SAME loop: for (i = 0; i < 200; ) {
     * f8 = fact_two_obj[i].field8 (s1 = fact_two_obj+8, +312/iter — the
     * stride-312 entries); i++; if (f8 == 0) → break (the delay-slot s1
     * advance is dead on this path); make_fact_two_obj_pic(i) (the 8fr
     * CORRECTION: a0 = i is LIVE — _Z21make_fact_two_obj_pici = the
     * 21-char name + the int param); if (i == 200) → break; } redraw(this) (tail
     * @0x526884). The skeleton's loop (the machine's rotated form
     * normalized): */
    if (show_sign)
        show_sign = 0;
    else
        show_sign = 1;
    for (int i = 0; i < 200; i++) {
        if (((int*)fact_two_obj)[i * 78 + 2] == 0)   /* field8 @+8 = int 2 (stride 312 = 78 ints) */
            break;
        make_fact_two_obj_pic(i);   /* 8fr CORRECTION: a0 = i is LIVE — the
                                     * mangled _Z21...pici = the 21-char name
                                     * + the int param (the old "DEAD" reading
                                     * was the misparse) */
    }
    redraw();   /* the tail @0x526884 */
}

void VLECanvasView::update_t()
{
    /* @0x52f464 (508 B). The program clock: dt = (clock() - the float
     * base at this+612) / 1000000.0f (de+7132 = 0x5D1BDC; the earlier
     * "2.0f" note read 0x5D1BD8), i.e. seconds. dt is added to the time
     * variable myallbl.b[0] (its value text, via toDouble and
     * QString::number 'g' 6) and to the double at +376 of every live
     * fun_graph record (flag +68, at most 10). Then the base becomes
     * the new clock() and stepRepaint() is emitted. The vendor's
     * a0 = fun_graph+3908 is the loop's end pointer. Checked against
     * the disassembly only. */
    float now = (float)clock();
    float dt = (now - m_reserved612) / 1000000.0f;
    myallbl.b[0].value = QString::number(myallbl.b[0].value.toDouble() + dt);
    for (int n = 0; n < 10; n++) {
        int* g = fun_graph + n * 96;
        if (g[17] == 0)
            break;
        *(double*)(void*)(g + 94) += dt;
    }
    m_reserved612 = now;
    stepRepaint();
}

void VLECanvasView::haveAdjustedObject()
{
    /* @0x5233a8 (908 B — DECODED REAL 8fm — the adjust dispatcher). THE
     * MACHINE: moving = 0 ([gp-25124] = slot 0x6464BC → 0x64837C — THE
     * ENTRY STORE); x = raw584 ([+584]); if (x <= 0) x = 10 (the store
     * + the register); y = raw588; if (y <= 0) y = 10; the canvas-rect
     * clamps: w = [+84]-[+76]+1, h = [+88]-[+80]+1; if (x >= w) raw584 =
     * w-9; if (y >= h) raw588 = h-9 (the registers keep the OLD values —
     * the case paths RE-READ the memory, so the clamped values are what
     * the cases store). THEN the adjust_key dispatch (the delay-slot
     * slti tricks: the >= 56 path's bnez carries v0 = (ak < 82) in its
     * delay slot — ak >= 82 → the fact path):
     * - ak ∈ {1, 2} (the < 9 chain's ak-1 <u 2 test) → FACT
     * - ak ∈ {3..8, 9..11, 13..51} → RETURN (no-op)
     * - ak == 12 → fact_hdbzq[jon]: +4 = raw584-d_x, +8 = raw588-d_y
     *   (the 224-stride: jon<<8 - jon<<5)
     * - ak ∈ {52..55} → FACT
     * - ak >= 82 → FACT
     * - ak == 71 → fact_ddszkg[jon]: +4/+8 (the 104-stride: ((16j-4j)+j)<<3)
     * - ak ∈ {56..70} → FACT (the constant sltiu v0,1,2 quirk — always
     *   taken; 71 checked first)
     * - ak == 81 → fact_dcjdq[jon]: +4/+8 (the 136-stride: jon<<7+jon<<3)
     * - ak ∈ {72..80} → RETURN
     * FACT (52344c): fact_two_obj[jon]: +20 = raw584-d_x, +24 = raw588-d_y
     * (G1 = [gp-24960] → d_x @0x648370; G2 = [gp-29204] → d_y @0x648374;
     * the 312-stride). THE DEAD BLOCKS (documented, NOT reproduced —
     * unreachable through the live edges): ak == 1000 → zhu_shi_s+56j
     * (the ak>=82 → FACT edge preempts); ak >= 1001 → pic+16j; ak ∈
     * [91,96) → FACT; ak == 41 → fact_3_15vbiao+144j; ak == 51 →
     * fact_06_3abiao+144j; the 523524 chain internals (<13, <42). The
     * dead cases corroborate the array sizes (zhu_shi_s 5600 = 100×56,
     * pic 3200 = 200×16). The case paths all RE-READ just_obj_no and
     * raw584/588 from memory. */
    /* REWRITTEN 2026-12-18 from Ghidra's decompile, checked against
     * objdump. The old dispatch was wrong for most keys: it returned for
     * 4..8, sent all of 56..70 and everything >= 82 to fact_two_obj, and
     * lacked the 41/51/1000/4000 cases. The clamp was also off by one
     * (the vendor stores right - left - 9). */
#define HAO_X (m_icoords576[2])   /* +584 — raw584 */
#define HAO_Y (m_icoords576[3])   /* +588 — raw588 */
    int* r = (int*)((char*)this + 76);       /* the rect {left, top, right, bottom} */
    moving = 0;
    if (HAO_X <= 0) HAO_X = 10;
    if (HAO_Y <= 0) HAO_Y = 10;
    if (HAO_X >= r[2] - r[0] + 1) HAO_X = r[2] - r[0] - 9;
    if (HAO_Y >= r[3] - r[1] + 1) HAO_Y = r[3] - r[1] - 9;
    int* e;
    switch (adjust_key) {
    case 1: case 2: case 4: case 5: case 6: case 7: case 8:
    case 13: case 14: case 21: case 22: case 23: case 24: case 25:
    case 52: case 53: case 54: case 55: case 61: case 62:
    case 82: case 83: case 84: case 85:
    case 91: case 92: case 93: case 94: case 95:
        e = fact_two_obj + just_obj_no * 78;     /* 312-B records */
        e[5] = HAO_X - d_x;                         /* +20 */
        e[6] = HAO_Y - d_y;                         /* +24 */
        return;
    case 12:
        e = fact_hdbzq + just_obj_no * 56;       /* 224-B records */
        e[1] = HAO_X - d_x;                         /* +4 (each case stores its own) */
        e[2] = HAO_Y - d_y;
        return;
    case 41:
        e = fact_3_15vbiao + just_obj_no * 36;   /* 144-B records */
        e[1] = HAO_X - d_x;
        e[2] = HAO_Y - d_y;
        return;
    case 51:
        e = fact_06_3abiao + just_obj_no * 36;   /* 144-B records */
        e[1] = HAO_X - d_x;
        e[2] = HAO_Y - d_y;
        return;
    case 71:
        e = fact_ddszkg + just_obj_no * 26;      /* 104-B records */
        e[1] = HAO_X - d_x;
        e[2] = HAO_Y - d_y;
        return;
    case 81:
        e = fact_dcjdq + just_obj_no * 34;       /* 136-B records */
        e[1] = HAO_X - d_x;
        e[2] = HAO_Y - d_y;
        return;
    case 1000:
        e = zhu_shi_s + just_obj_no * 14;        /* 56-B notes */
        e[1] = HAO_X - d_x;
        e[2] = HAO_Y - d_y;
        return;
    case 4000:
        e = pic + just_obj_no * 4;               /* 16-B pictures */
        e[1] = HAO_X - d_x;
        e[2] = HAO_Y - d_y;
        return;
    default:
        return;
    }
#undef HAO_X
#undef HAO_Y
}

/* The VLStorage pair — defined in vlfile.cpp (the VLStorage round —
 * saveDataToFile @0x464860 1108/1096, readDataFromFile @0x46583C
 * 2416/2060 — both reconstructed there; the externs here link). */
void readDataFromFile(const QString& path, QStringList& list);
void saveDataToFile(const QString& path, QStringList& list);

void VLECanvasView::saveToFile(const QString& listFile, const char* blobFile)
{
    /* @0x541a90 (1668 B — DECODED, 8fF REAL): the TWO-output save. THE
     * MACHINE: if (!blobFile) → the tail; f1 = fopen(blobFile, "wb"
     * @0x5CDA60); if (!f1) → the tail; for (e = pic+12; e != pic+3212;
     * e += 16) { if (!*e) → cleanup; temp = QString("/tmp/tmpimg.png"
     * @0x5CDB18 — the literal pool); ((QImage*)(e-12))->save(temp, ""
     * @0x5CD9F4 — the extension-detected format); f2 = fopen(the literal,
     * "rb" @0x5D3A68); if (!f2) → cleanup; fseek END; size = ftell;
     * fseek SET; buf = malloc(size); if (!buf) → cleanup; fread(buf,
     * size, 1, f2); fclose(f2); fwrite(&size, 4, 1, f1); fwrite(buf,
     * size, 1, f1); free(buf); } cleanup: fclose(f1); remove(the
     * literal); THE TAIL (@0x541d08 — even on the !blobFile path):
     * list = the empty QStringList (the vendor's QValueListPrivate
     * construction with the sentinel-data init — the vendor-QT patch
     * pattern); saveDataList(this, &list); saveDataToFile(listFile,
     * &list) (@0x464860 — the vlfile pair); m_bgFlag(+212) = 0
     * (@0x541db4); ~list (the machine's teardown walk = the QValueList
     * dtor — automatic). */
    if (blobFile) {
        FILE* f1 = fopen(blobFile, "wb");
        if (f1) {
            int* e = (int*)((char*)pic + 12);
            int* end = (int*)((char*)pic + 3212);
            while (e != end) {
                if (*e == 0)
                    break;                       /* the B-field NULL → cleanup */
                QString temp("/tmp/tmpimg.png");
                ((QImage*)((char*)e - 12))->save(temp, "");
                FILE* f2 = fopen("/tmp/tmpimg.png", "rb");
                if (!f2)
                    break;
                fseek(f2, 0, SEEK_END);
                long size = ftell(f2);
                fseek(f2, 0, SEEK_SET);
                unsigned char* buf = (unsigned char*)malloc(size);
                if (!buf)
                    break;
                fread(buf, size, 1, f2);
                fclose(f2);
                fwrite(&size, 4, 1, f1);         /* the size prefix */
                fwrite(buf, size, 1, f1);        /* the image bytes */
                free(buf);
                e = (int*)((char*)e + 16);
            }
            fclose(f1);
            remove("/tmp/tmpimg.png");
        }
    }
    /* THE TAIL @0x541d08 */
    QStringList list;
    saveDataList(list);
    saveDataToFile(listFile, list);
    m_bgFlag = 0;
}

void VLECanvasView::openFromFile(const QString& listFile, const char* blobFile)
{
    /* @0x535528 (1572 B — DECODED, 8fF REAL): { free_all_data()
     * (@0x535564); new_all_data() (@0x53557c); dianxian_lian1 = 0
     * (@0x5355c8); dianxian[jon*848+816] = 0 (the delay-slot store
     * @0x5355d0 — the stride jon*848); auto_make_dotxy() (@0x5355cc);
     * m_original.resize(0, 0) (@0x5355dc); list = the empty QStringList;
     * readDataFromFile(listFile, &list) (@0x46583C @0x535678);
     * readDataList(this, &list) (@0x529834 @0x535690). THE BLOB
     * (Ghidra + objdump, 2026-12-18 — the old reading kept one local
     * QImage and discarded it): only when blobFile != 0; f = fopen(blobFile,
     * "rb"); for each pic[] record (16 B, 200 of them) whose +12 field is
     * set, in order: pic[i]+0 = new QImage; fread the 4-B size; buf =
     * malloc(size) (stop on failure); fread the data; loadFromData(buf,
     * size, "PNG"); free(buf). Then fclose(f).
     * auto_make_dotxy() again (@0x5357d0); doing(this) (@0x5357e8);
     * m_bgFlag = 0 (@0x535804); first_do = 1 (@0x535808 — the global
     * @0x648354); redraw(this) (@0x53580c); ~list (automatic). The
     * fopen-NULL guard: the skeleton keeps one (the machine's check
     * untraced — unobservable). } */
    free_all_data();
    new_all_data();
    dianxian_lian1 = 0;
    dianxian[just_obj_no * 212 + 204] = 0;  /* +816 — the vendor's
                                             * jon×847 + jon = jon×848
                                             * BYTES (the 847+1 split
                                             * AGAIN!) → [base +
                                             * jon×848 + 816]. 8gAW FIX:
                                             * the ×4 was a unit error
                                             * (bytes-vs-ints) — it read
                                             * 4× past the record. */
    auto_make_dotxy();
    m_original.resize(0, 0);
    QStringList list;
    readDataFromFile(listFile, list);
    readDataList(list);
    if (blobFile) {
        FILE* f = fopen(blobFile, "rb");
        int size = 0;
        if (f) {
            for (int k = 0; k < 200; k++) {
                int* rec = pic + k * 4;          /* the 16-B pic record */
                if (rec[3] == 0)
                    break;
                QImage* img = new QImage;
                size = 0;
                rec[0] = (int)img;
                fread(&size, 4, 1, f);
                unsigned char* buf = (unsigned char*)malloc(size);
                if (!buf)
                    break;
                fread(buf, size, 1, f);
                ((QImage*)rec[0])->loadFromData(buf, size, "PNG");
                free(buf);
            }
            fclose(f);
        }
    }
    auto_make_dotxy();
    doing();
    m_bgFlag = 0;
    first_do = 1;
    redraw();
}

void VLECanvasView::readDataList(QStringList& list)
{
    /* 2026-12-18 STATUS: REAL (np1501 notes 16 §47/§48; the multiset
     * differs only in GOT reloads and two inlined no-op stubs). The round
     * comments below predate that; where they say BLOCKED or
     * conditional, the code and §47 are authoritative.
     *
     * @0x529834 (19644 B — THE LIST-ENTRY PARSER); **THE 8gAH
     * STRUCTURAL MAP** (rdl.txt, 4836 lines — the full decode is the
     * multi-round arc; the map below is the REAL round's blueprint):
     *
     * THE SHAPE: **NO file I/O** — it PARSES the QStringList that
     * readDataFromFile already filled (openFromFile's caller). The
     * 622 calls / 4836 lines = a long FLAT sequence of parse blocks
     * (the big-three slots uniformly distributed ~10-33 per 600 lines)
     * — one section per array.
     *
     * THE SLOT TABLE (the dispatcher IDs):
     * - [gp−20468] = 0x55A0E8 (.text) ×192 — **the list-entry accessor
     *   = QValueList<QString>::operator[](uint)** — **RESOLVED 8gAU: the
     *   vendor symbol _ZN10QValueListI7QStringEixEj @0x55A0E8 — NOT
     *   at() — Qt 2.3.10's at() returns a NodePtr!; operator[] DETACHES
     *   (the COW) + returns T& — the transcription uses list[i]**.
     * - [gp−31056] = stub #622 (**selector 336**) ×133 — **the
     *   string→int conversion** (a0 = QString, a1 = 0, a2 = **10** —
     *   the base; the blez-consumed result = the int — toInt(&ok?,10)-
     *   shaped; the exact C form = the REAL round's open question —
     *   atoi(entry)-shaped is the stand-in candidate).
     * - [gp−26524] = **f = QString::operator=** (the 8ft resolution)
     *   ×209.
     * - [gp−24332] = the SHARED-NULL SLOT; [gp−25000] = the FACTORY
     *   (1850); stub #288 = **1851** (the attach variant — the
     *   preamble's lazy-init); [gp−25424] = the DESTRUCTOR (1744) ×14
     *   (the epilogue's detach); [gp−32160] = operator delete (60) ×6.
     * - [gp−24144] = #242 (**2064**) ×30; [gp−28168] = #462 (**1058**)
     *   ×8; [gp−32096] = #681 (**76**) ×4; [gp−24688] = 0x5C2FF4 (.text)
     *   ×3; [gp−27092] = #402 (**1327**) ×2.
     * - **8gAJ's two** (the max-tracker chain): [gp−31772] = 0x644AC4
     *   — **THE MAX-TRACKER DESTINATION** (an externally-initialized
     *   int* slot — readDataList stores the [sp+104] max THERE at
     *   0x52DC78, at the function END; heavy cross-function use:
     *   0x524478 / 0x52E5D4+ / 0x532BA0+ / 0x547DC4+...); [gp−32312] =
     *   0x6448A8 — the tail's per-record call target (0x52DC44:
     *   [gp−32312](i), s1 += 312 = the two_obj stride; also 0x526874 /
     *   0x5334C4 / 0x547E18+...). **8gAL's one**: [gp−29056] =
     *   0x645560 — the 3_15vbiao per-record call (0x52B4B8:
     *   [gp−29056](record counter); **only 3 refs in the whole
     *   binary**: 0x52B4B8 / 0x54FD60 / 0x59175C — both other sites in
     *   the not-yet-decoded regions). **8gAM's one**: [gp−27912] =
     *   0x6459D8 — the 06_3abiao per-record call (0x52B90C; **3 refs**:
     *   0x52B90C / 0x550680 / 0x591814 — the 0x59175C/0x591814 sites
     *   are 46 words apart → the two callbacks are likely a PAIR in
     *   one function).
     * - The preamble's others: [gp−29444] (the 'V' SEARCH — the sb-86
     *   pattern), [gp−20748] (the mid/length), [gp−29944] (the FLOAT
     *   conversion — mov.s-consumed), [gp−29820] (the de−3200 caller),
     *   [gp−30920], [gp−29988] (a global).
     *
     * THE PREAMBLE (0x529878): the shared-null ATTACH (slot → factory
     * 1850 if null → [obj] += 1 — the protect-increment, the dianxian
     * pattern); at(0) → the local (sp+72) + #288(1851) + s0 = [v0+12];
     * the 'V' search ([gp−29444](local, sp+42 {sb 86 'V', sb 0}, −1, 1))
     * + the mid ([gp−20748]) + the FLOAT conversion ([gp−29944] →
     * mov.s $f20) + cvt.d.s + **c.lt.d vs de+3872 = 2.1** — **THE
     * VERSION BRANCH**: x <= 2.1 → 52cec (the main parse); x > 2.1 →
     * 529c8 ([gp−29820](de−3200) + [gp−24688](de+4172) — the alternate
     * path); then the shared-null DETACH (ref--; slot clear +
     * destructor 1744 if null — the repeatable dance ×14).
     *
     * THE COUNT: at(2) → #622(336, base 10) → **blez → 52e2bc** (the
     * DEFAULT-CONSTANT path: li s0,4/a1,4 → b 52a5ac — the tail's
     * constant blocks write the sentinels **−15/15/−21/−16/−17/20/12**
     * into the record fields (+4/+8/+36/+40/+68/+100/+104) — the
     * missing-entry fallbacks).
     *
     * THE SECTION MAP (the array order + the rdl.txt line ranges):
     *   two_obj 324-880 (record 0: name = at(3) → f(record+0);
     *     type = at(4)→+4; flag = at(5)→+8; +12 = at(6); +16 = at(7);
     *     ... — the s0 = base+36 NEGATIVE-offset stores; the record
     *     stride ×312 via the 39<<3 trick; s4 = the record counter,
     *     s3 = the entry cursor (+1 per field))
     *   → hdbzq 884 (8gAJ — the own-count section) → dianxian 1353-
     *   1553 (8gAK — the points section; the record loop 0x52ADB4-
     *   0x52B0A0) → 3_15vbiao 1566-1842 (8gAL — DECODED; the preamble
     *   @0x52B0A4 = ALSO the dianxian count<=0 target AND the loop
     *   fall-through) → 06_3abiao 1843-2119 (8gAM — DECODED: **THE
     *   CLONE** of 3_15vbiao; the preamble @0x52B4F8 = the 3_15vbiao
     *   count<=0 target) → ddszkg 2120-2370 (8gAN — DECODED; the
     *   preamble @0x52B94C = the 06_3abiao count<=0 target) → dcjdq
     *   2371-2650 (8gAO — DECODED; the preamble @0x52BD38 = the ddszkg
     *   count<=0 target) → **note/zhu_shi 2651-3170** (8gAP — FULLY
     *   DECODED: the structure-builder = THE NOTE PARSER; [gp−32236] =
     *   the zhu_shi_s base; the circular 12-B-node refcounted list at
     *   record+48; the preamble @0x52C1BC = the dcjdq count<=0 target)
     *   → heihezi 3171-3323 (8gAQ — DECODED: **7 entries/record** —
     *   6 ints (+0 FLAG, +4..+20) + QString (+24); the preamble
     *   @0x52C9B8 = the note count<=0 target; s1 = base+20, s4 =
     *   base+24; NO tracker, NO callback, NO doubles — the simplest
     *   section) → **SECTION 9 (THREE PHASES) 3324-4350** (8gAQ
     *   DISCOVERY — phase 1: [gp−27840] (594 refs — THE CENTRAL
     *   GLOBAL) count@+0 + the stride-68 do-while (**8gAR — DECODED**);
     *   phase 2: [gp−25260] **stride 384 = THE FUN_GRAPH CANDIDATE** +
     *   [gp−31260] the parallel ptr array + #462(4) + [gp−29568] +
     *   the inner loop (**8gAS — DECODED: the 21-entry header + the
     *   5×10 inner loop + the "true" byte flags + the 512−128 stride
     *   split**); phase 3 =
     *   **THE PIC SECTION + THE MARKER GATES + THE PROGRAM SECTION +
     *   THE VERSION CHECK (8gAR — DECODED: "[图片]"/"[程序]" GBK tags
     *   via #402; 1.0f vs the version float)** →
     *   the tail 4350 (two_obj again + the default-constant blocks).
     *
     * THE BLOCK PATTERN (every section): at(i) → f(local, entry) →
     * [#622 conversion → sw record+X] OR f(record+X, local) — the
     * name fields via f (the +0 QString), the int fields via the
     * conversion + sw.
     *
     * **THE SECTION 1 DETAIL (the two_obj — 8gAI's full re-derivation,
     * rdl.txt 324-880): 65 ENTRIES PER RECORD** (s3 = the entry
     * cursor; s2 = s3 at the record top (0x529D54) + 33 → the Inner-1
     * bound):
     * - name: at(+0) → f(record+0) — the +0 QString.
     * - **9 ints** at(+1..+9) → #622 → record+4 (type), +8 (flag),
     *   +12, +16, +20, +24, +28, +32, **+36** — via the s0 =
     *   base+36 NEGATIVE-offset stores (−32..0(s0)).
     * - **7 doubles** at(+10..+16) → **#242 (2064) = the string→
     *   DOUBLE conversion** ($f0:$f1) → record dbl@232/240/248/256/
     *   264/272/280 (the 7 physics doubles — s0+196..248) — **THE
     *   TYPE-6 ZERO-COPY SPECIAL** (0x52A21C): if the parsed dbl@272
     *   == 0.0 AND type == 6 → dbl@272/276 = dbl@232/236.
     * - **THE FLOAT CHECK** (0x52A264): the preamble's $f20 (c.le.s —
     *   SINGLE precision) vs **de+7128 = 2.0f**: if $f20 <= 2.0 AND
     *   type == 6 → **52DCf0**: if record dbl@232 == **de+3880 = 8.3**
     *   → dbl@232/236 = **de+3888 = 8.333333333333334 (25/3)** (the
     *   unit-conversion default).
     * - at(+17... the cursor arithmetic) → dbl@280 (#242).
     * - **Inner-1** (0x52A2FC): while s3 != s2 (the record-start+33
     *   bound): the int PAIRS at(s3,s3+1) → #622 → record+40..+100
     *   (8 iterations — the s1 = record+44 cursor, −4/0 + 8/iter).
     * - **Inner-2a** (0x52A3B8): 8 iterations (s6 = 8): the pairs →
     *   record+104..+164 (the s1 = record+108 cursor).
     * - **Inner-2b** (0x52A478): 8 iterations: the pairs →
     *   record+168..+228 (the s1 = record+172 cursor).
     * - **THE MAX TRACKER** (0x52A518): [sp+104] = max([sp+104],
     *   record+36) — the +36 (the THIRD endpoint id) max across the
     *   records (the later sections' consumer = the REAL round's
     *   open question).
     * - **THE TYPE SWITCH** (0x52A534): type < 96 (sltiu) → **THE
     *   JUMP TABLE @de+7824** (gp-relative, 96 entries): type 0/3 →
     *   0x52A598 (the no-op — the record-loop continuation); types
     *   1/2/4/5/6/7/... → the SENTINEL DEFAULT BLOCKS (0x52E2xx-
     *   0x52E4xx — the −15/15/−21/−16/−17/20/12/7/−18/16 constants
     *   written into the record fields — e.g. type 7 (0x52A56C):
     *   +36 = −18, +100 = 16, +104 = 7, +4 = −18, +8 = 7, +68 = 16,
     *   +72 = 7, +40 = 7). Type >= 96 → no block.
     * - THE LOOP: s4++ → bne s5(count),s4 → 0x529D50 (the record top);
     *   s0 += 312 (the delay). THE RECORD = 312 B; words 72..77
     *   (+288..+311 — write_answer's A/B/C terminals) NOT written here.
     * - THE COUNT <= 0 PATH (0x52E2BC): li s0,4/a1,4 → b 0x52A5AC —
     *   skips to the NEXT section's start with the entry cursor = 4
     *   (the REAL round's open question).
     *
     * **THE SECTION 2 DETAIL (the hdbzq — 8gAJ's full decode, rdl.txt
     * 884-1372): THE OWN-COUNT SECTION** (unlike section 1's fixed
     * at(2)): the preamble (0x52A5A4): s0 = s3+1 (s3 = section 1's
     * final cursor); count = at(s0) → #622 → **blez → 0x52AD50** (the
     * DIANXIAN preamble — count <= 0 skips the section ENTIRELY, the
     * records untouched); s3 = count. **THE REGISTER ROLES GET REUSED**
     * (section 2: s3 = count, s4 = record counter, s5 = record ptr,
     * s1 = entry cursor, s0 = entry+1 lookahead, s2 = record+156 store
     * cursor — the 0x52A608 init; s5/s2 += 224 per iteration via the
     * 0x52AD44/0x52AD4C delay-slot pair). **24 ENTRIES PER RECORD**
     * (s1 += 24; the record = 224 B):
     * - K=0: name → f(record+0).
     * - K=1..4: ints (#622) → +4/+8/+12/+16.
     * - K=5..11: **7 doubles** (#242) → +24/+32/+40/+48/+56/+64/+72 —
     *   **+20 IS A GAP** (never written).
     * - K=12..16: ints → +80/+84/+88/+92/+96.
     * - K=17..23: ints → +108/+112/+124/+128/+140/+144/+156 — the
     *   GAPS +100/+116/+132/+148 (4 B each); **+160..+223 NEVER
     *   WRITTEN** (the runtime-computed tail — deal_* territory; +108
     *   = the wire-deletion coupling field from 8gAF).
     * - **THE MAX TRACKER** (0x52AD20): [sp+104] = max([sp+104],
     *   record+92) — the K=15 field. **THE FULL LIFECYCLE (8gAJ)**:
     *   init 0x529D44 (before section 1) + 0x52E2C8 (the count<=0
     *   path); updates (the slt/beqz max pattern): two_obj +36
     *   0x52A518, hdbzq +92 0x52AD20, dianxian 0x52B078 (the parsed
     *   value ALSO stored [s3] = record+824 — ONLY when it's a new
     *   max — a conditional store, section-3's open question),
     *   0x52B4CC + 0x52B91C (record+124), 0x52BD08 (the value ALSO
     *   stored record+68), 0x52C18C; **THE CONSUMER = 0x52DC70 (THE
     *   TAIL): the tracker → [gp−31772] (the global int* — 0x52DC78:
     *   sw a1,0(v1)) = THE PUBLISH, then the *[sp+72] refcount--
     *   detach (0x52DC80-0x52Dcb0) — THE FUNCTION END.** The loop
     *   before the consumer (0x52DC34-0x52DC60): [gp−32312](i) per
     *   two_obj record (s1 += 312) — the per-record post-process.
     *
     * **THE SECTION-BOUNDARY FILLER (8gAJ)**: after each section's
     * record block (or right after the count when empty), ONE entry is
     * SKIPPED and the next section's count = at(skip+1) — PROVEN for
     * hdbzq→dianxian (0x52AD50: count_dx = at(s1+1), s1 = the first
     * unconsumed; the same in both the count<=0 and count>0 paths);
     * the two_obj→hdbzq transition (count = at(s3+1)) is consistent
     * IF section 1 ends with s3 = the first unconsumed (= the filler)
     * — the REAL round verifies. **THE FORMAT SO FAR**: [hdr][hdr]
     * [count1][rec1×N1 (65e)][filler][count2][rec2×N2 (24e)][filler]
     * [count3]...
     *
     * **THE SECTION 3 DETAIL (the dianxian — 8gAK's full decode,
     * rdl.txt 1353-1553 / 0x52AD50-0x52B0A0): THE POINTS SECTION** —
     * the preamble: count = at(s1+1) → #622 → **blez → 0x52B0A4** (the
     * 3_15vbiao preamble — count <= 0 skips the section); s4 = count,
     * s7 = base, s5 = 0 (record index), s3 = base+824 (the
     * negative-offset store cursor), s6 = base, s8 = 0. **THE RECORD
     * PTR = s7 + s8 + s5** with s8 += 847 / s5 += 1 per iteration (=
     * 848 — **THE STRIDE SPLIT ACROSS TWO COUNTERS** — a vendor
     * quirk, 0x52B094/0x52B098). Per record (**7 + 2×count entries**;
     * s1 advances 5 + 2×count + 2):
     * - name = at(s1) → f(record+0).
     * - at(s1+1..+3) → #622 → record+4/+8/+12 (via s3: −820/−816/
     *   −812 — +8/+12 = end1/end2, the wire endpoints; the map's +4
     *   sentinel is OVERWRITTEN by the parse — it comes from elsewhere).
     * - at(s1+4) → #622 → **record+816 = the POINT COUNT** — the
     *   blez DELAY SLOT stores it even when <= 0; <= 0 → skip the
     *   points loop (0x52AF2C → 0x52AFE8).
     * - **THE POINTS LOOP** (0x52AF40-0x52AFE4; s0 = record+20, s2 =
     *   the point index REUSED): x = at(s1) → #622 → **[s0−4]**;
     *   y = at(s1+1) → #622 → **[s0]** (the 0x52AFDC delay slot);
     *   s1 += 2; s0 += 8 (the 0x52AFE4 delay slot); **THE BOUND IS
     *   RE-READ FROM record+816 EVERY ITERATION** (0x52AFCC: lw
     *   v1,-8(s3); slt: continue while index < count) — **THE QUIRK:
     *   count > 100 → point 100's x overwrites +816 (the count ITSELF)
     *   and its y overwrites +820 (mode) — the bound then becomes the
     *   stored x value: a SELF-REFERENTIAL OVERFLOW** (the writer
     *   presumably keeps count <= 100; saveDataList verifies).
     * - THE TAIL: at(s1) → #622 → **record+820 (mode)** (−4(s3));
     *   at(s1+1) → #622 → **THE MAX TRACKER (0x52B078): if value >
     *   [sp+104]: record+824 = value (THE CONDITIONAL STORE — only on
     *   a new max; otherwise +824 keeps its old content) AND tracker =
     *   value** [WRONG — 2026-12-18: the store is in the beqz delay
     *   slot, so +824 is always written] — the 8gAJ chain's dianxian site. s1 += 2.
     * - **NEVER WRITTEN: +828..+847** (the index + the write_hls
     *   region — the 8gAC territory).
     *
     * **THE SECTION 4 DETAIL (the 3_15vbiao — 8gAL's full decode,
     * rdl.txt 1566-1842 / 0x52B0A4-0x52B4F4): THE FLAT SECTION** (no
     * inner loops) — the preamble: count = at(s1+1) → #622 → **blez →
     * 0x52B4F8** (the 06_3abiao preamble — count <= 0 skips the
     * section); s2 = count, s1 = [gp−28992] (the base @0x7EDAA8),
     * s3 = 0 (record counter), s4 = base+4, s5 = base. **THE PARALLEL
     * RECORD POINTERS: s1 AND s5 BOTH += 144 per iteration (0x52B4E8/
     * 0x52B4EC) — ALWAYS IN SYNC (s1 == s5) — a vendor quirk** (the
     * name store uses s5, the field stores use s1, the +4 store uses
     * s4 = record+4). **13 ENTRIES PER RECORD** (s0 += 13 at
     * 0x52B498; the record = 144 B):
     * - s0+0: name → f(s5 = record+0).
     * - s0+1: int → +4 ([s4]).  s0+2: int → +8.
     * - s0+3: **double** (#242) → +16/+20.  s0+4: **double** → +24/+28.
     * - s0+5: int → **+32 (the FLAG — rec[8], the array map's
     *   "flag rec[8]=+32" ✓)**.
     * - s0+6..+7: ints → +36/+40.
     * - s0+8..+11: ints → **+52/+64/+76/+120** — the GAPS +44..+51/
     *   +56..+63/+68..+75/**+80..+119** (the 40-byte gap — the deal_*
     *   runtime territory?); s0+12: int → **+124**.
     * - **NEVER WRITTEN: +12..+15, +128..+143**.
     * - **THE PER-RECORD CALL (0x52B4B8): [gp−29056](s3)** — 0x645560,
     *   an externally-initialized call target, **only 3 refs in the
     *   WHOLE binary** (0x52B4B8 here + 0x54FD60 + 0x59175C — both in
     *   the not-yet-decoded regions) — called with the RECORD COUNTER
     *   (a per-record index-registration callback? identity = open).
     * - **THE MAX TRACKER (0x52B4CC): [sp+104] = max([sp+104],
     *   record+124)** — the tracker-ONLY update (NO conditional record
     *   store — unlike the dianxian +824 site: the dianxian store was
     *   special to dianxian).
     * - THE LOOP: s3++ → bne s2(count),s3 → 0x52B104; s5/s1/s4 += 144.
     *
     * **THE SECTION 5 DETAIL (the 06_3abiao — 8gAM's full decode,
     * rdl.txt 1843-2119 / 0x52B4F8-0x52B948): THE CLONE OF SECTION 4**
     * — the NORMALIZED DIFF (addresses/bytes stripped) is EXACTLY 6
     * differences: (1) the preamble's entry-cursor register (s1 vs s0
     * — post-preamble BOTH use s0 = cursor / s1 = base); (2) the
     * blez target (0x52B4F8 vs 0x52B94C — the next section's
     * preamble); (3) the base slot ([gp−28992] @0x7EDAA8 vs [gp−22064]
     * @0x7F4B28); (4) **THE PER-RECORD CALL SLOT ([gp−29056] vs
     * [gp−27912] = 0x6459D8 — ALSO only 3 refs binary-wide: 0x52B90C /
     * 0x550680 / 0x591814 — the 0x591814 site is 46 words from
     * [gp−29056]'s 0x59175C site → the two callbacks are likely a
     * PAIR in one function)**; (5) the tracker-compare temp register
     * (a0 vs a1 — same semantics); (6) the loop back-edge target.
     * EVERYTHING ELSE IDENTICAL: the 13 entries/record, the +0 name
     * (f(s5)), +4/+8 ints, +16/+24 doubles, +32 FLAG, +36/+40/+52/
     * +64/+76/+120/+124 ints, the tracker-only update from +124, the
     * parallel s1/s5 += 144 pointers, s0 += 13. **THE REAL-ROUND
     * CONSEQUENCE: sections 4+5 = ONE loop body instantiated twice**
     * (different base + callback) — transcribe once, call twice (or
     * two copies). The ddszkg preamble @0x52B94C: the same shape
     * (count = at(s0+1) → blez → 0x52BD38; s0 += 2; s2 = count;
     * s1 = [gp−27692]; s3 = 0; s4 = base+4) BUT the ddszkg record =
     * 104 B (not 144) — the loop body differs (next round).
     *
     * **THE SECTION 6 DETAIL (the ddszkg — 8gAN's full decode,
     * rdl.txt 2120-2370 / 0x52B94C-0x52BD34): THE ALL-INT SECTION** —
     * the preamble: count = at(s0+1) → #622 → **blez → 0x52BD38** (the
     * dcjdq preamble — count <= 0 skips the section); s2 = count,
     * s1 = [gp−27692] (the base @0x776B88), s3 = 0, s4 = base+4,
     * s5 = base. **12 ENTRIES PER RECORD** (s0 += 12 at 0x52BCF0; the
     * record = 104 B) — **NO doubles (#242 absent) AND NO per-record
     * callback slot** (unlike sections 4/5):
     * - s0+0: name → f(s5 = record+0).
     * - s0+1..+7: ints → +4/+8/+12/+16/+20/+24/**+36** (the 8gAF
     *   wire-deletion coupling field ✓).
     * - s0+8..+10: ints → **+52/+56/+48 — THE OUT-OF-ORDER STORES**
     *   (the +48 store comes AFTER +52/+56 — a source-order quirk,
     *   0x52BC88/0x52BCD0/0x52BCC0).
     * - s0+11: int → **THE MAX TRACKER, VARIANT A (0x52BD08): if
     *   value > [sp+104]: record+68 = value (THE CONDITIONAL STORE)
     *   AND tracker = value** [WRONG — 2026-12-18: delay-slot store,
     *   always written; the same for dianxian +824 and dcjdq +92] — the SAME two-variant pattern:
     *   **VARIANT A (conditional record store + update): dianxian
     *   +824, ddszkg +68; VARIANT B (tracker-only): two_obj +36,
     *   hdbzq +92, 3_15vbiao/06_3abiao +124.**
     * - GAPS (never written): +28..+35, +40..+47, +60..+67,
     *   **+72..+103** (32 B — the runtime tail).
     * - THE LOOP: the parallel s1/s5 += 104 + s4 += 104 (the delay
     *   slot) — the same in-sync pair as sections 4/5; s3++ → bne
     *   s2(count),s3 → 0x52B9AC.
     * - THE BOUNDARY: the dcjdq preamble @0x52BD38 (the same shape:
     *   count = at(s0+1) → blez → 0x52C1BC; s1 = [gp−27356] @0x777FD8;
     *   the record = 136 B; its tracker site ≈ 0x52C18C).
     *
     * **THE SECTION 7 DETAIL (the dcjdq — 8gAO's full decode,
     * rdl.txt 2371-2650 / 0x52BD38-0x52C1B8): 14 ENTRIES PER RECORD**
     * (s0 += 14 at 0x52C174; the record = 136 B; the loop 0x52BD98-
     * 0x52C1B4, the parallel s1/s5/s4 += 136):
     * - s0+0: name → f(s5 = record+0).
     * - s0+1..+5: ints → +4/+8/+12/+16/+20.
     * - s0+6..+7: **2 doubles** (#242) → +24/+28, +32/+36.
     * - s0+8..+11: ints → +40/+52/+68/+80.
     * - s0+12: int → **+64 — THE OUT-OF-ORDER STORE (AFTER +80 — the
     *   SAME quirk as the ddszkg +48; 0x52C144)**.
     * - s0+13: int → **THE MAX TRACKER, VARIANT A (0x52C18C): if
     *   value > [sp+104]: record+92 = value (the conditional store,
     *   0x52C1A0) AND tracker = value**. The pattern now: **A
     *   (conditional store + update): dianxian +824, ddszkg +68,
     *   dcjdq +92; B (tracker-only): two_obj +36, hdbzq +92 (the same
     *   offset, a DIFFERENT variant!), 3_15vbiao/06_3abiao +124.**
     * - GAPS (never written): +44..+51, +56..+63, +72..+79,
     *   **+96..+135** (40 B — the runtime tail).
     *
     * **THE SECTION 7B DETAIL (the note/zhu_shi — 8gAP's FULL decode
     * of the 8gAO-discovered "mystery" region, rdl.txt 2651-3170 /
     * 0x52C1BC-0x52C9B4): THE IDENTITY = zhu_shi_s (@0x7661E8,
     * 100×56) — [gp−32236] = 0x6448F4 = THE NOTE_ARRAY BASE** (the
     * stride-56 computations at 0x52C410/0x52C578/0x52C700 are
     * DECISIVE — and the field map matches the runtime zhu_shi_s map
     * EXACTLY: flag +0, QStrings +20/+32/+40/+44, the refcounted
     * container +48; the .got slot is externally-initialized — the
     * runtime value not directly verified). **THE STRUCTURE BUILDER =
     * THE NOTE PARSER**: the count → **[sp+80]**; [sp+84] = idx;
     * [sp+92] = base+36 (the record+36 store cursor); count <= 0 →
     * 0x52C9B8 (the heihezi preamble). **THE OUTER LOOP** (0x52C21C-
     * 0x52C9B0: bne [sp+80], [sp+84]+1; **[sp+92] += 56 in the delay
     * slot** — the [sp+92] update mystery resolved): per note
     * (**6 + 7 + N entries**; the record = 56 B = base + idx×56):
     * - **6 entries (s8+0..s8+5)**: 5 ints → +0/+4/+8/+12/+16 (via
     *   [sp+92] = record+36: −36/−32/−28/−24/−20); s8+5 → **the +20
     *   QString**: the parsed int → the byte buffer (sp+41 = v0, sp+40
     *   = 0) → **[gp−21084](sp+44, sp+40)** (a QString-CONSTRUCTION
     *   helper — 0x647484, 6 refs binary-wide, ALL calls — the exact
     *   signature = open) → f(record+20, sp+44) → the local's
     *   refcount-- DETACH (the standard dance, 0x52C450-0x52C498).
     * - **7 entries (s1 = s8+6..s1+6)**: int → +24 ([sp+92]−12); int
     *   → +28 ([sp+92]−8); **QString → +32** (the record ptr
     *   RECOMPUTED: [sp+120]−[sp+116]+32+base = idx×56+32+base —
     *   0x52C578); int → +36 ([sp+92]+0); **QString → +40** (s2 =
     *   record+40, 0x52C624); **QString → +44** (s2+4); s1+6 → **the
     *   inner count N** → [sp+100] (blez → 0x52C998 skip; [sp+88] = i).
     * - **THE INNER LOOP (N iterations; s8 += 1/iter; [sp+108] =
     *   at(s8) = the node payload): THE CIRCULAR DOUBLY-LINKED LIST OF
     *   12-BYTE REFCOUNTED NODES AT record+48** — head = [record+48]
     *   (s7 = record+48, 0x52C700); head+0 = the refcount. **refcount
     *   < 2 (sltiu, 0x52C71C) → THE APPEND PATH (0x52C928): #462(12)
     *   = THE FACTORY (a0 = the size!) → the new node; #288/1851
     *   (node+8, payload) = THE ATTACH (refcount++); the links
     *   ([s1] = s2; [s2+4] = s1; ...). refcount >= 2 → **THE COW
     *   DEEP-COPY DETACH PATH (0x52C728-0x52C927)**: refcount--; the
     *   rebuild via #462(12) ×2 + the traverse-copy (#462 + #288 per
     *   old node — the s4/s1 + s6/s3 loop pairs); **THE SHARED-NULL
     *   TEMPLATE at [gp−24332] gets the protect-increment ([v1] += 1,
     *   [s0+8] = template)** — and when the template is NULL →
     *   **factory 1850 ([gp−25000]) LAZY-CREATES it** (the cold blocks
     *   0x52DDA0/0x52DDBC — the SAME mechanism as the preamble;
     *   0x52DD98 = the rejoin `b 0x52C928`).
     * - **THE NODE = 12 B: {link, link, refcounted-payload}** (the
     *   circular self-link [s0] = s0/[s0+4] = s0 on the template
     *   node; +8 = the payload slot — #288 attaches).
     * - **NEVER WRITTEN: +52** (the map's "byte +52" — the parser
     *   doesn't touch it; runtime/deal_* — open).
     * - **THE DEAL COUNTERPART**: deal_zhu_shi_s_data (comment-only,
     *   8gAG) — its "ref-counted container at +48" = THIS structure.
     * - THE SLOTS, FINAL: **#462 = the FACTORY (a0 = size)**;
     *   **#288/1851 = the ATTACH/refcount++**; [gp−21084] = the
     *   QString-construction helper; **[gp−32236] = the zhu_shi_s
     *   base**; [gp−24332] = the shared-null TEMPLATE slot (the
     *   factory-1850 lazy-init inside the section too).
     *
     * **THE SECTION 8 DETAIL (the heihezi — 8gAQ's full decode,
     * rdl.txt 3171-3323 / 0x52C9B8-0x52CC18): THE SIMPLEST SECTION** —
     * **7 ENTRIES PER RECORD** (the record = 28 B ✓ the map):
     * - the preamble: count = at(s8+1) → #622 → **blez → 0x52CC1C**
     *   (section 9 phase 1 — count <= 0 skips); s0 = s8+2; s2 = count;
     *   s3 = 0; **s1 = base+20** (the store cursor: −20..0 = +0..+20);
     *   **s4 = base+24** (the QString name cursor); s1/s4 += 28 per
     *   record (0x52CC10/0x52CC18 — the delay slot).
     * - at(s0+0..+5) → #622 → **+0 (the FLAG) / +4 / +8 / +12 / +16 /
     *   +20** (6 ints).
     * - at(s0+6) → **f(s4 = record+24) — the QString name**.
     * - s0 += 7 (0x52CBF4); the loop bne s2,s3 → 0x52CA18.
     * - **NO max-tracker update, NO callback, NO doubles** — and the
     *   **8gAE `heihezi[i*7]` scan stride CORROBORATES the 7-entries-
     *   per-record layout** (the deal-side scan matches).
     *
     * **SECTION 9 (THREE PHASES) — 8gAQ DISCOVERY (rdl.txt 3324-4350
     * / 0x52CC1C-0x52DA38+): THE MULTI-PHASE REGION** (the full decode
     * = round 8gAR — the most tangled part of readDataList):
     * - **PHASE 1 (0x52CC1C-0x52CEA4): [gp−27840] = 0x645A20 — 594
     *   refs BINARY-WIDE — THE CENTRAL GLOBAL OBJECT** (0x46BE9C/
     *   0x49E254/0x4A922C/0x4AC4BC+...). The preamble: count = at(s0+1)
     *   → #622 → **blez → 0x52CEA8**; **sw v0,0(s1) — THE COUNT IS
     *   STORED INTO [base+0]** (the object's own count field!); s7 =
     *   base+56, s2 = 0, s3 = base+12, s4 = base, s5 = base+44, s6 =
     *   base+68, s8 = s7. The loop (0x52CC90-0x52CEA4): **bnez v0 →
     *   0x52CC90** (a do-while — the condition register-computed, NOT
     *   the s2/s3 pattern); the tail: s2 += 1 + **s3/s6/s7/s8 += 68**
     *   (the STRIDE-68 records); the stores so far: +8/+12 ints
     *   (−4/0 from s3 = record+12) — the rest = 8gAR.
     * - **PHASE 2 (0x52CF10-0x52D944)**: count2 → **blez → 0x52D948**;
     *   s6 = count2; s7 = 0; **s3 = [gp−25260]+84** (0x646434 — the
     *   base; **s3 += 384 per outer iteration (0x52D93C) — THE 384
     *   STRIDE = THE FUN_GRAPH ARRAY CANDIDATE (9×384 @0x7FBBA8!)**);
     *   **s8 = [gp−31260] (+= 4 per iteration — A PARALLEL POINTER
     *   ARRAY — the fun_graph_map candidate!)**; the outer loop (bne
     *   s6,s7 → 0x52CF28): per iteration **[#462(4) — THE FACTORY,
     *   4-BYTE objects] → s0; [gp−29568] (0x645360) call; [s8] = s0
     *   (the pointer store)**; 4 doubles (s3−84..−56 = base+0..+31) +
     *   ints (base+32..+40, base+64..+84 — **+68 = the flag candidate
     *   (the anon fn's "flag +68")**); **THE INNER LOOP (0x52D604-
     *   0x52D904: bne v1,v0 → 0x52D604; s2 += 8/iter)** with stores at
     *   s0+88/+108/+168 (s0 REASSIGNED inside — the 4-B factory object
     *   can't hold +168 — 8gAR); **THE 4-WAY beqz TYPE-DISPATCH CHAIN**
     *   (0x52D24C/0x52D2A0/0x52D350/0x52D3F8 → the 0x52DF8C-0x52DFA4
     *   cold blocks — the type switch?); [gp−25260] ×5 uses.
     * - **PHASE 3 (~0x52D948+): THE PIC SECTION** (0x52D948 = the
     *   phase-2 blez target; s2 = sp+52 (0x52D95C); **the pic base
     *   [gp−21540] @0x52DA38**; the beqz s0/blez → 0x52DB2C cluster
     *   (0x52D9E0/0x52DA30) — the pic record = 16 B (QImage* +0, cx
     *   +4, cy +8, B-flag +12) — 8gAR).
     *
     * **THE PHASE 1 DETAIL (8gAR — FULL DECODE, 0x52CC1C-0x52CEA4):
     * THE STRIDE-68 DO-WHILE** — the preamble: count = at(s0+1) →
     * #622 → **blez → 0x52CEA8** (the count<=0 path — BELOW);
     * **sw v0,0(s1) — THE COUNT GOES INTO [base+0]** (the object's own
     * field); s2 = 0; s3 = base+12; s4 = base; s5 = base+44; s6 =
     * base+68; s7 = s8 = base+56. THE LOOP (0x52CC90-0x52CEA4):
     * **bnez v0 → 0x52CC90** where v0 = [s4] = [base+0] = the count
     * (RELOADED EVERY ITERATION, 0x52CE80) vs s2+1 (slt) — a do-while
     * over count; **7 ENTRIES PER ITERATION** (s0 += 7):
     * - s0+0/+1: ints → **+8/+12** ([s3−4]/[s3], s3 = record+12).
     * - s0+2..+6: **5 QStrings** → [s8] (+56), [s7+4] (+60), [s7+8]
     *   (+64), **[s6] (base+68+68i — THE ±4 AMBIGUITY: record_i+64 if
     *   the records start at base+4, or record_{i+1}+0 if at base+0 —
     *   the latter makes the LAST iteration write base+68×count (ONE
     *   PAST the count records) — the structure's identity ([gp−27840]
     *   = 594 refs) decides; OPEN)**, [s5] (+44/+40).
     * - The tail: s2 += 1 + s3/s5/s6/s7/s8 += 68 (0x52CE84-0x52CEA4).
     * - **THE COUNT<=0 PATH (0x52CEA8): [gp−30896](base+64, de−8060)**
     *   — a constant-init of base+64 ([gp−30896] = 0x644E30, **110
     *   refs** — a common utility; de−8060 = the bytes 30 00 00 00 'X
     *   1000' 00 00 — identity OPEN), then FALLS THROUGH to the phase
     *   2 count read (0x52CEC4) — the phases CHAIN on count<=0.
     *
     * **THE PIC SECTION + THE MARKER GATES (8gAR — FULL DECODE of the
     * GATE STRUCTURE, 0x52D948-0x52DB28 + 0x52DBCC-0x52DC20): THE
     * FILE FORMAT IS TAG-BASED!** The gates match the entry against
     * **GBK CHINESE MARKER STRINGS**:
     * - **GATE 1 (0x52D948)**: [gp−24688](sp+52, **de+4200**) — the
     *   QString-from-bytes constructor ([gp−24688] = 0x5C2FF4; de+4200
     *   = **"[图片]" = "[PICTURE]"** in GBK!); **#402/1327(entry,
     *   local)** — the MARKER MATCH; the local's refcount-- detach;
     *   **beqz result → GATE 2**.
     * - **GATE 1 HIT**: the count = at(s1+1) → #622 → **blez → GATE 2**;
     *   s2 = count; s1 += 2. **THE PIC LOOP (0x52DA44-0x52DB28)**:
     *   s3 = 0; s0 = pic base+12; per record (**3 ENTRIES**, s1 += 3):
     *   cx = at(s1) → +4 ([s0−8]); cy = at(s1+1) → +8 ([s0−4]);
     *   B-flag = at(s1+2) → +12 ([s0]); s0 += 16 (the 16-B record ✓);
     *   the loop EXIT FALLS THROUGH INTO GATE 2 (the sections CHAIN).
     * - **GATE 2 (0x52DB2C)**: the same shape with **de+4208 = "[程序]"
     *   = "[PROGRAM]"**; **bnez result → 0x52E010 = THE PROGRAM
     *   SECTION**; else FALL THROUGH to the version check.
     * - **THE VERSION CHECK (0x52DBCC)**: lwc1 $f0,−9736(de) =
     *   **de−9736 = 1.0f** (0x3F800000!); **c.lt.s $f0,$f20** (the
     *   preamble's VERSION FLOAT) — **if 1.0 < version**: at(s1) →
     *   #622 → **[[sp+176]+608] = the value** (the +608 field of the
     *   [sp+176] object — the newer-format extra); then → **THE TAIL
     *   (0x52DC24: s1 = [gp−29872]+8, s2 = 200 — the two_obj
     *   re-walk; [gp−29872] = 0x645230, 262 refs — a CENTRAL global)**.
     * - **THE PROGRAM SECTION (0x52E010 — FIRST LOOK)**: count = at(s1+1)
     *   → #622 → **blez → 0x52DBCC (the version check!)**; **s5 =
     *   [gp−29448]** (0x6453D8 — 20 refs — the program array base);
     *   **sw v0,0(s5) — THE COUNT → [base+0]** (the phase-1 pattern!);
     *   s3 = base+16; the stores so far: +4/+8 (−12/−8(s3)) — stride
     *   16 — **THE FULL DECODE = 8gAS**.
     * - **THE GBK CONSTANTS (8gAR)**: de+4172 = **"文件版本过高，请"**
     *   ("File version too high, please...") — **THE VERSION-BRANCH
     *   WARNING MESSAGE** (the 8gAH alternate path constructs it!);
     *   de+4200 = "[图片]"; de+4208 = "[程序]"; de−3200 = "it.node != n"
     *   (an assert-style string); de−9736 = 1.0f. **THE FILE FORMAT'S
     *   OPTIONAL SECTIONS ARE MARKED BY GBK CHINESE TAGS MATCHED VIA
     *   #402 — THE POSITIONAL SECTIONS (1-8) PRECEDE THEM.**
     *
     * **THE PHASE 2 DETAIL (8gAS — FULL DECODE, 0x52CF10-0x52D944):
     * THE FUN_GRAPH-CANDIDATE RECORDS** — the preamble: count2 = at(s0+1)
     * → #622 → **blez → 0x52D948** (the pic gate — the phases CHAIN);
     * s6 = count2; s7 = 0 (i); **s3 = [gp−25260]+84** (the store
     * cursor); **s8 = [gp−31260]** (0x644CC4 — 6 refs — THE PARALLEL
     * ARRAY). **THE OUTER LOOP** (0x52CF28-0x52D944; bne s6,s7 →
     * 0x52CF28; s7 += 1; s3 += 384; s8 += 4 — the delay slot):
     * - **[#462(4) → s0 — THE FACTORY, a 4-BYTE object; [gp−29568](s0)
     *   (0x645360 — 107 refs — the common object-init); [s8] = s0
     *   (the object → the parallel array)]** — per record.
     * - **THE 21-ENTRY HEADER** (the record = 384 B; s3 = record+84):
     *   2 doubles → +0/+8; **4 FLOATS (#242 + cvt.s.d — double→float
     *   conversions!)** → +16/+20/+24/+28; 3 ints → +32/+36/+40;
     *   **THE "true" BYTE FLAGS: K=9/10/12/14 → #681/76 ([gp−32096] —
     *   QString operator==, 80 refs) vs de−1508 = "true"** → **bytes
     *   +44/+45/+52/+60 = 1 on match, 0 on mismatch** (THE 4 beqz =
     *   THE 4 "true" CHECKS — NOT a type dispatch (the 8gAQ guess
     *   corrected); the mismatch cold blocks 0x52DF8C-0x52DFA8 do
     *   `sb zero` in the delay slots); QStrings → +48/+56; 6 ints →
     *   +64/+68/+72/+76/+80/+84 (+68 = an INT — the anon fn's "flag
     *   +68" = this int, not a byte).
     * - **THE INNER LOOP (5 iterations × 10 entries = 50 entries;
     *   k=0..4; the bound: [sp+96]++ vs li v0,5)** — per iteration:
     *   int → +88+4k; int → +108+4k; **QString → +128+4k (f(s5))**;
     *   **QString → +148+4k (f(s4))**; int → +168+4k; double →
     *   +192+8k; double → +232+8k; int → +272+4k; double → +296+8k;
     *   double → +336+8k — with **s0/s4/s5 += 4 + s2 += 8 per
     *   iteration** (0x52D8F8-0x52D908; s2's += 8 is the bne DELAY
     *   slot). **THE STRIDE SPLIT: s4 = s7<<7 (128i), s5 = s7<<9
     *   (512i) — 512−128 = 384 (0x52D2DC-0x52D2F0) — THE 847+1 QUIRK
     *   AGAIN (the stride across two shifted counters)!**
     * - **THE PER-RECORD CALLS: [gp−21472](i) (0x647300 — 3 refs) +
     *   [gp−28476](i) (0x6457A4 — 3 refs)** (0x52D90C-0x52D930) — the
     *   CALLBACK-PAIR family (3 refs each, like [gp−29056]/[gp−27912]).
     * - **THE GAPS (never written)**: +46..+51, +53..+55, +57..+59,
     *   +61..+63, +85..+87, +376..+383.
     * - **THE IDENTITY**: stride 384 + the inner-loop doubles at
     *   +192..+375 — **THE FUN_GRAPH ARRAY CANDIDATE (9×384 @0x7FBBA8)
     *   stands** — the full confirmation needs the 0x7FBBA8 runtime
     *   dump cross-check; [gp−31260] = the fun_graph_map candidate
     *   (the parallel 4-byte handles).
     *
     * **THE PROGRAM SECTION (8gAT — FULL DECODE, 0x52E010-0x52E22C):
     * THE "[程序]" TARGET** — reached from GATE 2's bnez; the preamble:
     * count = at(s1+1) → #622 → **blez → 0x52DBCC** (the version
     * check); **sw v0,0(s5) — THE COUNT → [[gp−29448]+0]** (0x6453D8 —
     * 20 refs — the program array base — the phase-1 pattern); s3 =
     * base+16; s4 = 0; s6 = 0. **THE OUTER LOOP** (0x52E074-0x52E228;
     * the bound: [s5] = [base+0] RELOADED, slt s4+1 < count; s4 += 1;
     * **s3 += 2016 + s6 += 504 — THE REDUNDANT PARALLEL COUNTERS
     * (504×4 = 2016 — ANOTHER STRIDE SPLIT!)**): per record (the
     * record = **2016 B**; 4 + N entries):
     * - 4 ints → **+4/+8/+12/+16** (via s3 = record+16: −12/−8/−4/0).
     * - **record+4 = N (the QSTRING COUNT) — the blez GATE** (N ≤ 0 →
     *   0x52E214 skip; the field RE-READ every inner iteration).
     * - **THE INNER LOOP (N iterations)**: **f(s0 = record+20+4k,
     *   at(s1)) — N QStrings → +20+4k** (s0 = base+4×s6+20 — the s6
     *   path; s1 += 1; s2 = the counter; slt s2 < N).
     * - THE EXIT: **b 0x52DBCC** (the version check — the program
     *   section CHAINS into it).
     *
     * **THE TAIL CONTINUATION + THE COLD BLOCKS (8gAT, 0x52DCB4-
     * 0x52DFA8)**:
     * - **0x52DCB4-0x52DCEC: THE [sp+68] DETACH** — the SAME
     *   refcount-- dance, jumping INTO the preamble's detach machinery
     *   (0x529B50/0x529B64) — the tail performs TWO detaches
     *   ([sp+72] @0x52DC84 + [sp+68] @0x52DCB4).
     * - **0x52DCF0-0x52DD94: THE TYPE-6 SPECIAL (0x52DCF0 = THE 8gAI
     *   "52DCf0" TARGET!)**: record dbl@232 ([s0+196], s0 = record+36)
     *   == **de+3880 = 8.3** → dbl@232/236 AND dbl@272/276 = **de+3888
     *   = 8.3333 (25/3)** → **b 0x52A294** (the section-1 continuation);
     *   0x52DD44: the SECOND check (de+3896/de+3900 pair) → the same
     *   stores → 0x52DEE4 path. **THE 8gAI FLOAT-CHECK SPECIAL, NOW
     *   FULLY PLACED.**
     * - 0x52DD98: the note-template rejoin (b 0x52C928 — 8gAP);
     *   0x52DDA0/0x52DDBC: the template factory-1850 paths (8gAP);
     *   0x52DDC0-0x52DF8C: the detach paths ([sp+48] etc. → operator
     *   delete → b 0x529C34); **0x52DF8C-0x52DFA8: THE "true" MISMATCH
     *   BLOCKS** (the 8gAS `sb zero` delay slots).
     *
     * **THE DEFAULT-CONSTANT BLOCKS (8gAT CATALOG, 0x52E244-0x52E3B4)**
     * — the two_obj TYPE-SWITCH sentinels (the 96-entry table @de+7824
     * targets): the sets **{−15,−6} / {13,−16,−9} / {−12,11} /
     * {−7,9,4} / {−12,12} / {−1,−15} / {−14,14} / {−20,−17,−15,15} /
     * {−1,−21} / {20,−16,−17,12} / {−24}...** written into the record
     * fields +4/+8/+36/+40/+68/+72/+100/+104 → **b 0x52A598** (the
     * record-loop continuation) / 0x52A5AC / 0x52A578 / 0x52E30C;
     * 0x52E2BC = THE COUNT<=0 PATH (li s0,4/a1,4 → b 52a5ac — 8gAH);
     * 0x52E234 = the [sp+48] detach. **THE FUNCTION'S RETURN runs
     * through the preamble's detach machinery (the last instruction =
     * 0x52E3B4: li v0,-24; b 0x52E30C).**
     *
     * **THE COMPLETE readDataList FLOW MAP (8gAT — ALL 21 BLOCKS,
     * address = flow order)**: ① preamble+detach+version (0x529834-
     * 0x529CEC) → ② two_obj 65e (0x529CEC-0x52A5AC + the type-switch
     * table) → ③ hdbzq 24e (0x52A5AC) → ④ dianxian 7+2N e (0x52AD50)
     * → ⑤ 3_15vbiao 13e + [gp−29056] (0x52B0A4) → ⑥ 06_3abiao CLONE +
     * [gp−27912] (0x52B4F8) → ⑦ ddszkg 12e (0x52B94C) → ⑧ dcjdq 14e
     * (0x52BD38) → ⑨ NOTE 6+7+N e + COW (0x52C1BC) → ⑩ heihezi 7e
     * (0x52C9B8) → ⑪ phase 1 stride-68 7e (0x52CC1C) → ⑫ phase 2
     * 21+50e fun_graph-candidate (0x52CEC4) → ⑬ pic "[图片]"-gated 3e
     * (0x52D948) → ⑭ gate 2 "[程序]" (0x52DB2C) → ⑮ version check 1.0f
     * (0x52DBCC) → ⑯ tail: two_obj re-walk [gp−32312] + consumer
     * tracker→[gp−31772] + 2 detaches (0x52DC24) → ⑰ cold: type-6
     * special + note template + detaches + "true" mismatch (0x52DCF0)
     * → ⑱ PROGRAM stride-2016 4+N e (0x52E010) → ⑲ detach (0x52E230)
     * → ⑳ default-constant blocks (0x52E244) → ㉑ the return via the
     * preamble detach (0x52E3B4). **READATAList IS NOW FULLY MAPPED —
     * THE REAL TRANSCRIPTION = THE NEXT ARC.**
     *
     * THE REAL PLAN: section-by-section (10 sections + the tail —
     * **ALL DECODED + THE COMPLETE 21-BLOCK FLOW MAP (8gAT) — THE REAL
     * TRANSCRIPTION = THE NEXT ARC**;
     * the note section is a STRUCTURE BUILDER (the COW circular list),
     * not a flat parse); the open questions: ~~the #622 C form~~
     * **RESOLVED 8gAU: #622 = QString::toInt(0,10), #242 =
     * QString::toDouble(0), [gp−29944] = QString::toFloat(0)** (the
     * exact argument-shape matches — qstring.h:457/462/463); the
     * at(0)/at(1) header semantics
     * (the 2.1 version branch), the count<=0 path's entry, the
     * 96-entry type table's full mapping, the boundary-filler
     * verification (section 1's final s3), the [gp−31772] target's
     * identity + consumers (the update_v/saveDataList arc), the
     * [gp−32312] tail-call identity, **[gp−32236]'s runtime value
     * (the zhu_shi_s stride is decisive — direct verification pending)
     * + the [gp−21084] QString-helper signature + the note +52
     * origin**, the dianxian +4 sentinel's
     * (0xff9696fa) origin (the parse OVERWRITES it — runtime/deal_*
     * or file value?), the points-count <= 100 guarantee (the
     * saveDataList verifies), **the fun_graph confirmation (the 0x7FBBA8
     * runtime-dump cross-check) + the #462(4) object's purpose + the
     * [gp−21472]/[gp−28476]/[gp−29568] identities**, phase 1's ±4
     * record-origin ambiguity + [gp−27840]'s object identity (594
     * refs), the program array's identity ([gp−29448]) + the program
     * loop's full map, the #402 marker-match semantics, the
     * [[sp+176]+608] store's target, the de−8060 constant's identity**.
     * The gate-inert status:
     * openFromFile calls it — the gate never reaches it (main fails
     * first — "decode bad"). */

    /* --- TRANSCRIPTION (8gAU — BEGINS): THE SLOT C FORMS RESOLVED by
     * the EXACT argument-shape matches: **#622 (str, 0, 10) =
     * QString::toInt(bool* ok=0, int base=10)** (qstring.h:457);
     * **#242 (str, 0) = QString::toDouble(bool* ok=0)** (qstring.h:462);
     * **[gp−29944] (→ mov.s $f20) = QString::toFloat(bool* ok=0)**
     * (qstring.h:463 — the preamble's FLOAT); **at(i) =
     * QValueList<QString>::operator[](uint)** (RESOLVED 8gAU: the
     * vendor symbol _ZN10QValueListI7QStringEixEj @0x55A0E8 — NOT
     * at() — Qt 2.3.10's at() returns a NodePtr!; operator[] DETACHES
     * (the COW) + returns T& — the transcription uses list[i]);
     * f = QString::operator=. ROUNDS 8gAU-B2 — **THE TRANSCRIPTION ARC
     * COMPLETE (as far as faithfully possible)**: the preamble's count
     * read + SECTIONS 1 (two_obj) + 2 (hdbzq) + 3 (dianxian) + 4+5
     * (3_15vbiao/06_3abiao — THE CLONE PAIR) + 6 (ddszkg) + 7 (dcjdq)
     * + the NOTE section (PARTIAL — the +20 QString helper + the +48
     * COW list BLOCKED) + 8 (heihezi) + PHASE 1 (CONSUMPTION-ONLY) +
     * PHASE 2 (the fun_graph fields REAL) REAL. **THE BLOCKED REGION
     * (documented below — NO faithful code possible)**: the version
     * branch + the section-1 type switch [both REAL since 2026-12-18] +
     * the per-record callbacks + the pic/program GATES (the #402 marker
     * semantics + the [gp−24688] GBK constructor — unresolved) + the
     * program fields (the [gp−29448] identity open) + the tail (the
     * external callbacks + the [gp−31772] publish + the shared-null
     * detaches) + the epilogue. 8gAW FIXED the openFromFile stride bug
     * (the ×4 unit error → dianxian[just_obj_no*212 + 204]). */

    /* 2026-12-18: the version gate, the scratch-string pattern, the
     * type-6 fix-ups and the section-1 type switch are now real (the
     * "[gp−29444]/[gp−20748]" slots were findRev/right/toFloat). */
    QString tmp;               /* the vendor's one scratch string: every
                                * entry goes list[i] → tmp → field */
    /* THE VERSION GATE (0x529834..): list[0] = "NOAH VLC V<x>"; the text
     * after the last 'V' is the version. A file newer than 2.1 → the
     * warning box and return (nothing parsed). */
    QString head = list[0];
    int len = head.length();
    int pos = head.findRev('V', -1, true);
    float ver = head.right(len - pos - 1).toFloat(0);
    if (ver > 2.1) {
        NK2MessageBox::warning(this, QString(""),
                               tr("\xce\xc4\xbc\xfe\xb0\xe6\xb1\xbe\xb9\xfd\xb8\xdf\xa3\xac\xc7\xeb\xc9\xfd\xbc\xb6\xb3\xcc\xd0\xf2"),  /* GBK "文件版本过高，请升级程序" */
                               QString::null, QString::null, QString::null);
        return;
    }
    tmp = list[2];
    int count = tmp.toInt(0, 10);
    int cur = 3;               /* the section-1 entry cursor (starts 3) */
    int maxTrack = 0;          /* [sp+104] — the max tracker (0x529D44
                                * init) — the SHARED slot (the section
                                * 1 +36 / section 2 +92 / ... sites) */
    if (count > 0) {
        /* SECTION 1 (two_obj, 0x529CEC-0x52A5AC): 65 entries/record. */
        for (int rec = 0; rec < count; rec++) {
            int* r = fact_two_obj + rec * 78;   /* the 312-B record */
            /* name: at(cur) → f(record+0) */
            tmp = list[cur];
            *(QString*)(void*)r = tmp;
            /* 9 ints: at(cur+1..+9) → +4..+36 (the s0 = base+36
             * negative-offset stores) */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);
            tmp = list[cur + 4];
            r[4] = tmp.toInt(0, 10);
            tmp = list[cur + 5];
            r[5] = tmp.toInt(0, 10);
            tmp = list[cur + 6];
            r[6] = tmp.toInt(0, 10);
            tmp = list[cur + 7];
            r[7] = tmp.toInt(0, 10);
            tmp = list[cur + 8];
            r[8] = tmp.toInt(0, 10);
            tmp = list[cur + 9];
            r[9] = tmp.toInt(0, 10);
            /* 7 doubles: at(cur+10..+16) → +232..+280 (toDouble(0));
             * the type-6 fix-ups run after the 6th, before the 7th */
            tmp = list[cur + 10];
            *(double*)((char*)r + 232) = tmp.toDouble(0);
            tmp = list[cur + 11];
            *(double*)((char*)r + 240) = tmp.toDouble(0);
            tmp = list[cur + 12];
            *(double*)((char*)r + 248) = tmp.toDouble(0);
            tmp = list[cur + 13];
            *(double*)((char*)r + 256) = tmp.toDouble(0);
            tmp = list[cur + 14];
            *(double*)((char*)r + 264) = tmp.toDouble(0);
            tmp = list[cur + 15];
            *(double*)((char*)r + 272) = tmp.toDouble(0);
            double& d0 = *(double*)((char*)r + 232);
            double& d5 = *(double*)((char*)r + 272);
            /* type 6 with dbl@272 == 0 → copy dbl@232 (0x52A21C) */
            if (d5 == 0.0 && r[1] == 6)
                d5 = d0;
            /* files from version <= 2.0: type 6's rounded values become
             * the exact thirds; dbl@272 always takes dbl@232 (0x52DCF0) */
            if (ver <= 2.0 && r[1] == 6) {
                if (d0 == 8.3)
                    d0 = 8.333333333333334;
                else if (d0 == 12.7)
                    d0 = 12.666666666666666;
                else if (d0 == 42.0)
                    d0 = 41.77894736842105;
                else if (d0 == 806.7)
                    d0 = 806.6666666666666;
                d5 = d0;
            }
            tmp = list[cur + 16];
            *(double*)((char*)r + 280) = tmp.toDouble(0);
            /* Inner-1 (0x52A2FC): 8 pairs at(cur+17..+32) → +40..+100
             * (the record-start+33 bound) */
            for (int k = 0; k < 8; k++) {
                tmp = list[cur + 17 + 2 * k];
                r[10 + 2 * k]     = tmp.toInt(0, 10);
                tmp = list[cur + 18 + 2 * k];
                r[10 + 2 * k + 1] = tmp.toInt(0, 10);
            }
            /* Inner-2a (0x52A3B8): 8 pairs at(cur+33..+48) → +104..+164 */
            for (int k = 0; k < 8; k++) {
                tmp = list[cur + 33 + 2 * k];
                r[26 + 2 * k]     = tmp.toInt(0, 10);
                tmp = list[cur + 34 + 2 * k];
                r[26 + 2 * k + 1] = tmp.toInt(0, 10);
            }
            /* Inner-2b (0x52A478): 8 pairs at(cur+49..+64) → +168..+228 */
            for (int k = 0; k < 8; k++) {
                tmp = list[cur + 49 + 2 * k];
                r[42 + 2 * k]     = tmp.toInt(0, 10);
                tmp = list[cur + 50 + 2 * k];
                r[42 + 2 * k + 1] = tmp.toInt(0, 10);
            }
            /* THE MAX TRACKER (0x52A518): [sp+104] = max(..., +36) */
            if (maxTrack < r[9])
                maxTrack = r[9];
            /* THE TYPE SWITCH (0x52A534; table @0x5D1E90): the pin
             * offsets of the end points (+40/+44, +72/+76, +104/+108,
             * +136/+140) per component type; 92 and 93..95 count into
             * this+576/+580. Other types keep the parsed values. */
            switch (r[1]) {
            case 7:
                r[18] = -18; r[34] = 16; r[35] = 7; r[10] = -18;
                r[11] = 7; r[26] = 16; r[27] = 7; r[19] = 7;
                break;
            case 1: case 8:
                r[18] = -15; r[34] = 14; r[35] = -1; r[10] = -15;
                r[11] = -1; r[26] = 14; r[27] = -1; r[19] = -1;
                break;
            case 2:
                r[10] = -15; r[11] = -6; r[26] = 13; r[27] = -16;
                r[18] = -12; r[34] = 11; r[35] = -9; r[19] = -9;
                break;
            case 4: case 5: case 53:
                r[18] = -8; r[34] = 8; r[35] = 14; r[10] = -8;
                r[11] = 14; r[26] = 8; r[27] = 14; r[19] = 14;
                break;
            case 6:
                r[10] = -7; r[26] = 9; r[27] = 4; r[18] = -12;
                r[34] = 12; r[11] = 4; r[19] = 0; r[35] = 0;
                break;
            case 13:
                r[18] = -14; r[34] = 14; r[10] = -14; r[11] = 0;
                r[26] = 14; r[27] = 0; r[19] = 0; r[35] = 0;
                break;
            case 14:
                r[11] = -7; r[27] = 8; r[26] = -20; r[19] = -15;
                r[34] = -17; r[35] = 15; r[10] = -20; r[18] = -17;
                break;
            case 21:
                r[18] = -21; r[34] = 20; r[35] = -1; r[10] = -21;
                r[11] = -1; r[26] = 20; r[27] = -1; r[19] = -1;
                break;
            case 22:
                r[18] = -16; r[19] = -17; r[34] = 12; r[35] = -15;
                r[10] = -16; r[11] = -17; r[26] = 12; r[27] = -15;
                break;
            case 23:
                r[18] = -24; r[34] = 24; r[10] = -24; r[11] = 0;
                r[26] = 24; r[27] = 0; r[19] = 0; r[35] = 0;
                break;
            case 24:
                r[11] = -12; r[27] = -19; r[34] = 17; r[26] = 15;
                r[18] = -17; r[35] = -14; r[10] = -17; r[19] = -14;
                /* dbl@240 / dbl@256 == 1.5 → dbl@240 = 2 × dbl@256 */
                if (*(double*)((char*)r + 240) / *(double*)((char*)r + 256) == 1.5)
                    *(double*)((char*)r + 240) = *(double*)((char*)r + 256) * 2;
                break;
            case 25:
                r[18] = -4; r[34] = 4; r[35] = -17; r[10] = -4;
                r[11] = -17; r[26] = 4; r[27] = -17; r[19] = -17;
                break;
            case 52:
                r[18] = -18; r[34] = 16; r[35] = 25; r[10] = -18;
                r[11] = 25; r[26] = 16; r[27] = 25; r[19] = 25;
                break;
            case 61:
                r[18] = -20; r[34] = 20; r[10] = -20; r[11] = 0;
                r[26] = 20; r[27] = 0; r[19] = 0; r[35] = 0;
                break;
            case 62:
                r[10] = -15; r[26] = 15; r[27] = -20; r[18] = -9;
                r[34] = 8; r[35] = -14; r[11] = -20; r[19] = -14;
                break;
            case 82:
                r[18] = -13; r[34] = 14; r[35] = -1; r[10] = -13;
                r[11] = -1; r[26] = 14; r[27] = -1; r[19] = -1;
                break;
            case 92:
                m_icoords576[0]++;
                break;
            case 93: case 94: case 95:
                m_icoords576[1]++;
                break;
            }
            cur += 65;
        }
    } else {
        /* THE COUNT <= 0 PATH (0x52E2BC): li s0,4 → b 0x52A5AC — the
         * hdbzq count = list[4] read DIRECTLY. The unified model
         * (8gAV BOUNDARY RESOLUTION): each section = [count][records×N]
         * [filler], the next count = at(filler+1) — here N = 0 → the
         * filler = 3 → cur = 3 (the vendor's li s0,4 ≡ count =
         * list[cur+1]). */
        cur = 3;
    }

    /* SECTION 2 (hdbzq, 0x52A5AC-0x52AD50): 24 entries per record (the
     * record = 224 B = 56 ints). The filler at list[cur] skipped;
     * count = list[cur+1]; count <= 0 → skip the section ENTIRELY (the
     * records untouched) → section 3 (the 8gAJ own-count shape). */
    tmp = list[cur + 1];
    int hdbzq_count = tmp.toInt(0, 10);
    cur += 2;
    if (hdbzq_count > 0) {
        for (int rec = 0; rec < hdbzq_count; rec++) {
            int* r = fact_hdbzq + rec * 56;   /* the 224-B record */
            tmp = list[cur];
            *(QString*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);   /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);   /* +8 */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);   /* +12 */
            tmp = list[cur + 4];
            r[4] = tmp.toInt(0, 10);   /* +16 */
            tmp = list[cur + 5];
            *(double*)((char*)r + 24) = tmp.toDouble(0);
            tmp = list[cur + 6];
            *(double*)((char*)r + 32) = tmp.toDouble(0);
            tmp = list[cur + 7];
            *(double*)((char*)r + 40) = tmp.toDouble(0);
            tmp = list[cur + 8];
            *(double*)((char*)r + 48) = tmp.toDouble(0);
            tmp = list[cur + 9];
            *(double*)((char*)r + 56) = tmp.toDouble(0);
            tmp = list[cur + 10];
            *(double*)((char*)r + 64) = tmp.toDouble(0);
            tmp = list[cur + 11];
            *(double*)((char*)r + 72) = tmp.toDouble(0);
            tmp = list[cur + 12];
            r[20] = tmp.toInt(0, 10);   /* +80 */
            tmp = list[cur + 13];
            r[21] = tmp.toInt(0, 10);   /* +84 */
            tmp = list[cur + 14];
            r[22] = tmp.toInt(0, 10);   /* +88 */
            tmp = list[cur + 15];
            r[23] = tmp.toInt(0, 10);   /* +92 */
            tmp = list[cur + 16];
            r[24] = tmp.toInt(0, 10);   /* +96 */
            tmp = list[cur + 17];
            r[27] = tmp.toInt(0, 10);      /* +108 (the 8gAF coupling) */
            tmp = list[cur + 18];
            r[28] = tmp.toInt(0, 10);      /* +112 */
            tmp = list[cur + 19];
            r[31] = tmp.toInt(0, 10);      /* +124 */
            tmp = list[cur + 20];
            r[32] = tmp.toInt(0, 10);      /* +128 */
            tmp = list[cur + 21];
            r[35] = tmp.toInt(0, 10);      /* +140 */
            tmp = list[cur + 22];
            r[36] = tmp.toInt(0, 10);      /* +144 */
            tmp = list[cur + 23];
            r[39] = tmp.toInt(0, 10);      /* +156 */
            /* THE MAX TRACKER (0x52AD20): [sp+104] = max(..., +92 = r[23]) */
            if (maxTrack < r[23])
                maxTrack = r[23];
            cur += 24;
        }
    }
    /* cur = the first unconsumed (the filler); section 3 (dianxian)'s
     * count = list[cur+1] — the filler pattern continues. */

    /* SECTION 3 (dianxian, 0x52AD50-0x52B0A4): 7 + 2×count entries per
     * record (the record = 848 B = 212 ints; the stride-212 pattern =
     * the established `dianxian + i * 212`). The filler at list[cur]
     * skipped; count = list[cur+1]; count <= 0 → skip the section →
     * section 4 (the 8gAK own-count shape). */
    tmp = list[cur + 1];
    int dianxian_count = tmp.toInt(0, 10);
    cur += 2;
    if (dianxian_count > 0) {
        for (int rec = 0; rec < dianxian_count; rec++) {
            int* r = dianxian + rec * 212;   /* the 848-B record */
            tmp = list[cur];
            *(QString*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);         /* +4 (the map's
                                                         * sentinel is
                                                         * OVERWRITTEN) */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);         /* +8 (end1) */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);         /* +12 (end2) */
            tmp = list[cur + 4];
            int pcount = tmp.toInt(0, 10);   /* +816 = the POINT
                                                         * COUNT */
            r[204] = pcount;                           /* the blez DELAY
                                                         * SLOT — stored
                                                         * even when <= 0 */
            cur += 5;
            /* THE POINTS LOOP (0x52AF40-0x52AFE4): x → +16+8k, y →
             * +20+8k; **THE BOUND IS RE-READ FROM record+816 (r[204])
             * EVERY ITERATION** — the self-referential overflow quirk
             * (count > 100 → point 100's x overwrites +816, its y
             * overwrites +820 → the bound becomes the stored x). */
            if (pcount > 0) {
                for (int k = 0; ; k++) {
                    int* px = (int*)((char*)r + 16 + 8 * k);
                    tmp = list[cur];
                    *px = tmp.toInt(0, 10);           /* x → [s0−4] */
                    tmp = list[cur + 1];
                    *(px + 1) = tmp.toInt(0, 10); /* y → [s0] */
                    cur += 2;
                    if (k + 1 >= r[204])                    /* the re-read bound */
                        break;
                }
            }
            /* THE TAIL: mode → +820; +824 = value, then the max
             * tracker (0x52B078). */
            tmp = list[cur];
            r[205] = tmp.toInt(0, 10);             /* +820 (mode) */
            tmp = list[cur + 1];
            r[206] = tmp.toInt(0, 10);   /* +824 — stored unconditionally (the
                                         * sw sits in the beqz delay slot) */
            if (maxTrack < r[206])
                maxTrack = r[206];
            cur += 2;
        }
    }
    /* cur = the first unconsumed (the filler); section 4 (3_15vbiao)'s
     * count = list[cur+1] — the filler pattern continues (the vendor:
     * 0x52B0A4 reads at(s1+1); the count<=0 path lands here too with
     * s1 = the count entry + 1 — consistent). */

    /* SECTION 4 (3_15vbiao, 0x52B0A4-0x52B4F8): 13 entries per record
     * (the record = 144 B = 36 ints). The filler at list[cur] skipped;
     * count = list[cur+1]; count <= 0 → skip → section 5. */
    tmp = list[cur + 1];
    int vbiao3_count = tmp.toInt(0, 10);
    cur += 2;
    if (vbiao3_count > 0) {
        for (int rec = 0; rec < vbiao3_count; rec++) {
            int* r = fact_3_15vbiao + rec * 36;   /* the 144-B record */
            tmp = list[cur];
            *(QString*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);         /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);         /* +8 */
            tmp = list[cur + 3];
            *(double*)((char*)r + 16) = tmp.toDouble(0);  /* +16/+20 */
            tmp = list[cur + 4];
            *(double*)((char*)r + 24) = tmp.toDouble(0);  /* +24/+28 */
            tmp = list[cur + 5];
            r[8] = tmp.toInt(0, 10);         /* +32 (the FLAG — rec[8]) */
            tmp = list[cur + 6];
            r[9] = tmp.toInt(0, 10);         /* +36 */
            tmp = list[cur + 7];
            r[10] = tmp.toInt(0, 10);        /* +40 */
            tmp = list[cur + 8];
            r[13] = tmp.toInt(0, 10);        /* +52 */
            tmp = list[cur + 9];
            r[16] = tmp.toInt(0, 10);        /* +64 */
            tmp = list[cur + 10];
            r[19] = tmp.toInt(0, 10);       /* +76 */
            tmp = list[cur + 11];
            r[30] = tmp.toInt(0, 10);       /* +120 */
            tmp = list[cur + 12];
            r[31] = tmp.toInt(0, 10);       /* +124 */
            initPuTongFuTeBiaoJieXianZhu(rec);
            /* THE MAX TRACKER (0x52B4CC): the TRACKER-ONLY update from
             * record+124 (NO conditional store — the dianxian/ddszkg
             * variant-A pattern is NOT here). */
            if (maxTrack < r[31])
                maxTrack = r[31];
            cur += 13;
        }
    }
    /* cur = the first unconsumed (the filler); section 5's count =
     * list[cur+1]. */

    /* SECTION 5 (06_3abiao, 0x52B4F8-0x52B94C): **THE CLONE OF SECTION
     * 4** (the 8gAM normalized diff = EXACTLY 6 differences — the base
     * + the callback slot + the cursor register + the branch targets;
     * the tracker temp semantically identical). 13 entries/record, the
     * SAME offsets — the ONLY differences: the base + the callback. */
    tmp = list[cur + 1];
    int vbiao06_count = tmp.toInt(0, 10);
    cur += 2;
    if (vbiao06_count > 0) {
        for (int rec = 0; rec < vbiao06_count; rec++) {
            int* r = fact_06_3abiao + rec * 36;   /* the 144-B record */
            tmp = list[cur];
            *(QString*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);         /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);         /* +8 */
            tmp = list[cur + 3];
            *(double*)((char*)r + 16) = tmp.toDouble(0);  /* +16/+20 */
            tmp = list[cur + 4];
            *(double*)((char*)r + 24) = tmp.toDouble(0);  /* +24/+28 */
            tmp = list[cur + 5];
            r[8] = tmp.toInt(0, 10);         /* +32 (the FLAG — rec[8]) */
            tmp = list[cur + 6];
            r[9] = tmp.toInt(0, 10);         /* +36 */
            tmp = list[cur + 7];
            r[10] = tmp.toInt(0, 10);        /* +40 */
            tmp = list[cur + 8];
            r[13] = tmp.toInt(0, 10);        /* +52 */
            tmp = list[cur + 9];
            r[16] = tmp.toInt(0, 10);        /* +64 */
            tmp = list[cur + 10];
            r[19] = tmp.toInt(0, 10);       /* +76 */
            tmp = list[cur + 11];
            r[30] = tmp.toInt(0, 10);       /* +120 */
            tmp = list[cur + 12];
            r[31] = tmp.toInt(0, 10);       /* +124 */
            initPuTongAnPeiBiaoJieXianZhu(rec);
            /* THE MAX TRACKER (0x52B91C): the tracker-only update from
             * record+124. */
            if (maxTrack < r[31])
                maxTrack = r[31];
            cur += 13;
        }
    }
    /* cur = the first unconsumed (the filler); section 6 (ddszkg)'s
     * count = list[cur+1] — the filler pattern continues. */

    /* SECTION 6 (ddszkg, 0x52B94C-0x52BD38): 12 entries per record
     * (the record = 104 B = 26 ints) — THE ALL-INT SECTION (no
     * doubles, no callback). The filler at list[cur] skipped; count =
     * list[cur+1]; count <= 0 → skip → section 7. */
    tmp = list[cur + 1];
    int ddszkg_count = tmp.toInt(0, 10);
    cur += 2;
    if (ddszkg_count > 0) {
        for (int rec = 0; rec < ddszkg_count; rec++) {
            int* r = fact_ddszkg + rec * 26;   /* the 104-B record */
            tmp = list[cur];
            *(QString*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);         /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);         /* +8 */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);         /* +12 */
            tmp = list[cur + 4];
            r[4] = tmp.toInt(0, 10);         /* +16 */
            tmp = list[cur + 5];
            r[5] = tmp.toInt(0, 10);         /* +20 */
            tmp = list[cur + 6];
            r[6] = tmp.toInt(0, 10);         /* +24 */
            tmp = list[cur + 7];
            r[9] = tmp.toInt(0, 10);         /* +36 (the 8gAF
                                                         * wire-deletion coupling) */
            tmp = list[cur + 8];
            r[13] = tmp.toInt(0, 10);        /* +52 */
            tmp = list[cur + 9];
            r[14] = tmp.toInt(0, 10);        /* +56 */
            tmp = list[cur + 10];
            r[12] = tmp.toInt(0, 10);       /* +48 — THE
                                                         * OUT-OF-ORDER STORE
                                                         * (AFTER +52/+56 —
                                                         * the source-order
                                                         * quirk) */
            /* +68 = value, then the max tracker (0x52BD08). */
            tmp = list[cur + 11];
            r[17] = tmp.toInt(0, 10);   /* +68 — stored unconditionally (the
                                         * sw sits in the beqz delay slot) */
            if (maxTrack < r[17])
                maxTrack = r[17];
            cur += 12;
        }
    }
    /* cur = the first unconsumed (the filler); section 7 (dcjdq)'s
     * count = list[cur+1] — the filler pattern continues. */

    /* SECTION 7 (dcjdq, 0x52BD38-0x52C1B8): 14 entries per record
     * (the record = 136 B = 34 ints). The filler at list[cur] skipped;
     * count = list[cur+1]; count <= 0 → skip → the NOTE section. */
    tmp = list[cur + 1];
    int dcjdq_count = tmp.toInt(0, 10);
    cur += 2;
    if (dcjdq_count > 0) {
        for (int rec = 0; rec < dcjdq_count; rec++) {
            int* r = fact_dcjdq + rec * 34;   /* the 136-B record */
            tmp = list[cur];
            *(QString*)(void*)r = tmp;           /* name */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);         /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);         /* +8 */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);         /* +12 */
            tmp = list[cur + 4];
            r[4] = tmp.toInt(0, 10);         /* +16 */
            tmp = list[cur + 5];
            r[5] = tmp.toInt(0, 10);         /* +20 */
            tmp = list[cur + 6];
            *(double*)((char*)r + 24) = tmp.toDouble(0);  /* +24/+28 */
            tmp = list[cur + 7];
            *(double*)((char*)r + 32) = tmp.toDouble(0);  /* +32/+36 */
            tmp = list[cur + 8];
            r[10] = tmp.toInt(0, 10);        /* +40 */
            tmp = list[cur + 9];
            r[13] = tmp.toInt(0, 10);        /* +52 */
            tmp = list[cur + 10];
            r[17] = tmp.toInt(0, 10);       /* +68 */
            tmp = list[cur + 11];
            r[20] = tmp.toInt(0, 10);       /* +80 */
            tmp = list[cur + 12];
            r[16] = tmp.toInt(0, 10);       /* +64 — THE
                                                         * OUT-OF-ORDER STORE
                                                         * (AFTER +80 — the
                                                         * same quirk as the
                                                         * ddszkg +48) */
            /* +92 = value, then the max tracker (0x52C18C). */
            tmp = list[cur + 13];
            r[23] = tmp.toInt(0, 10);   /* +92 — stored unconditionally (the
                                         * sw sits in the beqz delay slot) */
            if (maxTrack < r[23])
                maxTrack = r[23];
            cur += 14;
        }
    }
    /* cur = the first unconsumed (the filler); the NOTE section's
     * count = list[cur+1]. */

    /* THE NOTE SECTION (0x52C1BC-0x52C9B4): 6 + 7 + N entries per note
     * (the note = 56 B = 14 ints). The filler at list[cur] skipped;
     * count = list[cur+1]; count <= 0 → skip → heihezi.
     * REAL (2026-12-18): +20 = QString(QChar) ([gp−21084] is
     * QString::QString(QChar)), +48 = a QStringList (the "COW
     * 12-byte-node list" was QValueList's inlined detach/append). The deal_zhu_shi_s_data counterpart (8gAG
     * comment-only) = THIS structure. */
    tmp = list[cur + 1];
    int note_count = tmp.toInt(0, 10);
    cur += 2;
    if (note_count > 0) {
        for (int idx = 0; idx < note_count; idx++) {
            int* r = zhu_shi_s + idx * 14;   /* the 56-B note */
            /* 6 entries: 5 ints → +0..+16 (+20 QString BLOCKED) */
            tmp = list[cur];
            r[0] = tmp.toInt(0, 10);       /* +0 (the flag) */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);   /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);   /* +8 */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);   /* +12 */
            tmp = list[cur + 4];
            r[4] = tmp.toInt(0, 10);   /* +16 */
            /* +20 = a one-character string: list[cur+5] is the
             * character code (QChar(uchar): row 0) */
            tmp = list[cur + 5];
            *(QString*)(void*)((char*)r + 20) =
                QString(QChar((uchar)tmp.toInt(0, 10)));
            cur += 6;
            /* 7 entries: 2 ints → +24/+28; QString → +32; int → +36;
             * QString → +40; QString → +44; the inner count N */
            tmp = list[cur];
            r[6] = tmp.toInt(0, 10);       /* +24 */
            tmp = list[cur + 1];
            r[7] = tmp.toInt(0, 10);   /* +28 */
            tmp = list[cur + 2];
            *(QString*)(void*)((char*)r + 32) = tmp;  /* +32 */
            tmp = list[cur + 3];
            r[9] = tmp.toInt(0, 10);   /* +36 */
            tmp = list[cur + 4];
            *(QString*)(void*)((char*)r + 40) = tmp;  /* +40 */
            tmp = list[cur + 5];
            *(QString*)(void*)((char*)r + 44) = tmp;  /* +44 */
            tmp = list[cur + 6];
            int n_inner = tmp.toInt(0, 10);   /* the inner N */
            cur += 7;
            /* THE INNER LOOP: N lines appended to the QStringList at
             * +48 (straight from list[], no tmp; Qt's inline append
             * detaches twice) */
            for (int j = 0; j < n_inner; j++) {
                ((QStringList*)(void*)((char*)r + 48))->append(list[cur]);
                cur++;
            }
            /* +52 NEVER WRITTEN (the map's "byte +52" — open). */
        }
    }
    /* cur = the first unconsumed (the filler); heihezi's count =
     * list[cur+1]. */

    /* SECTION 8 (heihezi, 0x52C9B8-0x52CC18): THE SIMPLEST SECTION —
     * 7 entries per record (the record = 28 B = 7 ints): 6 ints → +0
     * (the flag)..+20 + the QString → +24. The 8gAE heihezi[i*7] scan
     * stride CORROBORATES. NO tracker, NO callback, NO doubles. */
    tmp = list[cur + 1];
    int heihezi_count = tmp.toInt(0, 10);
    cur += 2;
    if (heihezi_count > 0) {
        for (int rec = 0; rec < heihezi_count; rec++) {
            int* r = heihezi + rec * 7;   /* the 28-B record */
            tmp = list[cur];
            r[0] = tmp.toInt(0, 10);       /* +0 (the flag) */
            tmp = list[cur + 1];
            r[1] = tmp.toInt(0, 10);   /* +4 */
            tmp = list[cur + 2];
            r[2] = tmp.toInt(0, 10);   /* +8 */
            tmp = list[cur + 3];
            r[3] = tmp.toInt(0, 10);   /* +12 */
            tmp = list[cur + 4];
            r[4] = tmp.toInt(0, 10);   /* +16 */
            tmp = list[cur + 5];
            r[5] = tmp.toInt(0, 10);   /* +20 */
            tmp = list[cur + 6];
            *(QString*)(void*)((char*)r + 24) = tmp;  /* +24 name */
            cur += 7;
        }
    }
    /* cur = the first unconsumed (the filler); phase 1's count =
     * list[cur+1]. */

    /* PHASE 1 (0x52CC1C-0x52CEA8): CONSUMPTION-ONLY — the field writes
     * are BLOCKED: [gp−27840] (0x645A20 — 594 refs — THE CENTRAL
     * GLOBAL OBJECT) identity open (the stride-68 records — no matching
     * array in the reconstruction; the ±4 record-origin ambiguity).
     * The vendor also runs [gp−30896](base+64, de−8060) on the count<=0
     * path (the constant-init — BLOCKED). 7 entries/iteration × count1
     * (the preamble s0 += 2 — re-verified 8gB1: `addiu s0,s0,2`, NOT
     * s8 — + 7/iter; the unified model holds: count = list[cur+1],
     * cur += 2, consume 7×count). */
    /* THE PROGRAM VARIABLES (0x52CC68): count → myallbl.num (the loop
     * re-reads it); 7 entries per variable. Afterwards, unconditionally,
     * variable 0 (the time variable "t") gets the value "0". */
    tmp = list[cur + 1];
    myallbl.num = tmp.toInt(0, 10);
    cur += 2;
    for (int i = 0; i < myallbl.num; i++) {
        tmp = list[cur];
        myallbl.b[i].i4 = tmp.toInt(0, 10);
        tmp = list[cur + 1];
        myallbl.b[i].i8 = tmp.toInt(0, 10);
        tmp = list[cur + 2];
        myallbl.b[i].name = tmp;
        tmp = list[cur + 3];
        myallbl.b[i].text = tmp;
        tmp = list[cur + 4];
        myallbl.b[i].value = tmp;
        tmp = list[cur + 5];
        myallbl.b[i].s64 = tmp;
        tmp = list[cur + 6];
        myallbl.b[i].s40 = tmp;
        cur += 7;
    }
    myallbl.b[0].value = "0";

    /* PHASE 2 (0x52CEC4-0x52D944): THE FUN_GRAPH-CANDIDATE RECORDS —
     * 71 entries/record (the 21-entry header + the 5×10 inner); the
     * record = 384 B = 96 ints → **fun_graph[960] (10×384) — the
     * stride-384 target**. The preamble: count2 = list[cur+1];
     * count2 <= 0 → skip → the pic gate. THE REGISTRATION (#462(4) +
     * [gp−29568](s0) + [s8] = s0 — the parallel array [gp−31260]) and
     * THE PER-RECORD CALLBACKS ([gp−21472](rec) + [gp−28476](rec)) =
     * BLOCKED (external). */
    tmp = list[cur + 1];
    int phase2_count = tmp.toInt(0, 10);
    cur += 2;
    if (phase2_count > 0) {
        for (int rec = 0; rec < phase2_count; rec++) {
            int* r = fun_graph + rec * 96;   /* the 384-B record */
            fun_graph_map[rec] = (int)new QImage;   /* 0x52CF1C */
            /* --- THE 21-ENTRY HEADER --- */
            tmp = list[cur];
            *(double*)((char*)r + 0) = tmp.toDouble(0);       /* +0/+4 */
            tmp = list[cur + 1];
            *(double*)((char*)r + 8) = tmp.toDouble(0);   /* +8/+12 */
            /* the 4 FLOATs (#242 toDouble + cvt.s.d — double→float): */
            tmp = list[cur + 2];
            *(float*)((char*)r + 16) = (float)tmp.toDouble(0);
            tmp = list[cur + 3];
            *(float*)((char*)r + 20) = (float)tmp.toDouble(0);
            tmp = list[cur + 4];
            *(float*)((char*)r + 24) = (float)tmp.toDouble(0);
            tmp = list[cur + 5];
            *(float*)((char*)r + 28) = (float)tmp.toDouble(0);
            tmp = list[cur + 6];
            r[8] = tmp.toInt(0, 10);    /* +32 */
            tmp = list[cur + 7];
            r[9] = tmp.toInt(0, 10);    /* +36 */
            tmp = list[cur + 8];
            r[10] = tmp.toInt(0, 10);   /* +40 */
            /* THE "true" BYTE FLAGS (#681/76 = QString operator== vs
             * de−1508 = "true"): 1 on match, 0 on mismatch (the cold
             * blocks' `sb zero`): */
            tmp = list[cur + 9];
            ((char*)r)[44] = (tmp == "true") ? 1 : 0;
            tmp = list[cur + 10];
            ((char*)r)[45] = (tmp == "true") ? 1 : 0;
            tmp = list[cur + 11];
            *(QString*)(void*)((char*)r + 48) = tmp;  /* +48 */
            tmp = list[cur + 12];
            ((char*)r)[52] = (tmp == "true") ? 1 : 0;
            tmp = list[cur + 13];
            *(QString*)(void*)((char*)r + 56) = tmp;  /* +56 */
            tmp = list[cur + 14];
            ((char*)r)[60] = (tmp == "true") ? 1 : 0;
            tmp = list[cur + 15];
            r[16] = tmp.toInt(0, 10);  /* +64 */
            tmp = list[cur + 16];
            r[17] = tmp.toInt(0, 10);  /* +68 (an INT — the
                                                     * anon fn's "flag +68") */
            tmp = list[cur + 17];
            r[18] = tmp.toInt(0, 10);  /* +72 */
            tmp = list[cur + 18];
            r[19] = tmp.toInt(0, 10);  /* +76 */
            tmp = list[cur + 19];
            r[20] = tmp.toInt(0, 10);  /* +80 */
            tmp = list[cur + 20];
            r[21] = tmp.toInt(0, 10);  /* +84 */
            cur += 21;
            /* --- THE INNER LOOP (5 iterations × 10 entries; the bound:
             * the counter vs 5 — the s0/s4/s5 += 4 + s2 += 8 stride
             * split (512−128 = 384) = the record arithmetic) --- */
            for (int k = 0; k < 5; k++) {
                tmp = list[cur];
                r[22 + k] = tmp.toInt(0, 10);          /* +88+4k */
                tmp = list[cur + 1];
                r[27 + k] = tmp.toInt(0, 10);      /* +108+4k */
                tmp = list[cur + 2];
                *(QString*)(void*)((char*)r + 128 + 4 * k) = tmp;   /* +128+4k */
                tmp = list[cur + 3];
                *(QString*)(void*)((char*)r + 148 + 4 * k) = tmp;   /* +148+4k */
                tmp = list[cur + 4];
                r[42 + k] = tmp.toInt(0, 10);      /* +168+4k */
                tmp = list[cur + 5];
                *(double*)((char*)r + 192 + 8 * k) = tmp.toDouble(0);  /* +192+8k */
                tmp = list[cur + 6];
                *(double*)((char*)r + 232 + 8 * k) = tmp.toDouble(0);  /* +232+8k */
                tmp = list[cur + 7];
                r[68 + k] = tmp.toInt(0, 10);      /* +272+4k */
                tmp = list[cur + 8];
                *(double*)((char*)r + 296 + 8 * k) = tmp.toDouble(0);  /* +296+8k */
                tmp = list[cur + 9];
                *(double*)((char*)r + 336 + 8 * k) = tmp.toDouble(0);  /* +336+8k */
                cur += 10;
            }
            make_fun_graph_bitmap(rec);
            prepar_fun_graph(rec);
        }
    }
    /* cur = the first unconsumed (the filler); THE PIC GATE entry =
     * list[cur] (the gate reads at(s1) DIRECTLY — not a filler skip). */

    /* THE PICTURE SECTION (0x52D948): only when the entry at cur is
     * tr("[图片]") (compared straight off list[]); 3 ints per picture
     * → pic[i] +4/+8/+12. */
    if (list[cur] == tr("[\xcd\xbc\xc6\xac]")) {     /* GBK "[图片]" */
        tmp = list[cur + 1];
        int n = tmp.toInt(0, 10);
        cur += 2;
        for (int i = 0; i < n; i++) {
            tmp = list[cur];
            pic[i * 4 + 1] = tmp.toInt(0, 10);
            tmp = list[cur + 1];
            pic[i * 4 + 2] = tmp.toInt(0, 10);
            tmp = list[cur + 2];
            pic[i * 4 + 3] = tmp.toInt(0, 10);
            cur += 3;
        }
    }
    /* THE PROGRAM SECTION (0x52DB2C): only when the entry is
     * tr("[程序]"); count → myallcx.num; per program 4 ints (the first =
     * its line count n) then n lines. Both loop bounds are re-read from
     * memory. */
    if (list[cur] == tr("[\xb3\xcc\xd0\xf2]")) {     /* GBK "[程序]" */
        tmp = list[cur + 1];
        myallcx.num = tmp.toInt(0, 10);
        cur += 2;
        for (int i = 0; i < myallcx.num; i++) {
            tmp = list[cur];
            myallcx.c[i].n = tmp.toInt(0, 10);
            tmp = list[cur + 1];
            myallcx.c[i].i4 = tmp.toInt(0, 10);
            tmp = list[cur + 2];
            myallcx.c[i].i8 = tmp.toInt(0, 10);
            tmp = list[cur + 3];
            myallcx.c[i].i12 = tmp.toInt(0, 10);
            cur += 4;
            for (int j = 0; j < myallcx.c[i].n; j++) {
                tmp = list[cur];
                cur++;
                myallcx.c[i].line[j] = tmp;
            }
        }
    }
    /* files newer than 1.0 end with the background colour (read
     * straight off list[], no tmp) */
    if (ver > 1.0)
        m_bgColor = list[cur].toInt(0, 10);
    for (int i = 0; i < 200; i++) {
        if (fact_two_obj[i * 78 + 2] == 0)
            break;
        make_fact_two_obj_pic(i);
    }
    jie_dot_no = maxTrack;

}

void VLECanvasView::saveDataList(QStringList& list)
{
    /* @0x535b4c (48964 B / 12244 instrs — THE LARGEST METHOD IN THE
     * BINARY) — STUB; **THE 8gB3 STRUCTURAL MAP** (sdl.txt — the
     * writer-side counterpart of readDataList; the REAL is the
     * section-by-section arc):
     *
     * **THE FORMAT BREAKTHROUGH (8gB3): THE SECTIONS ARE MARKER-BASED
     * — the GBK CHINESE MARKER TABLE @de+4844..de+5096**:
     *   de+4844 = "NOAH VLC V%1" — **THE VERSION HEADER FORMAT**
     *     (entry0 = the formatted version string — [gp−31820] ×3 —
     *     the arg/format fn with the 2.1 double (de+3872) + 0/103/−1);
     *   de+4860 = "[两端元件]" (two-terminal component) = TWO_OBJ;
     *   de+4872 = "[滑动变阻器]" (sliding rheostat) = HDBZQ;
     *   de+4888 = "[电线]" (wire) = DIANXIAN;
     *   de+4896 = "[3~15v伏特表]" (3~15V voltmeter) = 3_15VBIAD;
     *   de+4912 = "[0.6~3A安培表]" (0.6~3A ammeter) = 06_3ABIAO;
     *   de+4928 = "[单刀双掷开关]" (SPDT switch) = DDSZKG;
     *   de+4944 = "[电磁继电器]" (electromagnetic relay) = DCJDQ;
     *   de+4960 = "[多行注释]" (multi-line comment) = NOTE;
     *   de+4972 = "[黑盒子]" (black box) = HEIHEZI;
     *   de+4984 = "[变量]" (VARIABLE) = **PHASE 1** ([gp−27840] = the
     *     variable/central-global structure!);
     *   de+4992 = "[曲线]" (CURVE) = **PHASE 2 — THE FUN_GRAPH IDENTITY
     *     CONFIRMED** (fun_graph = 曲线 = the curve/function graph);
     *   de+4200 = "[图片]" (picture) = PIC; de+4208 = "[程序]"
     *     (program) = PROGRAM — **THE READER'S GATE MARKERS, WRITTEN
     *     BY THE WRITER**;
     *   de+5000 = "false" (+ "true" @de−1508 — **THE PHASE-2 FLAG
     *     STRINGS, ×4 in sdl**); de+5008 = "over"; de+5016/5048 = the
     *     UI messages (实验室中的电阻丝/滑动变阻器已经用完了。 =
     *     "The wire/rheostat in the lab is used up."); de+5084 =
     *     可变电阻; de+5096 = 实验.
     *
     * **THE SECTION LAYOUT: [marker][count][records...]** — the
     * reader's "filler" = **THE SECTION MARKER**! 13 sections in the
     * reader-flow order (the addr order = the flow order): two_obj
     * (line 155) → hdbzq (1238) → dianxian (2950) → 3_15vbiao (3401)
     * → 06_3abiao (4444) → ddszkg (5394) → dcjdq (6160) → note (7226)
     * → heihezi (7852) → phase 1 (8523) → phase 2 (8797) → pic (10025)
     * → program (10606). **THE HEADER: entry0 = the version string
     * ("NOAH VLC V%1".format(2.1)), entry1 = the two_obj marker
     * "[两端元件]", entry2 = the two_obj count** — matching the
     * reader's at(0)/at(1)/at(2)!
     *
     * **THE WRITER PRIMITIVES (the slot table)**:
     * - [gp−30264] = 0x6450A8 (×130) — **the int→string converter
     *   (setNum-shaped: (buf, value, base=10))**.
     * - [gp−25492] = 0x64634C (×208 — sdl-ONLY) — **THE LIST-WRITE
     *   (append-shaped)** — the 3-arg shape (scratch, &list, string)
     *   — the exact ABI open (an out-of-line QValueList::append w/ a
     *   hidden return ptr, or a VLE helper).
     * - [gp−24688] = 0x5C2FF4 (×15) — the QString-from-GBK-bytes
     *   constructor (the markers).
     * - [gp−26524] = f = QString::operator= (×183).
     * - [gp−24332]/[gp−25424] (×376/×373) — **THE SHARED-NULL/DESTRUCTOR
     *   COW-DETACH STORM** — the writer walks the refcounted containers
     *   (the note COW lists, the dianxian points...) detaching each.
     * - [gp−22260] = 0x646FEC (×30 sdl / ×142 total) — a number/format
     *   →string utility (variadic — the float-pair + format-code shape
     *   outside sdl; open).
     * - [gp−31820] = 0x644A94 (×3) — the format fn (the version string).
     * - [gp−29820] (×9) — open (the reader's version-branch caller).
     *
     * **THE PROLOGUE**: the list COW detach (s2 = [a1] = the list
     * private; [s2] ref != 1 → detach @0x539C18; the QValueList node
     * walk + the circular empty reset @0x535C30) + the shared-null
     * attach (lazy factory 1850 + the protect-increment).
     *
     * **THE TWO_OBJ SECTION PATTERN (the example — 0x535DB4)**: the
     * count = **the terminated scan** (the first record with [record+8]
     * == 0 → its index = the count, max 200 — the deal_* convention) →
     * [gp−30264](buf, count, 10) → f copy → the refcount detach →
     * [gp−25492] write. **THE PER-RECORD SERIALIZATION follows the
     * same shape per field** (the reader's mirror).
     *
     * **THE TWO_OBJ SECTION DETAIL (8gB4 — 0x535E88-0x536E1C): THE
     * WRITER IS A FAITHFUL MIRROR OF READER §1** — the record loop:
     * s4 = the counter; **s6 = record+280 (+= 312 — the fields via the
     * NEGATIVE offsets −276..0)**; **THE STRIDE SPLIT AGAIN (s7 = 8i +
     * s8 = 32i − s4 = 39i, ×8 = 312 — the 39<<3 trick, the reader's
     * mirror)**; blez count → 0x536E1C (skip). Per record:
     * - **name**: f([sp+1652], record+0) → [gp−25492] write.
     * - **9 ints** (+4..+36 — UNROLLED, [gp−30264](buf, field, 10) ×9).
     * - **7 doubles** (+232..+280 — the lwc1 $f0/$f1 pairs at −48..0(s6)
     *   → **[gp−22260] ×7 — THE DOUBLE→STRING CONVERTER (the float-pair
     *   mfc1 a2/a3 + the format code — the ×142 utility)**).
     * - **THE 48 INNER INTS (+40..+228) IN 3 SUB-LOOPS** (Inner-1/2a/2b
     *   mirrors): each **s1 += 8 per iteration (the PAIRS)** — 8
     *   iterations × 2 ints (4(s1) + 0(s1) — the [gp−30264] ×6 sub-loop
     *   sites) — the reader's pair structure mirrored.
     * - **WORDS 72..77 (+288..+311) SKIPPED** (the reader doesn't write
     *   them either — the write_answer terminals — BOTH skip ✓).
     * - **THE PER-FIELD PATTERN**: convert ([gp−30264] int / [gp−22260]
     *   double) → f into the [sp+1652] temp → the temp's refcount
     *   detach → [gp−25492](scratch, &list, temp) write. **THE EXACT
     *   SUB-LOOP OFFSET ORDER = the REAL round's detail.**
     *
     * **THE HDBZQ SECTION DETAIL (8gB5 — 0x536EA0-0x5388DC): THE
     * WRITER MIRRORS READER §2** — the count scan: **THE TERMINATED
     * FIELD = record+12** (DIFFERENT from two_obj's +8! — s2 = the
     * first [record+12]==0 index, max 50) → the count write (the same
     * pattern). **THE RECORD LOOP**: s3 = record+156 (the reader's
     * anchor), += 224; s1 += 1; beq s2,s1 → exit; **THE STRIDE SPLIT
     * FOR THE NAME (s1<<8 − s1<<5 = 224i — the 256−32 split, yet
     * another variant!)**. Per record = **THE READER'S 24 ENTRIES**:
     * name + **16 ints** (+4..+16, +80..+96, +108..+156 — the
     * [gp−30264] ×16 + count) + **7 doubles** (+24..+72 — the lwc1
     * $f0/$f1 pairs at −132..−84(s3) → **[gp−22260] ×7**).
     * **THE DOUBLE→STRING CONVERTER RESOLVED (8gB5): [gp−22260] =
     * the FORMAT-BASED number→string (sprintf-shaped: (out, double via
     * mfc1 a2/a3, stack: format code + precision))** — the hdbzq doubles
     * use **format 103 ('g') + precision 6** (the external sites use
     * 102 ('f')) — **THE PRECISION-6 FORMAT = A ROUND-TRIP LOSSY
     * CONVERTER (the reader's toDouble parses what the writer's %g
     * formats — the vendor's faithful behavior)**. THE LOOP CONTROL
     * FLOW is non-contiguous (the body spans a wide address range) —
     * the REAL round's detail.
     *
     * **THE REMAINING-SECTIONS SURVEY (8gB6 — ALL 13 SECTIONS: THE
     * WRITER MIRRORS THE READER EVERYWHERE)** — the per-section
     * (max / stride / terminated field / field set):
     * - two_obj: 200 / 312 / **+8** / name+9 ints+7 doubles+48 inner ✓
     *   (8gB4); hdbzq: 50 / 224 / **+12** / name+16 ints+7 doubles ✓
     *   (8gB5); dianxian: 500 / 848 / **+820 (the MODE!)** / name+3
     *   ints+count+mode+tracker + **THE POINTS SUB-LOOP** (the variable
     *   2N ints);
     * - 3_15vbiao: 200 / 144 / name+10 ints+2 doubles ✓; 06_3abiao:
     *   200 / 144 / **THE CLONE** ✓; ddszkg: 50 / 104 / name+11 ints ✓;
     *   dcjdq: 50 / 136 / name+11 ints+2 doubles ✓;
     * - note: 100 / 56 / **THE COW LIST HANDLING** (the shared-null
     *   detach storm — the +20 QString helper + the +48 COW list —
     *   complex, REAL-round); heihezi: 100 / 28 / name+6 ints ✓;
     * - phase 1: short ([gp−27840] ×3); **phase 2: MAX 10 — THE
     *   FUN_GRAPH = 10×384 CONFIRMED** / 384 / **+68 (the terminated
     *   field)** / name+2 doubles+4 floats+3 ints+4 "true" bytes+2
     *   QStrings+6 ints + the 5×10 inner (lwc1 ×16, [gp−22260] ×10);
     * - pic: 200 / 16 / name+3 ints (cx/cy/B) ✓; program: / 2016 /
     *   4 ints + N QStrings (the sub-loop).
     * **THE STRIDES ALL CONFIRM** (312/224/848/144/144/104/136/56/28/
     * 384/16/2016). **THE WRITER = THE READER'S EXACT MIRROR** (the
     * same fields, the same order, the terminated-scan counts) — THE
     * REAL TRANSCRIPTION = THE READER'S MIRROR (section-by-section).
     *
     * THE REAL PLAN: section-by-section (13 sections — the writer's
     * mirror of the reader). **THE PRIMITIVES RESOLVED (8gB7)**:
     * [gp−30264] = QString::number(int)/setNum(int,10); [gp−22260] =
     * **QString::number(double, 'g', 6)** (qstring.h:477 — the DEFAULTS
     * ARE 'g'/6 — THE EXACT MATCH for format 103/precision 6); [gp−25492]
     * = list.append (the ABI open — behaviourally the append); [gp−24688]
     * = the QString-from-GBK-bytes (the markers — SKIPPED FILLER for the
     * reader, so the encoding is round-trip-irrelevant); [gp−31820] =
     * the version formatter ("NOAH VLC V%1" + 2.1 = de+3872). */

    /* --- HEADER (REAL — 8gB7) --- */
    /* entry0: the version "NOAH VLC V%1".format(2.1) — the reader's
     * REVERSE 'V' search finds the V in "V2.1" → the float 2.1. */
    {
        QString ver;
        ver.sprintf("NOAH VLC V%g", 2.1);   /* %g → "2.1" */
        list.append(ver);
    }
    /* entry1: the two_obj marker "[两端元件]" (GBK de+4860) — the
     * reader SKIPS it (filler) — round-trip-equivalent regardless of
     * the encoding (the vendor writes the GBK bytes; the UTF-8 source
     * literal is the documented approximation). */
    list.append(QString("[\xc1\xbd\xb6\xcb\xd4\xaa\xbc\xfe]"));  /* GBK "[两端元件]" */
    /* entry2: the two_obj count = THE TERMINATED SCAN (the first
     * [record+8] == 0 → its index, max 200 — 8gB4; +8 = word 2). */
    int count = 0;
    while (count < 200 && fact_two_obj[count * 78 + 2] != 0)
        count++;
    list.append(QString::number(count));
    /* THE two_obj RECORDS (the reader §1 MIRROR — 8gB4): name + 9 ints
     * (+4..+36) + 7 doubles (+232..+280 — %g/6) + 48 inner ints
     * (+40..+228 = r[10..57], the reader's Inner-1/2a/2b contiguous).
     * WORDS 72..77 (+288..+311) SKIPPED (both sides). */
    for (int rec = 0; rec < count; rec++) {
        int* r = fact_two_obj + rec * 78;
        list.append(*(QString*)(void*)r);                    /* name */
        for (int k = 1; k <= 9; k++)
            list.append(QString::number(r[k]));              /* 9 ints */
        for (int k = 0; k < 7; k++)
            list.append(QString::number(                     /* 7 doubles */
                *(double*)((char*)r + 232 + 8 * k)));
        for (int k = 10; k <= 57; k++)
            list.append(QString::number(r[k]));              /* 48 inner */
    }

    /* THE hdbzq SECTION (the reader §2 MIRROR — 8gB5/8gB6): marker +
     * the terminated-scan count (record+12 == 0, max 50) + the records
     * (name + 4 ints +4..+16 + 7 doubles +24..+72 + 5 ints +80..+96 +
     * 7 ints +108..+156 — the +20/+100/+116/+132/+148 GAPS skipped). */
    list.append(QString("[\xbb\xac\xb6\xaf\xb1\xe4\xd7\xe8\xc6\xf7]"));  /* GBK "[滑动变阻器]" */
    {
        int n = 0;
        while (n < 50 && fact_hdbzq[n * 56 + 3] != 0)
            n++;
        list.append(QString::number(n));
        for (int rec = 0; rec < n; rec++) {
            int* r = fact_hdbzq + rec * 56;
            list.append(*(QString*)(void*)r);
            list.append(QString::number(r[1]));
            list.append(QString::number(r[2]));
            list.append(QString::number(r[3]));
            list.append(QString::number(r[4]));
            for (int k = 0; k < 7; k++)
                list.append(QString::number(
                    *(double*)((char*)r + 24 + 8 * k)));
            list.append(QString::number(r[20]));
            list.append(QString::number(r[21]));
            list.append(QString::number(r[22]));
            list.append(QString::number(r[23]));
            list.append(QString::number(r[24]));
            list.append(QString::number(r[27]));
            list.append(QString::number(r[28]));
            list.append(QString::number(r[31]));
            list.append(QString::number(r[32]));
            list.append(QString::number(r[35]));
            list.append(QString::number(r[36]));
            list.append(QString::number(r[39]));
        }
    }

    /* THE dianxian SECTION (the reader §3 MIRROR — 8gAK/8gB6): marker +
     * the terminated-scan count (record+820 = the MODE == 0, max 500) +
     * the records (name + 3 ints +4/+8/+12 + the point count +816 +
     * THE POINTS (N pairs x,y → +16..+815) + the mode +820 + the
     * tracker +824). The writer writes the STORED N (the reader's
     * self-referential overflow quirk is the reader's). */
    list.append(QString("[\xb5\xe7\xcf\xdf]"));  /* GBK "[电线]" */
    {
        int n = 0;
        while (n < 500 && dianxian[n * 212 + 205] != 0)
            n++;
        list.append(QString::number(n));
        for (int rec = 0; rec < n; rec++) {
            int* r = dianxian + rec * 212;
            list.append(*(QString*)(void*)r);
            list.append(QString::number(r[1]));
            list.append(QString::number(r[2]));
            list.append(QString::number(r[3]));
            int pc = r[204];
            list.append(QString::number(pc));
            for (int p = 0; p < pc; p++) {
                list.append(QString::number(r[4 + 2 * p]));
                list.append(QString::number(r[5 + 2 * p]));
            }
            list.append(QString::number(r[205]));
            list.append(QString::number(r[206]));
        }
    }

    /* THE 3_15vbiao + 06_3abiao SECTIONS (the reader §4/§5 MIRROR —
     * THE CLONE PAIR): marker + the terminated-scan count (record+32 =
     * the FLAG field == 0, max 200) + the records (name + 2 ints +4/+8
     * + 2 doubles +16/+24 + the FLAG +32 + 7 ints +36/+40/+52/+64/+76/
     * +120/+124). */
    {
        const char* mk = "[3~15v\xb7\xfc\xcc\xd8\xb1\xed]";  /* GBK "[3~15v伏特表]" */
        list.append(QString(mk));
        int n = 0;
        while (n < 200 && fact_3_15vbiao[n * 36 + 8] != 0)
            n++;
        list.append(QString::number(n));
        for (int rec = 0; rec < n; rec++) {
            int* r = fact_3_15vbiao + rec * 36;
            list.append(*(QString*)(void*)r);
            list.append(QString::number(r[1]));
            list.append(QString::number(r[2]));
            list.append(QString::number(
                *(double*)((char*)r + 16)));
            list.append(QString::number(
                *(double*)((char*)r + 24)));
            list.append(QString::number(r[8]));
            list.append(QString::number(r[9]));
            list.append(QString::number(r[10]));
            list.append(QString::number(r[13]));
            list.append(QString::number(r[16]));
            list.append(QString::number(r[19]));
            list.append(QString::number(r[30]));
            list.append(QString::number(r[31]));
        }
    }
    {
        list.append(QString("[0.6~3A\xb0\xb2\xc5\xe0\xb1\xed]"));  /* GBK "[0.6~3A安培表]" */
        int n = 0;
        while (n < 200 && fact_06_3abiao[n * 36 + 8] != 0)
            n++;
        list.append(QString::number(n));
        for (int rec = 0; rec < n; rec++) {
            int* r = fact_06_3abiao + rec * 36;
            list.append(*(QString*)(void*)r);
            list.append(QString::number(r[1]));
            list.append(QString::number(r[2]));
            list.append(QString::number(
                *(double*)((char*)r + 16)));
            list.append(QString::number(
                *(double*)((char*)r + 24)));
            list.append(QString::number(r[8]));
            list.append(QString::number(r[9]));
            list.append(QString::number(r[10]));
            list.append(QString::number(r[13]));
            list.append(QString::number(r[16]));
            list.append(QString::number(r[19]));
            list.append(QString::number(r[30]));
            list.append(QString::number(r[31]));
        }
    }

    /* THE DDSZKG SECTION (the reader §6 MIRROR): marker + the
     * terminated-scan count (record+12 == 0, max 50) + the records
     * (name + 6 ints +4..+24 + the +36 + the OUT-OF-ORDER +52/+56/+48
     * + the +68 tracker field). */
    list.append(QString("[\xb5\xa5\xb5\xb6\xcb\xab\xd6\xc0\xbf\xaa\xb9\xd8]"));  /* GBK "[单刀双掷开关]" */
    {
        int n = 0;
        while (n < 50 && fact_ddszkg[n * 26 + 3] != 0)
            n++;
        list.append(QString::number(n));
        for (int rec = 0; rec < n; rec++) {
            int* r = fact_ddszkg + rec * 26;
            list.append(*(QString*)(void*)r);
            list.append(QString::number(r[1]));
            list.append(QString::number(r[2]));
            list.append(QString::number(r[3]));
            list.append(QString::number(r[4]));
            list.append(QString::number(r[5]));
            list.append(QString::number(r[6]));
            list.append(QString::number(r[9]));
            list.append(QString::number(r[13]));
            list.append(QString::number(r[14]));
            list.append(QString::number(r[12]));
            list.append(QString::number(r[17]));
        }
    }

    /* THE DCJDQ SECTION (the reader §7 MIRROR): marker + the
     * terminated-scan count (record+12 == 0, max 50) + the records
     * (name + 5 ints +4..+20 + 2 doubles +24/+32 + 4 ints +40/+52/+68/
     * +80 + the OUT-OF-ORDER +64 + the +92 tracker field). */
    list.append(QString("[\xb5\xe7\xb4\xc5\xbc\xcc\xb5\xe7\xc6\xf7]"));  /* GBK "[电磁继电器]" */
    {
        int n = 0;
        while (n < 50 && fact_dcjdq[n * 34 + 3] != 0)
            n++;
        list.append(QString::number(n));
        for (int rec = 0; rec < n; rec++) {
            int* r = fact_dcjdq + rec * 34;
            list.append(*(QString*)(void*)r);
            list.append(QString::number(r[1]));
            list.append(QString::number(r[2]));
            list.append(QString::number(r[3]));
            list.append(QString::number(r[4]));
            list.append(QString::number(r[5]));
            list.append(QString::number(
                *(double*)((char*)r + 24)));
            list.append(QString::number(
                *(double*)((char*)r + 32)));
            list.append(QString::number(r[10]));
            list.append(QString::number(r[13]));
            list.append(QString::number(r[17]));
            list.append(QString::number(r[20]));
            list.append(QString::number(r[16]));
            list.append(QString::number(r[23]));
        }
    }

    /* *** THE TRANSCRIPTION IS INCOMPLETE — THE SECTION ORDER IS THE
     * WRITER'S (two_obj → hdbzq → dianxian → 3_15vbiao → 06_3abiao →
     * ddszkg → dcjdq → note → heihezi → phase 1 → phase 2 → pic →
     * program). Transcribed: two_obj, hdbzq, dianxian, 3_15vbiao,
     * 06_3abiao, ddszkg, dcjdq, heihezi, phase 2 (fun_graph), pic.
     * phase 1 (变量) and program (程序) since 2026-12-18. PLACEHOLDER
     * (writes nothing yet): note (COW) — the writer's output is
     * malformed until it lands. The 8gB6 survey
     * gives their tables. *** */

    /* THE note SECTION (the reader's note — 8gAP): PLACEHOLDER — the
     * COW circular 12-byte-node list at +48 (factory #462 / shared-null
     * / #288 attach) + the +20 QString helper ([gp−21084]) — the
     * reader's BLOCKED counterparts. Max 100, stride 56, marker
     * "[多行注释]".
     *
     * THE WRITER SIDE (8gBB — INVESTIGATED, NOT TRANSCRIBED): the note
     * writer is too TANGLED to transcribe safely. The intel:
     *  - the count-scan: record+0 (the flag, lw v0,0(v1)), max 100
     *    (li a0,100 @0x53cc38), stride 56 (addiu v1,v1,56) — the SAME
     *    terminated-field + stride as the reader.
     *  - the field loads: ints at +0, +4, +8, +12, +16, +24 (the +20
     *    GAP skipped) — the SAME int map as the reader.
     *  - THE SERIALIZATION IS NOT A CLEAN MIRROR: 8x [gp−30264]
     *    (number(int)) + 13x [gp−26524] (f = QString operator=) + 16x
     *    [gp−25492] (append). The writer uses a BUFFER-INTERMEDIATE +
     *    f pattern: [gp−30264](a0=buffer sp+640, a1=record field,
     *    a2=10) then f(a0, buffer) — NOT the direct number→append of
     *    the other sections. The f×13 (operator=) = the COW DETACH
     *    storm (the writer detaches the COW QStrings before appending).
     *  - THE +20 QString HELPER ([gp−21084]): 0 calls in the writer —
     *    the writer does NOT use the +20 helper (ASYMMETRIC with the
     *    reader, which does).
     * The COW detach (f×13) + the buffer-intermediate pattern + the
     * field-order ambiguity make a blind transcription UNSAFE (the gate
     * does not exercise saveDataList — it is the decode path only). The
     * note writer lands when the COW list serialization is resolved. */

    /* THE heihezi SECTION (the reader §8 MIRROR — 8gAQ/8gB6): marker +
     * the terminated-scan count (record+0 = the FLAG == 0, max 100) +
     * the records (6 ints +0..+20 THEN the name QString +24 — the
     * reader reads the ints FIRST). */
    list.append(QString("[\xba\xda\xba\xd0\xd7\xd3]"));  /* GBK "[黑盒子]" */
    {
        int n = 0;
        while (n < 100 && heihezi[n * 7] != 0)
            n++;
        list.append(QString::number(n));
        for (int rec = 0; rec < n; rec++) {
            int* r = heihezi + rec * 7;
            list.append(QString::number(r[0]));
            list.append(QString::number(r[1]));
            list.append(QString::number(r[2]));
            list.append(QString::number(r[3]));
            list.append(QString::number(r[4]));
            list.append(QString::number(r[5]));
            list.append(*(QString*)(void*)((char*)r + 24));
        }
    }

    /* THE 变量 SECTION (@0x53dff0..0x53e438): the count myallbl.num,
     * then 7 entries per variable from b[0]: i4, i8, name, text, value,
     * s64, s40 (readDataList's phase 1 reads them back). */
    {
        QString s;
        list.append(tr("[\xb1\xe4\xc1\xbf]"));  /* GBK "[变量]" */
        s = QString::number(myallbl.num);
        list.append(s);
        for (int i = 0; i < myallbl.num; i++) {
            s = QString::number(myallbl.b[i].i4);
            list.append(s);
            s = QString::number(myallbl.b[i].i8);
            list.append(s);
            s = myallbl.b[i].name;
            list.append(s);
            s = myallbl.b[i].text;
            list.append(s);
            s = myallbl.b[i].value;
            list.append(s);
            s = myallbl.b[i].s64;
            list.append(s);
            s = myallbl.b[i].s40;
            list.append(s);
        }
    }

    /* THE phase 2 SECTION (the reader's phase 2 MIRROR — 曲线 =
     * fun_graph, CONFIRMED 8gB6/8gB1): marker + the terminated-scan
     * count (record+68 = r[17] == 0, max 10) + the records (the
     * 21-entry header + the 5×10 inner). THE CONVERSION COUNTS RECONCILE
     * WITH THE MIRROR: [gp−30264]×14 = 9 header ints + 4 inner ints +
     * 1 count; [gp−22260]×10 = 6 header doubles/floats + 4 inner doubles
     * (the inner loop = a loop → 4 call sites). THE REGISTRATION
     * (#462(4) + [gp−29568] + the parallel array [gp−31260]) + THE
     * CALLBACKS ([gp−21472]/[gp−28476]) = BLOCKED. */
    list.append(QString("[\xc7\xfa\xcf\xdf]"));  /* GBK "[曲线]" */
    {
        int n = 0;
        while (n < 10 && fun_graph[n * 96 + 17] != 0)
            n++;
        list.append(QString::number(n));
        for (int rec = 0; rec < n; rec++) {
            int* r = fun_graph + rec * 96;
            /* THE 21-ENTRY HEADER */
            list.append(QString::number(*(double*)((char*)r + 0)));
            list.append(QString::number(*(double*)((char*)r + 8)));
            list.append(QString::number((double)*(float*)((char*)r + 16)));
            list.append(QString::number((double)*(float*)((char*)r + 20)));
            list.append(QString::number((double)*(float*)((char*)r + 24)));
            list.append(QString::number((double)*(float*)((char*)r + 28)));
            list.append(QString::number(r[8]));
            list.append(QString::number(r[9]));
            list.append(QString::number(r[10]));
            list.append(((char*)r)[44] ? QString("true") : QString("false"));
            list.append(((char*)r)[45] ? QString("true") : QString("false"));
            list.append(*(QString*)(void*)((char*)r + 48));
            list.append(((char*)r)[52] ? QString("true") : QString("false"));
            list.append(*(QString*)(void*)((char*)r + 56));
            list.append(((char*)r)[60] ? QString("true") : QString("false"));
            list.append(QString::number(r[16]));
            list.append(QString::number(r[17]));
            list.append(QString::number(r[18]));
            list.append(QString::number(r[19]));
            list.append(QString::number(r[20]));
            list.append(QString::number(r[21]));
            /* THE 5×10 INNER LOOP */
            for (int k = 0; k < 5; k++) {
                list.append(QString::number(r[22 + k]));
                list.append(QString::number(r[27 + k]));
                list.append(*(QString*)(void*)((char*)r + 128 + 4 * k));
                list.append(*(QString*)(void*)((char*)r + 148 + 4 * k));
                list.append(QString::number(r[42 + k]));
                list.append(QString::number(
                    *(double*)((char*)r + 192 + 8 * k)));
                list.append(QString::number(
                    *(double*)((char*)r + 232 + 8 * k)));
                list.append(QString::number(r[68 + k]));
                list.append(QString::number(
                    *(double*)((char*)r + 296 + 8 * k)));
                list.append(QString::number(
                    *(double*)((char*)r + 336 + 8 * k)));
            }
            /* THE REGISTRATION + THE CALLBACKS: BLOCKED. */
        }
    }

    /* THE pic SECTION (the reader's pic — 8gAR/8gB6): marker "[图片]" +
     * the terminated-scan count (record+12 = the B-flag == 0, max 200)
     * + the records (3 ints: cx +4, cy +8, B +12 — the QImage* at +0 is
     * NOT serialized). */
    list.append(QString("[\xcd\xbc\xc6\xac]"));  /* GBK "[图片]" */
    {
        int n = 0;
        while (n < 200 && pic[n * 4 + 3] != 0)
            n++;
        list.append(QString::number(n));
        for (int rec = 0; rec < n; rec++) {
            int* r = pic + rec * 4;
            list.append(QString::number(r[1]));
            list.append(QString::number(r[2]));
            list.append(QString::number(r[3]));
        }
    }

    /* THE 程序 SECTION (@0x54007c..0x540480): the count myallcx.num,
     * then per program its 4 ints (n, i4, i8, i12) and its n lines.
     * Then the background colour as the last entry (@0x540480; the
     * reader's m_bgColor = list[cur].toInt()). */
    {
        QString s;
        list.append(tr("[\xb3\xcc\xd0\xf2]"));  /* GBK "[程序]" */
        s = QString::number(myallcx.num);
        list.append(s);
        for (int i = 0; i < myallcx.num; i++) {
            s = QString::number(myallcx.c[i].n);
            list.append(s);
            s = QString::number(myallcx.c[i].i4);
            list.append(s);
            s = QString::number(myallcx.c[i].i8);
            list.append(s);
            s = QString::number(myallcx.c[i].i12);
            list.append(s);
            for (int j = 0; j < myallcx.c[i].n; j++) {
                s = myallcx.c[i].line[j];
                list.append(s);
            }
        }
    }
    list.append(tr("%1").arg((int)m_bgColor));
}

void VLECanvasView::do_found_lian1(int x, int y)
{
    /* @0x526b98 (780 B — DECODED, 8fG REAL): the wire-connection dot
     * placer. THE MACHINE (the CFG merge @0x526c04 — both paths):
     * if (dianxian_lian1 == 1) → the SECOND call: m_back = m_screen;
     * VLPainter painter(&m_screen) (@0x4633EC — VLPainter : QPainter);
     * QColor::setRgb(150, 150, 250) (the light-blue); QPen(color, 2,
     * SolidLine); painter.setPen; ~pen; painter.drawLine(dot_x, dot_y,
     * word584, word588) — THE TYPE CONFUSION: +584/+588 = m_coords576
     * [2]/[3] — moveHuaPian reads them as FLOAT (lwc1) but drawLine
     * takes the RAW WORDS (lw → int args — the vendor's type confusion,
     * kept literally via the int* casts); old_x = word584; old_y =
     * word588; painter.end(); m_original = m_screen; THEN the merge:
     * else (the FIRST call): straight to the merge. THE MERGE
     * (@0x526c04): data = [m_original+12] (the QPixmap data — the
     * offset cast — the paintEvent back-buffer check's offset); if
     * (data) { dianxian_lian1 = 1; if ([data+4] (the w)) { the adopt:
     * m_screen = m_original; m_back = m_screen; m_original.resize(0,
     * 0); repaint(0, 0, r[2]-r[0]+1, r[3]-r[1]+1, FALSE) — the +76
     * rect (newProject's) } }. THE STORE (@0x526c24 — both paths):
     * old_x = x; old_y = y; dot_x = x; dot_y = y. */
    if (dianxian_lian1 == 1) {
        /* The second call — the wire segment */
        m_back = m_screen;
        VLPainter painter((QPaintDevice*)&m_screen);
        QColor color;
        color.setRgb(150, 150, 250);
        QPen pen(color, 2, Qt::SolidLine);
        painter.setPen(pen);
        painter.drawLine(dot_x, dot_y,
                         *(int*)&m_coords576[2], *(int*)&m_coords576[3]);
        old_x = *(int*)&m_coords576[2];
        old_y = *(int*)&m_coords576[3];
        painter.end();
        m_original = m_screen;
    }
    /* THE MERGE @0x526c04 — the adoption check */
    void* data = *(void**)((char*)&m_original + 12);   /* the [m_original+12] */
    dianxian_lian1 = 1;      /* unconditional (Ghidra + objdump, 2026-12-18;
                                ours set it only for non-null data) */
    if (data) {
        if (*(int*)((char*)data + 4)) {                /* the [data+4] = w */
            m_screen = m_original;
            m_back = m_screen;
            m_original.resize(0, 0);
            int* r = (int*)((char*)this + 76);         /* the +76 rect */
            repaint(0, 0, r[2] - r[0] + 1, r[3] - r[1] + 1, FALSE);
        }
    }
    /* THE STORE @0x526c24 */
    old_x = x;
    old_y = y;
    dot_x = x;
    dot_y = y;
}

void make_fun_graph_bitmap(int i)
{
    /* @0x58C01C (8 B — DECODED 8fv: THE VENDOR'S FUNCTION IS A NO-OP —
     * `jr ra` + nop, the param unused. The empty body matches the
     * vendor exactly. */
    (void)i;
}

void prepar_fun_graph(int i)
{
    /* @0x590C5C (1656 B): graph i's accumulator = 0; for a shown graph
     * (+68) that is not type 2 (+84), each of the 5 curves' two variable
     * names (+128+4k, +148+4k) falls back to "无变量" when myallbl has
     * no such variable, and the curve's start values (+192+8k,
     * +296+8k) are the variables' current values (0 for "无变量"). */
    int* g = fun_graph + i * 96;
    *(double*)(g + 94) = 0;
    if (g[17] != 0 && g[21] != 2) {
        for (int k = 0; k < 5; k++) {
            QString& x = *(QString*)(void*)(g + 32 + k);
            QString& y = *(QString*)(void*)(g + 37 + k);
            if (myallbl.nametoindex(x) == -1)
                x = QObject::tr("\xce\xde\xb1\xe4\xc1\xbf");   /* GBK "无变量" */
            if (myallbl.nametoindex(y) == -1)
                y = QObject::tr("\xce\xde\xb1\xe4\xc1\xbf");
            if (!(x == QObject::tr("\xce\xde\xb1\xe4\xc1\xbf") &&
                  y == QObject::tr("\xce\xde\xb1\xe4\xc1\xbf"))) {
                if (x == QObject::tr("\xce\xde\xb1\xe4\xc1\xbf"))
                    *(double*)(g + 48 + 2 * k) = 0;
                else
                    *(double*)(g + 48 + 2 * k) =
                        myallbl.b[myallbl.nametoindex(x)].value.toDouble(0);
                if (y == QObject::tr("\xce\xde\xb1\xe4\xc1\xbf"))
                    *(double*)(g + 74 + 2 * k) = 0;
                else
                    *(double*)(g + 74 + 2 * k) =
                        myallbl.b[myallbl.nametoindex(y)].value.toDouble(0);
            }
        }
    }
}

#define GBK_QUXIAN_FULL \
    "\xc4\xfa\xd2\xbe\xbe\xad\xd3\xc3\xcd\xea\xc1\xcb\xca\xb5" \
    "\xd1\xe9\xca\xd2\xd6\xd0\xb5\xc4\xba\xaf\xca\xfd\xb6\xd4" \
    "\xcf\xf3\xa1\xa3" /* 你已经用完了实验中的函数对象。 @0x5D11BC */

int VLECanvasView::createQuXian()
{
    /* @0x532004 (804 B — DECODED, 8fH REAL): the fun_graph slot claim.
     * THE MACHINE: for (i = 0; i < 10; i++) if (fun_graph[i*384+68] == 0)
     * → @0x532170 { if (i < 8) → the claim; else → the warning }; the
     * loop exhausted → the warning. THE CLAIM (@0x532174): [entry+68] =
     * 1; [entry+72] = word584 (the raw m_coords576[2] — the type
     * confusion pattern); [entry+76] = word588; [entry+28] = 60.0f
     * (@0x5D1BE4); [entry+24] = -60.0f (@0x5D1BE0); fun_graph_map[i] =
     * new QImage (the new(4) + the placement QImage() — QImage = 4 B in
     * this tree); just_obj_no = i; make_fun_graph_bitmap(i) (@0x58C01C);
     * creat_key = 0 (@0x532210 — the li v1,1 @0x532204 feeds the RETURN,
     * not the store — the store is zero); return 1. THE WARNING
     * (@0x532058): temp = QString("") (@0x5CF380 — overwritten by the
     * tr sret into the SAME slot sp+44 — the vendor's slot reuse);
     * NK2MessageBox::warning(this, tr(GBK_QUXIAN_FULL), <uninit sp+40 —
     * the vendor bug, approximated with QString()>, null-ref×3 (the
     * machine's 0s — approximated with empty QStrings), 0, -1). The
     * warning path's RETURN untraced (the skeleton returns 0 —
     * documented approximation). */
    for (int i = 0; i < 10; i++) {
        if (((int*)((char*)fun_graph + i * 384))[17] == 0) {   /* +68 */
            if (i < 8) {
                int* e = (int*)((char*)fun_graph + i * 384);
                e[17] = 1;                          /* the flag */
                e[18] = *(int*)&m_coords576[2];     /* +72 = raw584 */
                e[19] = *(int*)&m_coords576[3];     /* +76 = raw588 */
                *(float*)&e[7] = 60.0f;             /* +28 */
                *(float*)&e[6] = -60.0f;            /* +24 */
                fun_graph_map[i] = (int)new QImage;
                just_obj_no = i;
                make_fun_graph_bitmap(i);
                creat_key = 0;
                return 1;
            }
            break;   /* the empty slot at i >= 8 → the warning */
        }
    }
    QString msg = tr(GBK_QUXIAN_FULL);
    NK2MessageBox::warning(this, QString(), msg, QString(), QString(),
                           QString(), 0, -1);   /* the caption = "" + the
        text = msg — the machine's slot pair ("" @sp+44, tr @sp+40 — the
        two destructor runs @0x532428/0x532470 prove both constructed) */
    return 0;   /* the warning path's return — untraced (approximation) */
}

int VLECanvasView::createErJiGuan()
{
    /* @0x533328 (1096 B — DECODED, 8fJ REAL): the diode (二极管 —
     * er-ji-guan!) creation — the fact_two_obj slot claim. THE MACHINE:
     * scan the 200 entries (the stride-312; the field8(@+8) == 0 =
     * free); the first free at i: if (i < 198 — slti @0x53338c — the
     * createQuXian i<8 pattern scaled) → THE CLAIM (@0x5333ac):
     * [entry+4] = 82 (the type — the key-space neighbor 81/84);
     * [entry+20] = word584; [entry+24] = word588 (the raw coords — the
     * type-confusion pattern); the attribute block: [228/188/196/
     * 212/220] = 17; [208/168/176/200] = 16; [224/172/180/184/192/
     * 204/216] = 4; [48/40] = -13; [112/104] = 14; [44/108/52/116] =
     * 0; name = tr("二极管" @0x5D1268) → the QString::operator=
     * (entry[0], name) — the name field @+0 (the zero-init .bss entry
     * — the vendor's op, faithful); THE TAIL (@0x533484): jd =
     * jie_dot_no; [28] = jd+1; [32] = jd+2; jie_dot_no = jd+3; [8] =
     * 1 (the scan flag); [36] = jd+3; [232/236] = 0; just_obj_no = i;
     * creat_key = 0; [16] = 0; make_fact_two_obj_pici(i); return 1.
     * THE i >= 198 / full path → the warning (@0x533514):
     * NK2MessageBox::warning(this, "", tr("实验室中的二极管已经用完了。"
     * @0x5D121C), null×3, 0, -1) — the caption/text slot pair (§38es
     * rule). The warning RETURN untraced (the skeleton returns 0 —
     * documented). THE ENTRY LAYOUT (§38et): {QString name@0, type@4,
     * scanFlag@8, ?@12, ?@16, x@20, y@24, jd1@28, jd2@32, jd3@36,
     * attrs@40..52, ..., zeros@232/236} (312 B). */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {                    /* +8 — the scan flag */
            if (i < 198) {
                e[1] = 82;                  /* +4 — the type */
                e[5] = *(int*)&m_coords576[2];  /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];  /* +24 = raw588 */
                e[57] = 17; e[47] = 17; e[49] = 17; e[53] = 17; e[55] = 17;
                e[52] = 16; e[42] = 16; e[44] = 16; e[50] = 16;
                e[56] = 4; e[43] = 4; e[45] = 4; e[46] = 4; e[48] = 4;
                e[51] = 4; e[54] = 4;
                e[12] = -13; e[10] = -13;
                e[28] = 14; e[26] = 14;
                e[11] = 0; e[27] = 0; e[13] = 0; e[29] = 0;
                QString name = tr(GBK_ERJI_GUAN);
                *(QString*)e = name;        /* the name @+0 — the vendor's op */
                int jd = jie_dot_no;
                e[7] = jd + 1;              /* +28 */
                e[8] = jd + 2;              /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                   /* +8 — the scan flag */
                e[9] = jd + 3;              /* +36 */
                e[58] = 0; e[59] = 0;       /* +232/236 */
                just_obj_no = i;
                creat_key = 0;
                e[4] = 0;                   /* +16 */
                make_fact_two_obj_pic(i);  /* 8fr CORRECTION: a0 = i is LIVE —
                                            the mangled _Z21make_fact_two_obj_pici
                                            = the 21-char name "make_fact_two_obj_pic"
                                            + the int param "i" (the 8fe c++filt
                                            rule); the old "VOID(void)/dead-setup"
                                            reading was the misparse */
                return 1;
            }
            break;   /* the free slot at i >= 198 → the warning */
        }
    }
    QString caption("");   /* the literal "" @0x5CF380 (8fN verified) */
    QString msg = tr(GBK_ERJI_GUAN_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* the warning path's return — TRACED 8fN (move v0,zero @0x533610) */
}

int VLECanvasView::createJiuLiuFaDianJi()
{
    /* @0x533c30 (1260 B — DECODED, 8fK REAL): the AC-generator (交流
     * 发电机) creation — the fact_two_obj claim (the createErJiGuan
     * pattern). THE MACHINE: scan the 200 entries (the field8@+8 == 0);
     * the first free at i: if (i < 198) → THE CLAIM: [4] = 93 (the
     * type); [20]/[24] = the raw584/588; [48]/[40] = 3; name =
     * tr("交流发电机" @0x5CE8F8) → the QString @+0; [224] = 41, [228]
     * = 28, [52] = 33, [112] = -6, [116] = 47; the 41/28 alternating
     * block [168..220]; [44] = 33, [104] = -6, [108] = 47; THE TAIL:
     * [28] = jd+1; [32] = jd+2; jie_dot_no = jd+3; [8] = 1; [36] =
     * jd+3; [272] = 0.0f; [276] = 2.3125f; creat_key = 0; just_obj_no
     * = i; [232] = 0.0f; [236] = 1.875f; [16] = 0; [240/244] = 0;
     * [256/260] = 0; [264] = 0.0f; [268] = 2.3125f; bmp_fact_two_obj[i]
     * = new QImage (the new(4) + the placement QImage()); the +580
     * WORD += 1 (m_coords576[1] — the raw-int increment); return 1.
     * The floats: f0/f2 = 0.0 ([0x5CD3B0]/[anchor+3960] — the §38eg
     * "FP global" pair — the rodata constants), f1 = 1.875, f3/f3' =
     * 2.3125. THE i >= 198 / full → the warning: "实验室中的器件已经
     * 用完了。" @0x5D1290 — the GENERIC device message (not
     * component-specific). The warning RETURN untraced (0 —
     * approximation). */
    for (int i = 0; i < 200; i++) {
        int* e = (int*)((char*)fact_two_obj + i * 312);
        if (e[2] == 0) {
            if (i < 198) {
                e[1] = 93;                       /* +4 — the type */
                e[5] = *(int*)&m_coords576[2];   /* +20 = raw584 */
                e[6] = *(int*)&m_coords576[3];   /* +24 = raw588 */
                e[12] = 3; e[10] = 3;            /* +48/40 */
                QString name = tr(GBK_JIULIUFADIANJI);
                *(QString*)e = name;             /* the name @+0 */
                e[56] = 41; e[57] = 28;          /* +224/228 */
                e[13] = 33;                      /* +52 */
                e[28] = -6; e[29] = 47;          /* +112/116 */
                e[42] = 41; e[43] = 28;          /* +168/172 */
                e[44] = 41; e[45] = 28;          /* +176/180 */
                e[46] = 41; e[47] = 28;          /* +184/188 */
                e[48] = 41; e[49] = 28;          /* +192/196 */
                e[50] = 41; e[51] = 28;          /* +200/204 */
                e[52] = 41; e[53] = 28;          /* +208/212 */
                e[54] = 41; e[55] = 28;          /* +216/220 */
                e[11] = 33; e[26] = -6; e[27] = 47;  /* +44/104/108 */
                int jd = jie_dot_no;
                e[7] = jd + 1;                   /* +28 */
                e[8] = jd + 2;                   /* +32 */
                jie_dot_no = jd + 3;
                e[2] = 1;                        /* +8 */
                e[9] = jd + 3;                   /* +36 */
                *(float*)&e[68] = 0.0f;          /* +272 = f2 */
                *(float*)&e[69] = 2.3125f;       /* +276 = f3 */
                creat_key = 0;
                just_obj_no = i;
                *(float*)&e[58] = 0.0f;          /* +232 = f0 */
                *(float*)&e[59] = 1.875f;        /* +236 = f1 */
                e[4] = 0;                        /* +16 */
                e[60] = 0; e[61] = 0;            /* +240/244 */
                e[64] = 0; e[65] = 0;            /* +256/260 */
                *(float*)&e[66] = 0.0f;          /* +264 = f2 */
                *(float*)&e[67] = 2.3125f;       /* +268 = f3 */
                bmp_fact_two_obj[i] = (int)new QImage;
                *(int*)&m_coords576[1] += 1;     /* +580 — the raw word */
                return 1;
            }
            break;
        }
    }
    QString caption("");   /* the literal "" @0x5CF380 (8fN verified) */
    QString msg = tr(GBK_JIULIUFADIJI_FULL);
    NK2MessageBox::warning(this, caption, msg, QString(), QString(),
                           QString(), 0, -1);
    return 0;   /* TRACED 8fN (move v0,zero @0x533f90) */
}

/* round 8fB — the .moc include (MOCGROUPS): Q_OBJECT; the 2 signals
 * (adjustObject(int)/stepRepaint() — the moc-generated Qt2 activate bodies)
 * + the 10 slots (initGlobalVar/initUI/newProject/procLongPress/
 * procObjectAttribute/redraw/doing/setKey(E_CREATE_KEY)/loadOriginalImage/
 * toCreateObject) → className @0x?, staticMetaObject (the vendor 1036 B —
 * the big signal/slot table), initMetaObject (176 B), metaObject (28 B),
 * tr (92 B), metaObjE (4 B) — the surface matches; the moc DATA (the
 * string table @0x5D3F38 "VLECanvasView" + the names) matches via the
 * declarations. NO Q_ENUMS (the vendor's moc block carries no enum strings
 * — consistent). */
#include "vlecanvasview.moc"
