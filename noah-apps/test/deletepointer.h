#ifndef DELETEPOINTER_H
#define DELETEPOINTER_H

#ifdef NOAH_HOST_PORT
// Parents delete all of these. The vendor's order deletes some twice: buttons after their group,
// layouts after the one they are in.
#define DELETE(p)
#else
// RE: the vendor wrote it out; every destructor of the program has it once per child.
#define DELETE(p)       \
    if (p) {            \
        delete p;       \
        p = 0;          \
    }
#endif

#endif
