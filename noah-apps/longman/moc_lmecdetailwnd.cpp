/****************************************************************************
** LmecDetailWnd meta object code from reading C++ file 'lmecdetailwnd.h'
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

#include "lmecdetailwnd.h"
#include <qmetaobject.h>
#include <qapplication.h>
#ifdef QWS
#include <qobjectdict.h>
#endif



const char *LmecDetailWnd::className() const
{
    return "LmecDetailWnd";
}

QMetaObject *LmecDetailWnd::metaObj = 0;

#ifdef QWS
static class LmecDetailWnd_metaObj_Unloader {
public:
    ~LmecDetailWnd_metaObj_Unloader()
    {
         if ( objectDict )
             objectDict->remove( "LmecDetailWnd" );
    }
} LmecDetailWnd_metaObj_unloader;
#endif

void LmecDetailWnd::initMetaObject()
{
    if ( metaObj )
	return;
    if ( qstrcmp(NMQWidget::className(), "NMQWidget") != 0 )
	badSuperclassWarning("LmecDetailWnd","NMQWidget");
    (void) staticMetaObject();
}

#ifndef QT_NO_TRANSLATION

QString LmecDetailWnd::tr(const char* s)
{
    return qApp->translate( "LmecDetailWnd", s, 0 );
}

QString LmecDetailWnd::tr(const char* s, const char * c)
{
    return qApp->translate( "LmecDetailWnd", s, c );
}

#endif // QT_NO_TRANSLATION

QMetaObject* LmecDetailWnd::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    (void) NMQWidget::staticMetaObject();
#ifndef QT_NO_PROPERTIES
#endif // QT_NO_PROPERTIES
    typedef void (LmecDetailWnd::*m1_t0)(QCloseEvent*);
    typedef void (QObject::*om1_t0)(QCloseEvent*);
    typedef void (LmecDetailWnd::*m1_t1)(unsigned int);
    typedef void (QObject::*om1_t1)(unsigned int);
    typedef void (LmecDetailWnd::*m1_t2)();
    typedef void (QObject::*om1_t2)();
    typedef void (LmecDetailWnd::*m1_t3)();
    typedef void (QObject::*om1_t3)();
    typedef void (LmecDetailWnd::*m1_t4)();
    typedef void (QObject::*om1_t4)();
    typedef void (LmecDetailWnd::*m1_t5)(E_ButtonFlag,E_ButtonClickState);
    typedef void (QObject::*om1_t5)(E_ButtonFlag,E_ButtonClickState);
    typedef void (LmecDetailWnd::*m1_t6)(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod);
    typedef void (QObject::*om1_t6)(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod);
    typedef void (LmecDetailWnd::*m1_t7)();
    typedef void (QObject::*om1_t7)();
    typedef void (LmecDetailWnd::*m1_t8)();
    typedef void (QObject::*om1_t8)();
    typedef void (LmecDetailWnd::*m1_t9)();
    typedef void (QObject::*om1_t9)();
    typedef void (LmecDetailWnd::*m1_t10)();
    typedef void (QObject::*om1_t10)();
    typedef void (LmecDetailWnd::*m1_t11)();
    typedef void (QObject::*om1_t11)();
    typedef void (LmecDetailWnd::*m1_t12)();
    typedef void (QObject::*om1_t12)();
    typedef void (LmecDetailWnd::*m1_t13)();
    typedef void (QObject::*om1_t13)();
    typedef void (LmecDetailWnd::*m1_t14)();
    typedef void (QObject::*om1_t14)();
    typedef void (LmecDetailWnd::*m1_t15)();
    typedef void (QObject::*om1_t15)();
    typedef void (LmecDetailWnd::*m1_t16)();
    typedef void (QObject::*om1_t16)();
    typedef void (LmecDetailWnd::*m1_t17)();
    typedef void (QObject::*om1_t17)();
    typedef void (LmecDetailWnd::*m1_t18)();
    typedef void (QObject::*om1_t18)();
    typedef bool (LmecDetailWnd::*m1_t19)();
    typedef bool (QObject::*om1_t19)();
    typedef void (LmecDetailWnd::*m1_t20)();
    typedef void (QObject::*om1_t20)();
    typedef void (LmecDetailWnd::*m1_t21)();
    typedef void (QObject::*om1_t21)();
    typedef void (LmecDetailWnd::*m1_t22)();
    typedef void (QObject::*om1_t22)();
    typedef void (LmecDetailWnd::*m1_t23)();
    typedef void (QObject::*om1_t23)();
    m1_t0 v1_0 = &LmecDetailWnd::closeEvent;
    om1_t0 ov1_0 = (om1_t0)v1_0;
    m1_t1 v1_1 = &LmecDetailWnd::ImageClicked;
    om1_t1 ov1_1 = (om1_t1)v1_1;
    m1_t2 v1_2 = &LmecDetailWnd::lastButtonClicked;
    om1_t2 ov1_2 = (om1_t2)v1_2;
    m1_t3 v1_3 = &LmecDetailWnd::nextButtonClicked;
    om1_t3 ov1_3 = (om1_t3)v1_3;
    m1_t4 v1_4 = &LmecDetailWnd::magButtonClicked;
    om1_t4 ov1_4 = (om1_t4)v1_4;
    m1_t5 v1_5 = &LmecDetailWnd::procButtonClicked;
    om1_t5 ov1_5 = (om1_t5)v1_5;
    m1_t6 v1_6 = &LmecDetailWnd::handleTextSelected;
    om1_t6 ov1_6 = (om1_t6)v1_6;
    m1_t7 v1_7 = &LmecDetailWnd::procSoundPressed;
    om1_t7 ov1_7 = (om1_t7)v1_7;
    m1_t8 v1_8 = &LmecDetailWnd::procTtsPressed;
    om1_t8 ov1_8 = (om1_t8)v1_8;
    m1_t9 v1_9 = &LmecDetailWnd::procRepeatPressed;
    om1_t9 ov1_9 = (om1_t9)v1_9;
    m1_t10 v1_10 = &LmecDetailWnd::procFollowPressed;
    om1_t10 ov1_10 = (om1_t10)v1_10;
    m1_t11 v1_11 = &LmecDetailWnd::procTranslate;
    om1_t11 ov1_11 = (om1_t11)v1_11;
    m1_t12 v1_12 = &LmecDetailWnd::procUninitSound;
    om1_t12 ov1_12 = (om1_t12)v1_12;
    m1_t13 v1_13 = &LmecDetailWnd::procSelTextSouci;
    om1_t13 ov1_13 = (om1_t13)v1_13;
    m1_t14 v1_14 = &LmecDetailWnd::procSelTextCapture;
    om1_t14 ov1_14 = (om1_t14)v1_14;
    m1_t15 v1_15 = &LmecDetailWnd::procSelTextTTS;
    om1_t15 ov1_15 = (om1_t15)v1_15;
    m1_t16 v1_16 = &LmecDetailWnd::procSelTextTranslate;
    om1_t16 ov1_16 = (om1_t16)v1_16;
    m1_t17 v1_17 = &LmecDetailWnd::procSelTextSouju;
    om1_t17 ov1_17 = (om1_t17)v1_17;
    m1_t18 v1_18 = &LmecDetailWnd::preProImageClicked;
    om1_t18 ov1_18 = (om1_t18)v1_18;
    m1_t19 v1_19 = &LmecDetailWnd::isExtendExist;
    om1_t19 ov1_19 = (om1_t19)v1_19;
    m1_t20 v1_20 = &LmecDetailWnd::extendStardy;
    om1_t20 ov1_20 = (om1_t20)v1_20;
    m1_t21 v1_21 = &LmecDetailWnd::stopTTS;
    om1_t21 ov1_21 = (om1_t21)v1_21;
    m1_t22 v1_22 = &LmecDetailWnd::autoScreen;
    om1_t22 ov1_22 = (om1_t22)v1_22;
    m1_t23 v1_23 = &LmecDetailWnd::stopSound;
    om1_t23 ov1_23 = (om1_t23)v1_23;
    QMetaData *slot_tbl = QMetaObject::new_metadata(24);
    QMetaData::Access *slot_tbl_access = QMetaObject::new_metaaccess(24);
    slot_tbl[0].name = "closeEvent(QCloseEvent*)";
    slot_tbl[0].ptr = (QMember)ov1_0;
    slot_tbl_access[0] = QMetaData::Protected;
    slot_tbl[1].name = "ImageClicked(unsigned int)";
    slot_tbl[1].ptr = (QMember)ov1_1;
    slot_tbl_access[1] = QMetaData::Protected;
    slot_tbl[2].name = "lastButtonClicked()";
    slot_tbl[2].ptr = (QMember)ov1_2;
    slot_tbl_access[2] = QMetaData::Protected;
    slot_tbl[3].name = "nextButtonClicked()";
    slot_tbl[3].ptr = (QMember)ov1_3;
    slot_tbl_access[3] = QMetaData::Protected;
    slot_tbl[4].name = "magButtonClicked()";
    slot_tbl[4].ptr = (QMember)ov1_4;
    slot_tbl_access[4] = QMetaData::Protected;
    slot_tbl[5].name = "procButtonClicked(E_ButtonFlag,E_ButtonClickState)";
    slot_tbl[5].ptr = (QMember)ov1_5;
    slot_tbl_access[5] = QMetaData::Protected;
    slot_tbl[6].name = "handleTextSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)";
    slot_tbl[6].ptr = (QMember)ov1_6;
    slot_tbl_access[6] = QMetaData::Protected;
    slot_tbl[7].name = "procSoundPressed()";
    slot_tbl[7].ptr = (QMember)ov1_7;
    slot_tbl_access[7] = QMetaData::Protected;
    slot_tbl[8].name = "procTtsPressed()";
    slot_tbl[8].ptr = (QMember)ov1_8;
    slot_tbl_access[8] = QMetaData::Protected;
    slot_tbl[9].name = "procRepeatPressed()";
    slot_tbl[9].ptr = (QMember)ov1_9;
    slot_tbl_access[9] = QMetaData::Protected;
    slot_tbl[10].name = "procFollowPressed()";
    slot_tbl[10].ptr = (QMember)ov1_10;
    slot_tbl_access[10] = QMetaData::Protected;
    slot_tbl[11].name = "procTranslate()";
    slot_tbl[11].ptr = (QMember)ov1_11;
    slot_tbl_access[11] = QMetaData::Protected;
    slot_tbl[12].name = "procUninitSound()";
    slot_tbl[12].ptr = (QMember)ov1_12;
    slot_tbl_access[12] = QMetaData::Protected;
    slot_tbl[13].name = "procSelTextSouci()";
    slot_tbl[13].ptr = (QMember)ov1_13;
    slot_tbl_access[13] = QMetaData::Protected;
    slot_tbl[14].name = "procSelTextCapture()";
    slot_tbl[14].ptr = (QMember)ov1_14;
    slot_tbl_access[14] = QMetaData::Protected;
    slot_tbl[15].name = "procSelTextTTS()";
    slot_tbl[15].ptr = (QMember)ov1_15;
    slot_tbl_access[15] = QMetaData::Protected;
    slot_tbl[16].name = "procSelTextTranslate()";
    slot_tbl[16].ptr = (QMember)ov1_16;
    slot_tbl_access[16] = QMetaData::Protected;
    slot_tbl[17].name = "procSelTextSouju()";
    slot_tbl[17].ptr = (QMember)ov1_17;
    slot_tbl_access[17] = QMetaData::Protected;
    slot_tbl[18].name = "preProImageClicked()";
    slot_tbl[18].ptr = (QMember)ov1_18;
    slot_tbl_access[18] = QMetaData::Protected;
    slot_tbl[19].name = "isExtendExist()";
    slot_tbl[19].ptr = (QMember)ov1_19;
    slot_tbl_access[19] = QMetaData::Protected;
    slot_tbl[20].name = "extendStardy()";
    slot_tbl[20].ptr = (QMember)ov1_20;
    slot_tbl_access[20] = QMetaData::Protected;
    slot_tbl[21].name = "stopTTS()";
    slot_tbl[21].ptr = (QMember)ov1_21;
    slot_tbl_access[21] = QMetaData::Protected;
    slot_tbl[22].name = "autoScreen()";
    slot_tbl[22].ptr = (QMember)ov1_22;
    slot_tbl_access[22] = QMetaData::Protected;
    slot_tbl[23].name = "stopSound()";
    slot_tbl[23].ptr = (QMember)ov1_23;
    slot_tbl_access[23] = QMetaData::Protected;
    typedef void (LmecDetailWnd::*m2_t0)();
    typedef void (QObject::*om2_t0)();
    m2_t0 v2_0 = &LmecDetailWnd::clicked;
    om2_t0 ov2_0 = (om2_t0)v2_0;
    QMetaData *signal_tbl = QMetaObject::new_metadata(1);
    signal_tbl[0].name = "clicked()";
    signal_tbl[0].ptr = (QMember)ov2_0;
    metaObj = QMetaObject::new_metaobject(
	"LmecDetailWnd", "NMQWidget",
	slot_tbl, 24,
	signal_tbl, 1,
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

// SIGNAL clicked
void LmecDetailWnd::clicked()
{
    activate_signal( "clicked()" );
}
