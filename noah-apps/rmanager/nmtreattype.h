/*
 * E_TreatType -- the change kind carried by the file-change signals of the rmanager file
 * views (NMFileSearch::fileChanged, NMSearchResult/NMResultView). The vendor's mangled names
 * use the tag name tagTreatType; the signal strings use the typedef E_TreatType.
 *
 * RE: only the values 1 and 2 are observed (fileChanged(this,1,..) and (this,2,..)); the
 * meanings of the names below are assumed.
 */
#ifndef NMTREATTYPE_H
#define NMTREATTYPE_H

typedef enum tagTreatType {
    TreatCreated = 1,   // RE: value 1 observed
    TreatRemoved = 2    // RE: value 2 observed
} E_TreatType;

#endif /* NMTREATTYPE_H */
