/*
 * NMTurnonLabel -- the label widget of the NM turn-on display (libnmturnon.so.1).
 *
 * Reconstructed from the vendor binary (np1501 lib/libnmturnon.so.1). It is a QLabel
 * (Qt 2.3.10) subclass with the vendor's changes:
 *   - one extra member, a bool at +0xc8 (movie loop flag, see movieStatus);
 *   - a private slot movieStatus(int) (QMovie status hook, connected in setMovie);
 *   - the constructors pass WRepaintNoErase | WMouseNoMask to QFrame.
 * The vendor declares no Q_PROPERTY and no signals (the moc meta-object has 11 slots,
 * 6 public and 5 private, and no properties).
 *
 * Field offsets match the vendor object (sizeof == 0xe8): see the comments below.
 */
#ifndef NM_TURNONLABEL_H
#define NM_TURNONLABEL_H

#include <qframe.h>
#include <qstring.h>

#ifndef QT_NO_LABEL

class QSimpleRichText;
class QLabelPrivate;
class QAccel;
class QMovie;
class QPixmap;

class NMTurnonLabel : public QFrame
{
    Q_OBJECT
    friend class NMTurnonDisplay;	// writes loop (+0xc8) directly, as the vendor does
public:
    NMTurnonLabel( QWidget *parent, const char *name=0, WFlags f=0 );
    NMTurnonLabel( const QString &text, QWidget *parent, const char *name=0,
	    WFlags f=0 );
    NMTurnonLabel( QWidget * buddy, const QString &,
	    QWidget * parent, const char * name=0, WFlags f=0 );
    ~NMTurnonLabel();

    QString	 text()		const	{ return ltext; }
    QPixmap     *pixmap()	const	{ return lpixmap; }
    QMovie      *movie()		const;

    TextFormat textFormat() const;
    void 	 setTextFormat( TextFormat );

    int		 alignment() const	{ return align; }
    virtual void setAlignment( int );
    int		 indent() const		{ return extraMargin; }
    void 	 setIndent( int );

    bool 	 autoResize() const	{ return autoresize; }
    virtual void setAutoResize( bool );
    bool 	hasScaledContents() const;
    void 	setScaledContents( bool );
    QSize	 sizeHint() const;
    QSize	 minimumSizeHint() const;
    QSizePolicy  sizePolicy() const;
    virtual void setBuddy( QWidget * );
    QWidget     *buddy() const;
    void	 setAutoMask(bool);

    int		 heightForWidth(int) const;

public slots:
    virtual void setText( const QString &);
    virtual void setPixmap( const QPixmap & );
    virtual void setMovie( const QMovie & );
    virtual void setNum( int );
    virtual void setNum( double );
    void	 clear();

protected:
    void	 drawContents( QPainter * );
    void	 drawContentsMask( QPainter * );
    void	 fontChange( const QFont & );
    void	 resizeEvent( QResizeEvent* );

private slots:
    void	 acceleratorSlot();
    void	 buddyDied();
    void	 movieUpdated(const QRect&);
    void	 movieResized(const QSize&);
    void	 movieStatus(int);

private:
    void	init();
    void	clearContents();
    void	updateLabel( QSize oldSizeHint );
    QSize	sizeForWidth( int w ) const;
    QString	ltext;			// +0xbc
    QPixmap    *lpixmap;		// +0xc0
    QMovie *	lmovie;			// +0xc4
    bool	loop;			// +0xc8  RE: vendor addition, movie loop flag
    QWidget *	lbuddy;			// +0xcc
    ushort	align;			// +0xd0
    short	extraMargin;		// +0xd2
    uint	autoresize:1;		// +0xd4 bit 0
    uint	scaledcontents :1;	// +0xd4 bit 1
    TextFormat textformat;		// +0xd8
    QSimpleRichText* doc;		// +0xdc
    void updateRichText();
    QAccel *	accel;			// +0xe0
    QLabelPrivate* d;			// +0xe4
};

#endif // QT_NO_LABEL

#endif // NM_TURNONLABEL_H
