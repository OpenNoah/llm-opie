// Host builds: the pages of a list have as many rows as the window has place for.
#ifndef DSROWS_H
#define DSROWS_H

#include <vector>
#include <qfontmetrics.h>
#include <qlistview.h>
#include <qstring.h>
#include "dsicons.h"

inline int dsRows( const QListView *list )
{
    // a row: the picture (18) or the text, with the margins
    const int row = QMAX( list->fontMetrics().height() + 2 * list->itemMargin(), 24 );
    return QMAX( list->height() / row, DS_PAGE_ROWS );
}

// Divides the files over pages of another length; page: the one with the same first file.
inline void dsRepage( std::vector<std::vector<QString> > &pages, unsigned rows, int &page )
{
    std::vector<QString> all;
    unsigned first = 0;
    for ( unsigned i = 0; i < pages.size(); i++ ) {
        if ( (int)i == page )
            first = all.size();
        all.insert( all.end(), pages[i].begin(), pages[i].end() );
    }
    pages.clear();
    for ( unsigned i = 0; i < all.size(); i += rows )
        pages.push_back( std::vector<QString>( all.begin() + i, all.begin() + QMIN( i + rows, all.size() ) ) );
    page = first / rows;
}

#endif
