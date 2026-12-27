#ifndef DELETEPOINTER_H
#define DELETEPOINTER_H

// RE: the vendor wrote it out; every destructor of the program has it once per child.
#define DELETE(p)       \
    if (p) {            \
        delete p;       \
        p = 0;          \
    }

#endif
