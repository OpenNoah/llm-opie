/****************************************************************************
** LmecPropertyWnd meta object code from reading C++ file 'lmecpropertywnd.h'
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

#include "lmecpropertywnd.h"
#include <qmetaobject.h>
#include <qapplication.h>
#ifdef QWS
#include <qobjectdict.h>
#endif



const char *LmecPropertyWnd::className() const
{
    return "LmecPropertyWnd";
}

QMetaObject *LmecPropertyWnd::metaObj = 0;

#ifdef QWS
static class LmecPropertyWnd_metaObj_Unloader {
public:
    ~LmecPropertyWnd_metaObj_Unloader()
    {
         if ( objectDict )
             objectDict->remove( "LmecPropertyWnd" );
    }
} LmecPropertyWnd_metaObj_unloader;
#endif

void LmecPropertyWnd::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(NMQWidget::className(), "NMQWidget") != 0 )
	badSuperclassWarning("LmecPropertyWnd","NMQWidget");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString LmecPropertyWnd::tr(const char* s)
{
    return qApp->translate( "LmecPropertyWnd", s, 0 );
}

QString LmecPropertyWnd::tr(const char* s, const char * c)
{
    return qApp->translate( "LmecPropertyWnd", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* LmecPropertyWnd::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) NMQWidget::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (LmecPropertyWnd::*m1_t0)(QListBoxItem*);
    typedef void (QObject::*om1_t0)(QListBoxItem*);
    m1_t0 v1_0 = &LmecPropertyWnd::procWordListClicked;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    QMetaData *slot_tbl = QMetaObject::new_metadata(1);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(1);
    slot_tbl[0].name = "procWordListClicked(QListBoxItem*)";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Protected;
    metaObj = QMetaObject::new_metaobject(
	"LmecPropertyWnd", "NMQWidget",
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
