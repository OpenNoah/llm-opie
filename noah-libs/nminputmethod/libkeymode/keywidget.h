/*
 * libkeymode.so.1 (NP1501): keyWidget, the candidate bar shared by the input
 * methods that take letters from the hardware keyboard (pinyin, wubi, bihua,
 * bushou, gupinyin, japan, symbol; korea links the library but does not use it).
 *
 * A one-line (mode 0, 320x24 at y 218) or two-line (mode 1, 320x50 at y 190: title,
 * prompt and the ▼/▲ indicator above the candidates) bar. setCandidates() splits a
 * string into single characters (or keeps it whole); nine candidates per page,
 * numbered 0..8 in the two-line bar when the bar is in its selection state
 * (Down sets it, Up clears it). Left/Right page, Escape/F2 hide. Shown and hidden
 * through QCop: QPE/KeyInput hideKeyInput() in, QPE/IMEStatus imeShow(int)/imeHide()
 * out.
 *
 * The library is stripped; the file names are ours.
 */
#ifndef KEYWIDGET_H
#define KEYWIDGET_H

#include <qwidget.h>
#include <qstringlist.h>
#include <qwindowsystem_qws.h>

class keyWidget : public QWidget, public QWSServer::KeyboardFilter
{
    Q_OBJECT
public:
    keyWidget( QWidget *parent = 0, const char *name = 0, WFlags f = 0, int mode = 0 );
    ~keyWidget();

    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );

    void setTitle( QString title );
    void setPromoteString( QString str );
    void setCandidates( QString cands, bool whole );
    int candidateClicked( int index, int *pageStart );

public slots:
    void show();
    void hide();

protected slots:
    void slotReceiveMsg( const QCString &msg, const QByteArray &data );

protected:
    void paintEvent( QPaintEvent * );

    void updateCandidateRegion();
    void leafCandidate( bool next );
    void subCandidatePage();
    void addCandidatePage();
    int splitCandidates();
    void drawTitle();
    void drawPromote();
    void drawCandidates();
    void drawCandidatesChars( int x, int y, int count );
    void drawFunction();

private:
    QString m_title;
    QString m_promote;
    QString m_candidates;
    QStringList m_candList;
    int m_state;                // 1: selection state (numbers shown, clicks accepted)
    int m_mode;                 // 0: one line, 1: two lines
    int m_candCount;
    int m_unused[3];            // never accessed by the vendor's code
    int m_pageStart;
    int m_pageEnd;
    bool m_whole;               // the candidate string is one candidate
    bool m_titleIsLianxiang;    // the title is "联想" (association)
    QString m_lianxiang;
};

#endif
