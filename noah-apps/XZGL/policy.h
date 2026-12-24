/*
 * policy.h: the start of XZGL and its paths. Names of the files are ours.
 */
#ifndef POLICY_H
#define POLICY_H

#include <qstring.h>

class QPEApplication;

extern QString PICSPATH;    /* $OPIEDIR */
extern QString OPIEDIR;     /* the same */
extern QString ICONPATH;
extern QString DATAPATH;    /* the data file */

void write_policy(QPEApplication &a);

#endif
