/*
 * nmqstylesheet.h: NMQStyleSheet, the style sheet NMQTextView creates for
 * itself (libNMGui). The library's own NMQTextImage is used for <img>, so
 * images are drawn by the renamed rich text code; every other tag goes to
 * QStyleSheet::tag (libqte). Everything but the moc functions is inline, as
 * in the vendor library (the vtable and tag are emitted with the moc code).
 */
#ifndef NMQSTYLESHEET_H
#define NMQSTYLESHEET_H

#include <qstylesheet.h>
#include "nmqrichtext_p.h"

class NMQStyleSheet : public QStyleSheet
{
    Q_OBJECT
public:
    NMQStyleSheet( QObject *parent = 0, const char *name = 0 )
        : QStyleSheet( parent, name ) {}

    QTextCustomItem *tag( const QString &name, const QMap<QString, QString> &attr,
                          const QString &context, const QMimeSourceFactory &factory,
                          bool emptyTag = FALSE ) const
    {
        static QString s_img = QString::fromLatin1( "img" );
        /* Vendor quirk: built but never compared (<hr> goes to QStyleSheet::tag,
           which makes libqte's QTextHorizontalLine). */
        static QString s_hr = QString::fromLatin1( "hr" );
        const QStyleSheetItem *style = item( name );
        if ( !style )
            return 0;
        if ( style->name() == s_img )
            return new NMQTextImage( attr, context, factory );
        return QStyleSheet::tag( name, attr, context, factory, emptyTag );
    }
};

#endif
