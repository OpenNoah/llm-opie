#ifndef NGIACHOST_H
#define NGIACHOST_H

// The names of ngiac.h on top of a current Giac (2.1.0). Results are those of 2.1.0, which are not in every case
// written like those of the device's 0.8.1. Not here: the vendor's drawing commands and Chinese command names.

#include <signal.h>
#include <stdio.h>
#include <sys/types.h>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "config.h"
#include "giac.h"

// Context 0 of the device's library is one global context. 2.1.0 needs a real one for it.
inline giac::context *hostContext()
{
    static giac::context *c = new giac::context;
    return c;
}
#define DEVICE_CONTEXT hostContext()

namespace giac
{

// What a program prints and the messages of the evaluation are one stream here: all of it is in printforlog.
// Only cctableview.cpp uses the two.
static std::string printforparse;
static std::string printforlog;

}

namespace xcas
{

// As libxcas: an error is the result, as text. reading_file and filename are for files of Xcas, which prg has not.
inline void icas_eval(giac::gen &g, giac::gen &result, int &reading_file, std::string &filename,
                      giac::context *contextptr)
{
    std::ostringstream log;
    std::ostream *before = giac::logptr(contextptr);
    giac::logptr(&log, contextptr);
    reading_file = 0;
    filename = "";
    try {
        giac::gen g1 = giac::approx_mode(contextptr) ? giac::symbolic(giac::at_evalf, g) : g;
        result = giac::eval(g1, giac::eval_level(contextptr), contextptr);
    } catch (std::exception &e) {
        result = giac::string2gen(e.what(), false);
    }
    giac::logptr(before, contextptr);
    giac::printforlog += log.str();
}

}

#endif // NGIACHOST_H
