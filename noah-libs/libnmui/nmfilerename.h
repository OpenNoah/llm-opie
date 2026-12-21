/*
 * nmfilerename.h -- libnmui's rename dialog (NMFileRename).
 *
 * Follows the vendor's 2007 SDK header (noahmobile/nmfilerename.h) where the 2010 library
 * agrees with it. Differences in the library: paintEvent is overridden, clickedOk() is a
 * public slot, and the members are fewer (sizeof 228, from operator new in
 * NMFileView::rename): line edit +216, OK button +220, a QString at +224.
 */

#ifndef _NMFILERENAME_H_
#define _NMFILERENAME_H_

#include <qpainter.h>
#include <qpushbutton.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qlayout.h>
#include <nmqdialog.h>

#define NM_Default_Line_Height 19

class NMFileRename : public NMQDialog
{
	Q_OBJECT
public :
	NMFileRename(QWidget * parent=0, const char * name=0, bool modal=FALSE, WFlags f=0 );
	~NMFileRename();

	virtual void setText ( const QString & );
	void selectAll ();
	QString text () const;

protected:
	void closeEvent ( QCloseEvent * );
	void paintEvent ( QPaintEvent * );

public slots :
	void clickedOk();
signals :
	void lostFocus();
private :
	void            *m_unknown212;          // +212 RE: no function seen using it yet
	QLineEdit       *m_pLineEdit;           // +216
	QPushButton     *okButton;              // +220
	QString          m_oldText;             // +224 the text given to setText() (the old
	                                        // name; clickedOk compares extensions). Name guessed.
};

#endif
