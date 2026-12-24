/*
 * zjgsglobal.h: what the windows of zjgs share.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef ZJGSGLOBAL_H
#define ZJGSGLOBAL_H

#include <vector>
#include <qstring.h>

extern QString g_ZJGS_Opie;             /* $OPIEDIR */
extern QString g_ZJGS_Opie_Pic_Path;
extern QString g_ZJGS_Opie_Data_Path;
extern bool g_ZJGS_bQueryFlag;          /* started with -DQ; never read (vendor) */
extern bool g_bCanTTSSpeak;

/* The groups of the sentences saved by the user, up to ten sentences each. */
extern std::vector<QString> strTSentence;

/* Position of the last item, the punctuation at the end. */
#define POS_END 1001

/* The path of a picture. */
QString so_qembed_findData(QString name);

/* A character of a string, 0 behind its end. The vendor reads the bytes, for a string
   of one character past its buffer. */
#ifdef __mips__
#define CHAR_AT(s, n) s.latin1()[n]
#else
#define CHAR_AT(s, n) ((const QString &)s).at(n).latin1()
#endif

#define DELETE_PTR(p) if (p) { delete p; p = 0; }

#endif
