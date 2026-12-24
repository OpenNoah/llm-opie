/****************************************************************************
** LmecExtMsg meta object code from reading C++ file 'lmecextmsg.h'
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

#include "lmecextmsg.h"
#include <qmetaobject.h>
#include <qapplication.h>
#ifdef QWS
#include <qobjectdict.h>
#endif



const char *LmecExtMsg::className() const
{
    return "LmecExtMsg";
}

QMetaObject *LmecExtMsg::metaObj = 0;

#ifdef QWS
static class LmecExtMsg_metaObj_Unloader {
public:
    ~LmecExtMsg_metaObj_Unloader()
    {
         if ( objectDict )
             objectDict->remove( "LmecExtMsg" );
    }
} LmecExtMsg_metaObj_unloader;
#endif

void LmecExtMsg::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QObject::className(), "QObject") != 0 )
	badSuperclassWarning("LmecExtMsg","QObject");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString LmecExtMsg::tr(const char* s)
{
    return qApp->translate( "LmecExtMsg", s, 0 );
}

QString LmecExtMsg::tr(const char* s, const char * c)
{
    return qApp->translate( "LmecExtMsg", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* LmecExtMsg::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QObject::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (LmecExtMsg::*m1_t0)(E_NM_DICTNAME&,UINT32&);
    typedef void (QObject::*om1_t0)(E_NM_DICTNAME&,UINT32&);
    m1_t0 v1_0 = &LmecExtMsg::procReceiveMessage;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    QMetaData *slot_tbl = QMetaObject::new_metadata(1);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(1);
    slot_tbl[0].name = "procReceiveMessage(E_NM_DICTNAME&,UINT32&)";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Public;
    metaObj = QMetaObject::new_metaobject(
	"LmecExtMsg", "QObject",
	slot_tbl, 1,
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
