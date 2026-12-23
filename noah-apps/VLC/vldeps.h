#ifndef VLDEPS_H
#define VLDEPS_H

#include <qstring.h>
#include <qwidget.h>
#include <qdialog.h>
#include <qpixmap.h>
#include <qlistview.h>
#include <qiconview.h>
#include <qglist.h>       /* QGList — tagRubric's item list (8k) */
#include <qpe/config.h>   /* Config — libqpe's config class (NK2Config's base) */
#include <stdio.h>       /* VLPackage::m_file */
#include "nk2dialog.h"   /* VLFileBrowser/VLPkgBrowser are NK2Dialog descendants (Thn168 thunks) */

class tagPackag
{
public:
    inline tagPackag() {
        ver = "";
        name = "";
        stage = "";
        subject = "";
        data_size = 0;
        index_size = 0;
        publisher_code = "";
        publisher_name = "";
        module = "";
        module_name = "";
        tags_type_code = "";
        tags_type_name = "";
    }
    inline ~tagPackag() { }
    QString ver;            /* +0  (obj +4)  root.attribute("ver") */
    QString name;           /* +4  (obj +8)  <name> text */
    QString stage;          /* +8  (obj +12) <stage> text */
    QString subject;        /* +12 (obj +16) <subject> text */
    int data_size;          /* +16 (obj +20) <data_size> text.toInt(0, 10) */
    int index_size;         /* +20 (obj +24) <index_size> text.toInt(0, 10) */
    QString publisher_code; /* +24 (obj +28) <publisher> attribute("code") */
    QString publisher_name; /* +28 (obj +32) <publisher> attribute("name") */
    QString module;         /* +32 (obj +36) <module> attribute("code") —
                             * isValidPkg compares with gs_PackageFlag
                             * ("dx" = 化学); the +36 QString is never
                             * destroyed (vendor leak quirk) */
    QString module_name;    /* +36 (obj +40) <module> attribute("name") */
    QString tags_type_code; /* +40 (obj +44) <tags_type> attribute("code") */
    QString tags_type_name; /* +44 (obj +48) <tags_type> attribute("name") */
};

class QDomDocument;
class QDomNode;
class VLNodeItem;
template <class T> class QList;

#include <qdom.h>
class VLNodeItem
{
public:
    VLNodeItem();
    VLNodeItem(QDomNode& node);
    ~VLNodeItem();
    void setNode(QDomNode& node);
    QString dirPath();
    QDomNode& node() { return m_node; }
    QString tag()  { return m_strTag; }
    QString name() { return m_strName; }
    QString dir()  { return m_strDir; }
    QDomNode m_node;     /* +0  the XML node */
    QString  m_strTag;   /* +8  el.tagName() */
    QString  m_strName;  /* +12 el.attribute("name") */
    QString  m_strDir;   /* +16 attribute("dms_id") for "item" nodes,
                          *    else attribute("dir") */
};

class VLPackage
{
public:
    VLPackage(const QString& path);
    ~VLPackage();
    int  isValidPkg();
    void umountISO();
    void mountISO();
    void readPackageInfo();
    void parseInfo();
    void parseTagConfig();
    bool getItemListByNode(VLNodeItem& node, QList<VLNodeItem>& list);
    /* By-value getter (name ours): procRecentClicked's join makes one
     * more copy of the mount dir than a direct member read would. */
    QString mountDir() { return m_strMountDir; }
    QString m_strPath;          /* +0 */
    tagPackag m_tag;            /* +4 */
    QString m_strMountDir;      /* +52 */
    QDomDocument *m_pContentDoc;/* +56 */
    QDomDocument *m_pInfoDoc;   /* +60 */
    QDomDocument *m_pTagDoc;    /* +64 */
    int m_errCache;             /* +68 */
    FILE* m_file;               /* +72 */
};

extern const char *VLPKG_ERROR_MSG[];

/* ------------------------------------------------------------------ */
#include <qglist.h>
#include <qlist.h>
struct nodeTag              /* the registry item; the vendor's name, from its
                               QList<nodeTag> template instances (formerly
                               VLTagItem here) */
{
    QString code;
    QString name;
    QString f8;             /* +8  tr("true"); parseTagConfig: index= */
    QString f12;            /* +12 tr("true"); parseTagConfig: detail= */
};
/* QList<nodeTag> (32 B — QList adds nothing to QGList): its PUBLIC
 * inline wrappers explain the vendor's call sites — clear() →
 * QGList::clear (UND import 193; the vendor linker anomalously routed
 * it through a zero GOT slot that ld.so binds — the same call),
 * append(const T*) → QGList::append(void*) (the vendor's stub call),
 * count() inlined from numNodes@+24, setAutoDelete public (QCollection)
 * — parseTagConfig's `sb 1,4` entry store. */
