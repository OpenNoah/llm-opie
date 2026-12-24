// Two helpers of the PIM programs (address book, course table, blog).
#ifndef NK2PIMDO_H
#define NK2PIMDO_H

bool PimDiskIsFull();
int NK2PimDelRecInRam( const char *db, const char *table, int oid );

#endif
