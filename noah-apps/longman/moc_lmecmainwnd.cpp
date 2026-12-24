/****************************************************************************
** LmecMainWnd meta object code from reading C++ file 'lmecmainwnd.h'
**
** Created: Wed Dec 23 02:57:03 2026
**      by: The Qt MOC ($Id: qt/src/moc/moc.y   2.3.10   edited 2005-01-24 $)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#if !defined(Q_MOC_OUTPUT_REVISION)
#define Q_MOC_OUTPUT_REVISION 9
#elif Q_MOC_OUTPUT_REVISION != 9
#error "Moc format conflict - please regenerate all moc files"
#endif

#include "lmecmainwnd.h"
#include <qmetaobject.h>
#include <qapplication.h>
#ifdef QWS
#include <qobjectdict.h>
#endif



const char *LmecMainWnd::className() const
{
    return "LmecMainWnd";
}

QMetaObject *LmecMainWnd::metaObj = 0;

#ifdef QWS
static class LmecMainWnd_metaObj_Unloader {
public:
    ~LmecMainWnd_metaObj_Unloader()
    {
         if ( objectDict )
             objectDict->remove( "LmecMainWnd" );
    }
} LmecMainWnd_metaObj_unloader;
#endif

void LmecMainWnd::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(NMQWidget::className(), "NMQWidget") != 0 )
	badSuperclassWarning("LmecMainWnd","NMQWidget");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString LmecMainWnd::tr(const char* s)
{
    return qApp->translate( "LmecMainWnd", s, 0 );
}

QString LmecMainWnd::tr(const char* s, const char * c)
{
    return qApp->translate( "LmecMainWnd", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* LmecMainWnd::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) NMQWidget::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (LmecMainWnd::*m1_t0)(QCloseEvent*);
    typedef void (QObject::*om1_t0)(QCloseEvent*);
    typedef void (LmecMainWnd::*m1_t1)(const QString&);
    typedef void (QObject::*om1_t1)(const QString&);
    typedef void (LmecMainWnd::*m1_t2)(E_MainfunFlag);
    typedef void (QObject::*om1_t2)(E_MainfunFlag);
    m1_t0 v1_0 = &LmecMainWnd::closeEvent;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &LmecMainWnd::inputChanged;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    m1_t2 v1_2 = &LmecMainWnd::procMainEntryClicked;
    om1_t2 ov1_2 = (om1_t2)v1_2;
    QMetaData *slot_tbl = QMetaObject::new_metadata(3);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(3);
    slot_tbl[0].name = "closeEvent(QCloseEvent*)";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Protected;
    slot_tbl[1].name = "inputChanged(const QString&)";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Protected;
    slot_tbl[2].name = "procMainEntryClicked(E_MainfunFlag)";
    slot_tbl[2].ptr = (QMember)ov1_2;
    slot_tbl_access[2] = QMetaData::Protected;
    metaObj = QMetaObject::new_metaobject(
	"LmecMainWnd", "NMQWidget",
	slot_tbl, 3,
	0, 0,
#ifndef QT_NO_PROPERTIES
	0, 0,
	0, 0,
#endif // QT_NO_PROPERTIES
	0, 0 );
    metaObj->set_slot_access( slot_tbl_access );
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    return metaObj;
}
