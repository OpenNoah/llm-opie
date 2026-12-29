#ifndef NGIACHOST_H
#define NGIACHOST_H

// The names of ngiac.h on top of a current Giac (2.1.0). Results are those of 2.1.0, which are not in every case
// written like those of the device's 0.8.1. Not here: the vendor's drawing commands and Chinese command names.

#include <ctype.h>
#include <signal.h>
#include <stdio.h>
#include <sys/types.h>
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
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

// Interrupts Giac after a minute. Its own time limit is not looked at in loops, only this flag is.
class HostLimit
{
public:
    HostLimit() : m_done(false), m_thread(&HostLimit::wait, this) {}
    ~HostLimit()
    {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_done = true;
        }
        m_end.notify_one();
        m_thread.join();
        giac::ctrl_c = giac::interrupted = false;
    }

private:
    void wait()
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        std::chrono::milliseconds time(60000);
        while (!m_end.wait_for(lock, time, [this] { return m_done; })) {
            giac::ctrl_c = giac::interrupted = true;    // Giac clears it, and the levels above would go on
            time = std::chrono::milliseconds(1);
        }
    }

    bool                    m_done;
    std::mutex              m_mutex;
    std::condition_variable m_end;
    std::thread             m_thread;       // the last: it uses the others
};

// "2f(3)" is 2*f(3) for the device's Giac, and the vendor's examples have it. 2.1.0 calls "2f" as a function. Not after
// "/" and "^", where the sign would change more than that, and not inside of texts.
inline std::string hostQuestion(const std::string &s)
{
    std::string result;
    char before = 0;                            // the last one that is no blank
    bool text = false;
    for (size_t i = 0; i < s.size(); ) {
        const unsigned char c = s[i];
        if (c == '"')
            text = !text;
        const bool word = isalnum(c) || c == '_' || c == '.' || c >= 0x80;
        if (text || !word) {
            if (c != ' ')
                before = c;
            result += s[i++];
            continue;
        }
        size_t end = i;                         // of the number and of the name behind it
        while (end < s.size() && (isdigit((unsigned char)s[end]) || s[end] == '.'))
            end++;
        const size_t number = end - i;
        while (end < s.size() && (isalnum((unsigned char)s[end]) || s[end] == '_' || (s[end] & 0x80)))
            end++;
        result += s.substr(i, number);
        if (number && end > i + number && end < s.size() && s[end] == '(' && before != '/' && before != '^')
            result += '*';
        result += s.substr(i + number, end - i - number);
        before = 'a';
        if (end == i)
            end++;
        i = end;
    }
    return result;
}

// The question to its result, both for the history, and the result as text. Whatever Giac throws, also while it reads or
// writes, becomes the text. The vendor's wait dialog means to end after three minutes, but its timer does not run
// during the calculation.
inline std::string hostCalculate(const char *question, giac::gen &g, giac::gen &result)
{
    std::string shown;
    giac::ctrl_c = giac::interrupted = false;
    giac::debug_struct *calls = giac::debug_ptr(DEVICE_CONTEXT);
    calls->sst_at_stack.clear();                // an error leaves the calls it was in, and they count
    calls->current_instruction_stack.clear();
    calls->args_stack.clear();
    HostLimit limit;
    try {
        int reading;
        std::string file;
        g = giac::gen(hostQuestion(question ? question : ""), DEVICE_CONTEXT);
        xcas::icas_eval(g, result, reading, file, DEVICE_CONTEXT);
        shown = result.print(DEVICE_CONTEXT);
    } catch (std::exception &e) {
        shown = e.what();
        result = giac::string2gen(shown, false);
    }
    return shown;
}

#endif // NGIACHOST_H
