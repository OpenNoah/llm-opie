#ifndef VLDEPS_H
#define VLDEPS_H

/* PARTIAL dependency declarations for the VL/NK2 framework classes and
 * free functions that VLMainWnd (round 3b) references. Each is a later
 * reconstruction round of its own; the bodies here are DOCUMENTED STUBS
 * (dead behind the integrity gate). Signatures are taken from the
 * vendor's mangled names / call sites — all verified against dynsym.
 * Vendor addresses in the comments = bin/VLE .text VAs. */

#include <qstring.h>
#include <qwidget.h>
#include <qdialog.h>
#include <qpixmap.h>
#include "nk2dialog.h"   /* VLFileBrowser/VLPkgBrowser are NK2Dialog descendants (Thn168 thunks) */

/* ---- VLPackage @0x464xxx region — the courseware package loader.
 * 76-byte object; ties into the /mnt/vleiso loop-mount layer.
 * Full round pending. */
class VLPackage
{
public:
    VLPackage(const QString& path);          /* C1 @0x4d77c8 (728 B) */
    ~VLPackage();                            /* D1 @0x4d076c (696 B) */
    int  isValidPkg();                       /* @0x4d0620 (136 B) — 0 = OK;
                                                error codes index
                                                VLPKG_ERROR_MSG: 1=数据包文件
                                                不存在, 2=数据包格式错误,
                                                3=未知错误 (procRecentClicked
                                                indexes WITHOUT bounds check) */
    QString m_strMountDir;  /* the package's mount/extract dir — vendor
                             * offset +52 (procRecentClicked joins it with
                             * the labfile path: mountDir + "/" + labfile).
                             * The partial layout firms up in the VLPackage
                             * round. */
    /* later round: parseInfo, parseTagConfig, readPackageInfo, mountISO,
     * umountISO, getItemListByNode(VLNodeItem&, QList<VLNodeItem>&) */
};

/* Exported error-message table (vendor dynsym OBJECT, size 20 = 4 ptrs
 * + NULL terminator; strings at 0x5cdb94/0x5cf610/0x5cfb94/0x5cdc9c). */
extern const char *const VLPKG_ERROR_MSG[];

/* ---- VLFileBrowser @0x44ffxx — the package file browser dialog
 * (NK2Dialog descendant; procDirectLoadFile creates it with
 * objectName "vlfilebrowser" and exec(true)s it). Full round pending. */
class VLFileBrowser : public NK2Dialog
{
public:
    VLFileBrowser(VLPackage* pkg, QWidget* parent, const char* name);
    /* later round: showFileBrowser-side methods */
};

/* ---- VLPkgBrowser — the "open all" package browser (procOpenAllClick
 * creates it lazily with objectName "all", 280-byte object). Vendor
 * surface (~15 methods, 12 KB): initIconView, initTitleWidgets,
 * addOnePackage(QString const&), addPackageToView, procSearchPkg,
 * toProcSearchPkg, loadPkgFromConfig, procLoadPkg, showFileBrowser,
 * procIconViewItemClicked(QIconViewItem*), procTitleButtonClicked + moc
 * (signals: clicked(QIconViewItem*), oneFileHaveFound(QString const&),
 * ...). Full round pending. */
class VLPkgBrowser : public NK2Dialog
{
public:
    VLPkgBrowser(QWidget* parent, const char* name);
};

/* ---- NK2MessageBox — the NK2 message-box helper (static message/
 * warning). Parameter semantics unconfirmed (vendor call sites pass
 * ("", tr(text), QString::null, parent-or-0, 0) for message and
 * (parent, "", tr(text), null, null, 0, -1) for warning). Full round
 * pending. */
class NK2MessageBox
{
public:
    static void message(const QString&, const QString&, const QString&,
                        QWidget* = 0, const char* = 0);
    static void warning(QWidget*, const QString&, const QString&,
                        const QString&, const QString&, int, int);
};

/* ---- NK2SkinLabel — three-state pixmap label/button (initUI's
 * toolbar): ctor(QWidget*, QPixmap, QPixmap, QPixmap, QString const&,
 * char const*) — normal/_clk/_gry pixmaps. Full round pending. */
class NK2SkinLabel : public QWidget
{
public:
    NK2SkinLabel(QWidget* parent, const QPixmap& n, const QPixmap& c,
                 const QPixmap& g, const QString& text, const char* name = 0);
};

/* ---- VLRecentListItem — QListViewItem-family recent-file view item
 * holding THREE QStrings (the recent list stores 3 QString nodes per
 * item; recent.cfg = 3 lines/item). Ctor
 * (QString&, QString&, QString&, QListView*) @0x4cac54 (2764 B),
 * D1 @0x4cb720, D0 @0x4caa20, _ZTV 104 B, 48-byte object. The vendor's
 * three QString members sit at +36/+40/+44 (+36 = the path —
 * procRecentClicked reads it; loadRecent passes the path first).
 * Round 4: ctor INSTRUCTION-LEVEL — display name = m_str3 or derived
 * from the path (findRev('/')+right, findRev('.')+left), elided to
 * 101 px with "...", setText(1, name) + setPixmap(0,
 * vleLoadPixmap("labsmall")) — notes §16. */
class QListView;
class QListViewItem;
#include <qlistview.h>
class VLRecentListItem : public QListViewItem
{
public:
    VLRecentListItem(QString& s1, QString& s2, QString& s3, QListView* view);
    ~VLRecentListItem();
    QString m_str1;   /* +36: 试验文件 lab-file path (list field [i*3+2]
                         — loadRecent's QFile filter target; the ctor
                         derives the display name from it when m_str3
                         is empty) */
    QString m_str2;   /* +40: 数据包 package path (list field [i*3+1] —
                         procRecentClicked's VLPackage source) */
    QString m_str3;   /* +44: caption (list field [i*3]); when non-empty
                         it IS the display name (setText column 1) */
};

/* ---- VLEMainWindow — the VLE app main window (showMainWindow
 * creates it: 552-byte object). Ctors verified from showMainWindow's
 * call sites: C1EP7QWidgetPKc (QWidget* parent, char* name) and
 * C1EPKcP7QWidgetS1_ = (char* path, QWidget* parent, char* name)
 * (S1_ = PKc — the vendor gcc substitutes the first param). Full
 * reconstruction (32 funcs/22.5 KB) = a later round. */
class VLEMainWindow : public NK2Dialog
{
public:
    VLEMainWindow(QWidget* parent = 0, const char* name = 0);
    VLEMainWindow(const char* path, QWidget* parent, const char* name);
};

/* ---- VL free functions (round-2 inventory; full rounds pending) ---- */
QPixmap vleLoadPixmap(const QString&);   /* @? — toolbar icon loader */
void    showMainWindow(const char*);     /* @0x55c3d0 — IMPLEMENTED (vlfree.cpp) */
void    execNEPlayer(const char*);       /* @0x4c388c (2508 B — the flash
                                            help player launcher) */
int     isExistsSDCard();                /* @0x4643c8 — IMPLEMENTED (vlfree.cpp) */
void    addRecentItemToList(QString, QString, QString); /* @0x4c4258
                                            (5696 B) — IMPLEMENTED
                                            (vlfree.cpp, round 4:
                                            instruction-level) */

#endif /* VLDEPS_H */