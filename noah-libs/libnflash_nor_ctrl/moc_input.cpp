/****************************************************************************
** Input meta object code from reading C++ file 'input.h'
**
** Created: Wed Dec 23 14:05:48 2026
**      by: The Qt MOC ($Id: qt/src/moc/moc.y   2.3.10   edited 2005-01-24 $)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#if !defined(Q_MOC_OUTPUT_REVISION)
#define Q_MOC_OUTPUT_REVISION 9
#elif Q_MOC_OUTPUT_REVISION != 9
#error "Moc format conflict - please regenerate all moc files"
#endif

#include "input.h"
#include <qmetaobject.h>
#include <qapplication.h>
#ifdef QWS
#include <qobjectdict.h>
#endif



const char *Input::className() const
{
    return "Input";
}

QMetaObject *Input::metaObj = 0;

#ifdef QWS
static class Input_metaObj_Unloader {
public:
    ~Input_metaObj_Unloader()
    {
         if ( objectDict )
             objectDict->remove( "Input" );
    }
} Input_metaObj_unloader;
#endif

void Input::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(QWidget::className(), "QWidget") != 0 )
	badSuperclassWarning("Input","QWidget");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString Input::tr(const char* s)
{
    return qApp->translate( "Input", s, 0 );
}

QString Input::tr(const char* s, const char * c)
{
    return qApp->translate( "Input", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* Input::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) QWidget::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    QMetaData::Access *slot_tbl_access = 0;
    metaObj = QMetaObject::new_metaobject(
	"Input", "QWidget",
	0, 0,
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
