/* VLInstructor — reconstruction (round 7a, 2026-12-16).
 *
 * Class skeleton + ctor CALL-FLOW-LEVEL; the bodies land in rounds
 * 7b+ (full vendor map + C1 fragments in vlinstructor.h).
 */

#include "vlinstructor.h"

/* C1 @0x4e2468 (1960 B) — CALL-FLOW-LEVEL (round 7a; fragments in the
 * header):
 *   NK2Dialog(parent, name, 1, true, 0)   (@0x4e249c — the [0x647648]
 *                                         slot = NK2Dialog::C1 0x43b1ec)
 *   vtable stores (primary + secondary — the nk2 MI pattern; the
 *   conforming single inheritance stands in)
 *   m_path = path                        (@0x4e2528 operator=)
 *   m_xmlPath = path + ".xml"            (@0x4e2548-0x4e2580)
 *   the six "" members (@0x4e25f4-0x4e2654), the s2 structure's
 *   byte flag + [0x644d9c]-quirk QList clear (@0x4e2660-678), the
 *   bool/pkg storage sites: PENDING (7b trace)
 *   initUI()                             (@0x4e2690 — the [0x6462B8]
 *                                         slot = 0x4ddb54)
 *   QGList dtors ×2 + QString cleanup    (@0x4e27d4/0x4e2bdc) */
/* C1 @0x4e2468 (1960 B) — INSTRUCTION-LEVEL (round 8k; the 7a
 * fragments completed):
 *   NK2Dialog(parent, name, 1, true, 0)   (@0x4e24c8 — the [0x647648]
 *                                          slot; parent/name from the
 *                                          caller's [16]/[20] stack
 *                                          words — the vendor's 6-slot
 *                                          call layout vs the 5-param
 *                                          mangled form = the ODR/
 *                                          declaration drift documented
 *                                          in the header note; both
 *                                          call sites @0x4db888/
 *                                          @0x51fd68 and the callee
 *                                          agree on [16]/[20], a4
 *                                          ignored — self-consistent
 *                                          within one TU like ours)
 *   vtable stores ([this]/[this+36]/[this+168] = _ZTV+8/+452/+496 —
 *                   the nk2 MI pattern, compiler machinery)
 *   m_path = path                        (@0x4e2508 manual d-store +
 *                                          refcount++; the null guard
 *                                          @0x4e24f4 → makeSharedNull
 *                                          @0x4e2700 = the null-safe
 *                                          copy; the redundant
 *                                          operator= @0x4e2530)
 *   [tagRubric member ctor]              (@0x4e2510-0x4e2518 — the
 *                                          [0x644A28] slot = 0x4e4dcc)
 *   m_pkg = pkg; m_b = b;                (@0x4e253c/0x4e2540)
 *   xml = m_path + fromLatin1(".xml")    (@0x4e2548-0x4e2588 — the
 *                                          TEMPORARY, not a member)
 *   if (!parseRubric(xml, m_rubric)) {   (@0x4e25dc — the [0x6459B0]
 *                                          slot; v0 == 0 → the reset)
 *       str1..str5 = "";                 (@0x4e25f4-0x4e265c — the
 *                                          7a "six '' members" = FIVE,
 *                                          all tagRubric QStrings)
 *       items.del_item = 1;              (@0x4e266c sb — the QGList's
 *                                          QCollection byte @list+4)
 *       items.clear();                   (@0x4e2678 — QGList::clear —
 *                                          the a0 = list set by the
 *                                          0x4e25e0 delay slot)
 *   }
 *   initUI();                            (@0x4e2690 — the [0x6462B8]
 *                                          slot; BOTH paths reach it)
 *   cleanup: the xml temp release        (@0x4e2698) + the 7a
 *   "[0x644d9c] again + QGList dtors ×2" tail @0x4e27b4-0x4e27dc —
 *   the QGList vptr-reset/clear/dtor sequence on the rubric list
 *   (tagRubric internals — pending the tagRubric round; RAII covers
 *   our form). The exception pads @0x4e2738 (~NK2Dialog + 
 *   _Unwind_Resume) are compiler machinery. */
VLInstructor::VLInstructor(QString& path, bool b, VLPackage* pkg,
                           QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    m_path = path;
    m_pkg = pkg;
    m_b = b;
    QString xml = m_path + QString::fromLatin1(".xml", -1);
    if (!parseRubric(xml, m_rubric)) {
        m_rubric.str1 = "";
        m_rubric.str2 = "";
        m_rubric.str3 = "";
        m_rubric.str4 = "";
        m_rubric.str5 = "";
        /* the vendor pokes the QGList's del_item byte (QGList+4 =
         * the QCollection protected member) directly @0x4e266c. */
        *(unsigned char*)((char*)&m_rubric.items + 4) = 1;
        m_rubric.items.clear();
    }
    initUI();
}

/* D1 @0x4e33b8 (2068 B) / D0 @0x4e3bcc (2048 B) — PENDING [skeleton]:
 * the member cleanup lists (the six QStrings, the s2 structure, the
 * tab widgets) come with 7b. */
VLInstructor::~VLInstructor()
{
}

/* PENDING [skeletons] — vendor addresses/sizes:
 *   initUI       @0x4ddb54 (2280 B)
 *   initTabBar   @0x4dcb80  (408 B)
 *   procEnterLab @0x4de43c (3540 B)
 *   procSelectTab @0x4e202c (328 B) */
void VLInstructor::initUI()
{
}

void VLInstructor::initTabBar()
{
}

void VLInstructor::procEnterLab()
{
}

void VLInstructor::procSelectTab(int)
{
}

#include "vlinstructor.moc"