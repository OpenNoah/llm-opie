/*
 * nmqstylesheet.h: MyNMQStyleSheet, the style sheet MyNMQTextView creates for
 * itself (libNMGui). The library's own MyNMQTextImage is used for <img>, so
 * images are drawn by the renamed rich text code; every other tag goes to
 * MyCDQStyleSheet::tag (libqte). Everything but the moc functions is inline, as
 * in the vendor library (the vtable and tag are emitted with the moc code).
 */
#ifndef MyNMQSTYLESHEET_H
#define MyNMQSTYLESHEET_H

#include "mycdqstylesheet.h"
#include "mynmqrichtext_p.h"

class MyNMQStyleSheet : public MyCDQStyleSheet
{
    Q_OBJECT
public:
    MyNMQStyleSheet( QObject *parent = 0, const char *name = 0 )
        : MyCDQStyleSheet( parent, name ) {}

    MyCDQTextCustomItem *tag( const QString &name, const QMap<QString, QString> &attr,
                          const QString &context, const QMimeSourceFactory &factory,
                          bool emptyTag = FALSE ) const
    {
        static QString s_img = QString::fromLatin1( "img" );
        /* Vendor quirk: built but never compared (<hr> goes to MyCDQStyleSheet::tag,
           which makes libqte's QTextHorizontalLine). */
        static QString s_hr = QString::fromLatin1( "hr" );
        const MyCDQStyleSheetItem *style = item( name );
        if ( !style )
            return 0;
        if ( style->name() == s_img )
            return new MyNMQTextImage( attr, context, factory );
        return MyCDQStyleSheet::tag( name, attr, context, factory, emptyTag );
    }
};

#endif
