/* vlcpending.cpp: empty stand-ins for functions that are not reconstructed yet, so that the
 * program starts and the canvas can be edited. Not part of the vendor's program; each one goes
 * away when its unit is written. The dialogs open empty. */

#include "vlcdata.h"
#include "vlcdraw.h"
#include "vlcbuble.h"
#include "vlcqingdao.h"
#include "vlcypmanager.h"
#include "vlcprogramwnd.h"
#include "vlcvariantwnd.h"
#undef Q_OBJECT      /* the empty dialogs have no moc unit */
#define Q_OBJECT
#include "vlcaddleechdom.h"
#include "vlcbuttonset.h"
#include "vlccaseattr.h"
#include "vlccurvesetup.h"
#include "vlcequationedit.h"
#include "vlcexeset.h"
#include "vlcmeteedit.h"
#include "vlcnoteedit.h"

/* the kernel */
void add_duo_qi_before_runing() {}
void make_cong_shu() {}
void make_dg_cong_shu() {}
void make_fun_graph_bitmap(QImage&, int) {}
void prepar_fun_graph() {}
void rongqi_wendu() {}
void run_fun_graph() {}
void run(int) {}
void send_by_big_dg() {}
void send_by_rq() {}
void set_dg_before_send() {}

/* the interpreter */
int errortype, errorbh, errorhs;
int runcx(int) { return 1; }

/* the picture effects */
void ControlButton::deal(QWidget*, QPixmap&) {}
void QingDao::deal() {}
void QingDao::draw(VLPainter&) {}
TBuble::TBuble(QRect&, uint, uint) {}
TBuble::~TBuble() {}
TDeposit::TDeposit(QRect&) {}
TDeposit::~TDeposit() {}

/* VLCDraw */
void VLCDraw::draw_bolb() {}
void VLCDraw::draw_dg() {}
void VLCDraw::draw_dg_byNo(int, VLPainter*) {}
void VLCDraw::draw_fun_graph() {}
void VLCDraw::draw_jiujd() {}
void VLCDraw::draw_muk() {}
void VLCDraw::draw_mybutton() {}
void VLCDraw::draw_picobj() {}
void VLCDraw::draw_rq() {}
void VLCDraw::draw_rq_zhu_shi_s() {}
void VLCDraw::draw_tiejt1() {}
void VLCDraw::draw_tiejt2() {}
void VLCDraw::draw_tiejt2_byNo(int, VLPainter*) {}
void VLCDraw::draw_wendj() {}
void VLCDraw::draw_zhu_shi_s() {}
void VLCDraw::reloadTieJ1Bitmap(int) {}
void VLCDraw::set_jiujd() {}

/* VLCYpManager */
void VLCYpManager::procAutoFcs(int) {}
void VLCYpManager::resortFcsIndex(int) {}
void VLCYpManager::writeData(const QString&) {}

/* the dialogs */
vlcAddLeechdom::vlcAddLeechdom(bool, QWidget* parent, const char* name) : NK2Dialog(parent, name) {}
vlcAddLeechdom::~vlcAddLeechdom() {}
vlcButtonSet::vlcButtonSet(QWidget* parent, const char* name) : NK2Dialog(parent, name) {}
vlcButtonSet::~vlcButtonSet() {}
vlcCaseAttr::vlcCaseAttr(QWidget* parent, const char* name) : NK2Dialog(parent, name) {}
vlcCaseAttr::~vlcCaseAttr() {}
void vlcCaseAttr::showRqYpLiang() {}
VLCCurveSetup::VLCCurveSetup(QWidget* parent) : NK2Dialog(parent) {}
VLCCurveSetup::~VLCCurveSetup() {}
vlcEquationEdit::vlcEquationEdit(QWidget* parent, const char* name) : NK2Dialog(parent, name) {}
vlcEquationEdit::~vlcEquationEdit() {}
void vlcEquationEdit::keyPressEvent(QKeyEvent* e) { NK2Dialog::keyPressEvent(e); }
vlcExeSet::vlcExeSet(QWidget* parent, const char* name) : NK2Dialog(parent, name) {}
vlcExeSet::~vlcExeSet() {}
vlcMeteEdit::vlcMeteEdit(QWidget* parent, const char* name) : NK2Dialog(parent, name) {}
vlcMeteEdit::~vlcMeteEdit() {}
vlcNoteEdit::vlcNoteEdit(QWidget* parent, const char* name) : NK2Dialog(parent, name) {}
vlcNoteEdit::~vlcNoteEdit() {}
int VLCProgramWnd::edit(int, QWidget*) { return 0; }
int VLCProgramWnd::error(int, int, QWidget*) { return 0; }
bool VLCVariantWnd::show(QWidget*) { return false; }
