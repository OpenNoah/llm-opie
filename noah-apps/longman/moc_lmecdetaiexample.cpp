/****************************************************************************
** LmecDetaiExample meta object code from reading C++ file 'lmecdetaiexample.h'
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

#include "lmecdetaiexample.h"
#include <qmetaobject.h>
#include <qapplication.h>
#ifdef QWS
#include <qobjectdict.h>
#endif



const char *LmecDetaiExample::className() const
{
    return "LmecDetaiExample";
}

QMetaObject *LmecDetaiExample::metaObj = 0;

#ifdef QWS
static class LmecDetaiExample_metaObj_Unloader {
public:
    ~LmecDetaiExample_metaObj_Unloader()
    {
         if ( objectDict )
             objectDict->remove( "LmecDetaiExample" );
    }
} LmecDetaiExample_metaObj_unloader;
#endif

void LmecDetaiExample::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(NMQWidget::className(), "NMQWidget") != 0 )
	badSuperclassWarning("LmecDetaiExample","NMQWidget");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString LmecDetaiExample::tr(const char* s)
{
    return qApp->translate( "LmecDetaiExample", s, 0 );
}

QString LmecDetaiExample::tr(const char* s, const char * c)
{
    return qApp->translate( "LmecDetaiExample", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* LmecDetaiExample::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) NMQWidget::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (LmecDetaiExample::*m1_t0)(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod);
    typedef void (QObject::*om1_t0)(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod);
    typedef void (LmecDetaiExample::*m1_t1)();
    typedef void (QObject::*om1_t1)();
    typedef void (LmecDetaiExample::*m1_t2)();
    typedef void (QObject::*om1_t2)();
    typedef void (LmecDetaiExample::*m1_t3)();
    typedef void (QObject::*om1_t3)();
    typedef void (LmecDetaiExample::*m1_t4)();
    typedef void (QObject::*om1_t4)();
    typedef void (LmecDetaiExample::*m1_t5)();
    typedef void (QObject::*om1_t5)();
    typedef void (LmecDetaiExample::*m1_t6)();
    typedef void (QObject::*om1_t6)();
    m1_t0 v1_0 = &LmecDetaiExample::handleTextSelected;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &LmecDetaiExample::procTranslate;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    m1_t2 v1_2 = &LmecDetaiExample::procSelTextSouci;
    om1_t2 ov1_2 = (om1_t2)v1_2;
    m1_t3 v1_3 = &LmecDetaiExample::procSelTextCapture;
    om1_t3 ov1_3 = (om1_t3)v1_3;
    m1_t4 v1_4 = &LmecDetaiExample::procSelTextTTS;
    om1_t4 ov1_4 = (om1_t4)v1_4;
    m1_t5 v1_5 = &LmecDetaiExample::procSelTextTranslate;
    om1_t5 ov1_5 = (om1_t5)v1_5;
    m1_t6 v1_6 = &LmecDetaiExample::procSelTextSouju;
    om1_t6 ov1_6 = (om1_t6)v1_6;
    QMetaData *slot_tbl = QMetaObject::new_metadata(7);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(7);
    slot_tbl[0].name = "handleTextSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Protected;
    slot_tbl[1].name = "procTranslate()";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Protected;
    slot_tbl[2].name = "procSelTextSouci()";
    slot_tbl[2].ptr = (QMember)ov1_2;
    slot_tbl_access[2] = QMetaData::Protected;
    slot_tbl[3].name = "procSelTextCapture()";
    slot_tbl[3].ptr = (QMember)ov1_3;
    slot_tbl_access[3] = QMetaData::Protected;
    slot_tbl[4].name = "procSelTextTTS()";
    slot_tbl[4].ptr = (QMember)ov1_4;
    slot_tbl_access[4] = QMetaData::Protected;
    slot_tbl[5].name = "procSelTextTranslate()";
    slot_tbl[5].ptr = (QMember)ov1_5;
    slot_tbl_access[5] = QMetaData::Protected;
    slot_tbl[6].name = "procSelTextSouju()";
    slot_tbl[6].ptr = (QMember)ov1_6;
    slot_tbl_access[6] = QMetaData::Protected;
    metaObj = QMetaObject::new_metaobject(
	"LmecDetaiExample", "NMQWidget",
	slot_tbl, 7,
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