extern QList<nodeTag> g_nodeTagList;
extern const char *DEFAULT_TAG[];
void loadDefaultTag();

class FileIconItem : public QListViewItem
{
public:
    FileIconItem(VLNodeItem* node, QListView* view, QListViewItem* after);
    VLNodeItem* nodeItem() const { return m_nodeItem; }
private:
    VLNodeItem* m_nodeItem;   /* vendor +36 */
};

/* QGList's ctor/dtor are PROTECTED in this Qt (qglist.h:80/82) —
 * the vendor embeds a QGList at tagRubric+20 (the vptr sits there),
 * so their build had a public-construction path; the minimal
 * subclass below adds nothing (same layout, same vtable). */
struct tagDetail;

struct tagDetail   /* vendor name (QList<tagDetail>); was rubricItem */
{
    int     idx;
    QString str;
};

class tagRubric
{
public:
    tagRubric();
    /* implicit dtor (no tagRubric::~tagRubric in the vendor; inlined
     * into ~VLInstructor) */
    QString       str1;
    QString       str2;
    QString       str3;
    QString       str4;
    QString       str5;
    QList<tagDetail> items;
};

int parseRubric(QString& xmlPath, tagRubric& rubric);

QString converRichText(QString& rich);

QString string2img(QString s, QString dir, int flag);

class PKGIconViewItem : public QIconViewItem
{
public:
    PKGIconViewItem(VLPackage* pkg, QIconView* view);
    ~PKGIconViewItem();
    VLPackage* pkg() const { return m_pkg; }   /* vendor +112 */
private:
    VLPackage* m_pkg;
};

class NK2Config : public Config
{
public:
    NK2Config();
    ~NK2Config();
    void load(const QString& path);   /* void: tails initGroup */
    void write(const QString& name);
    void removeGroup(const QString& name);
    void initGroup();
    int createDir(const QString& path);
    bool groupIsEmpty(const QString& group);

    /* The members below have no dynamic symbols in VLC; their names
     * come from libdms.so, libcas.so and VLC, which export the same
     * class (VLC's copy has the same function sizes as VLC's). Nothing
     * in VLC calls them, but their three groups.clear() calls are why
     * the vendor emits QMap<QString,ConfigGroup>::clear() out of line. */
    NK2Config(const QString& file);
    void removeDefaultGroup();
    void reload();
    QStringList readGroupKeys(const QString& group);
    void setGroup(const QString& gname);
    void removeAllGroup();
};

#include "nk2messagebox.h"

class QListView;
class QListViewItem;
#include <qlistview.h>
#include <qiconview.h>
#include <qglist.h>       /* QGList — tagRubric's item list (8k) */
#include <qpe/config.h>   /* Config — libqpe's config class (NK2Config's base) */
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

class VLCMainWindow;

/* g_pMainWindow and createDefautDir are in main.cpp; m_pSaveFileDlg
 * (below) is in vlcmainwindow.cpp. */
extern VLCMainWindow* g_pMainWindow;
void createDefautDir();

/* ---- NMSaveFileDialog (libnmui, not reconstructed): only the members
 * VLC calls. 268 B; its base is NMQDialog (libnmui's ctor calls
 * NMQDialog(QWidget*, const char*, bool, WFlags, bool)). */
#include <nmqdialog.h>
class NMSaveFileDialog : public NMQDialog
{
public:
    NMSaveFileDialog(QWidget* parent = 0, const char* name = 0,
                     bool modal = FALSE, WFlags f = 0);
    QString cd();
    void    setDir(const QString&);
    void    setNameFilter(const QString&);
    void    changeCaption(const QString&);
    QString GetSaveFileName();

private:
#if !defined(__LP64__) && !defined(_WIN64)
    int m_pad212[14];   /* +212..+267, libnmui's own members */
#else
    QString m_fileToCopy;
    void*   m_ptr216[10];
    bool    m_flags256[3];
    void*   m_ptr260[2];
#endif
};
extern NMSaveFileDialog* m_pSaveFileDlg;

QPixmap vlcLoadPixmap(const QString&);
void    showMainWindow(const char*);
void    execNEPlayer(const char*);
int     isExistsSDCard();
void    addRecentItemToList(QString, QString, QString);

#endif /* VLDEPS_H */