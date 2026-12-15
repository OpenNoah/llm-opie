/*
 * E_TreatType -- the change kind carried by the file-change signals of the rmanager file
 * views (NMFileSearch::fileChanged, NMSearchResult/NMResultView). The vendor's mangled names
 * use the tag name tagTreatType; the signal strings use the typedef E_TreatType.
 *
 * Values 1 and 2 are the cut and copy operations (NMResultView::cut/copy emit them).
 */
#ifndef NMTREATTYPE_H
#define NMTREATTYPE_H

typedef enum tagTreatType {
    TreatCut  = 1,      // value 1: the first selected item is cut (NMResultView::cut)
    TreatCopy = 2       // value 2: the first selected item is copied (NMResultView::copy)
} E_TreatType;

#endif /* NMTREATTYPE_H */
