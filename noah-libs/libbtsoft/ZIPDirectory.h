// ZIPDirectory: the search index inside a book pack as a (read-only) CLucene directory. The
// index has two files, "_0.cfs" and "segments"; their places are in the pack's last 20 bytes.
//
// Reconstructed from libbtsoft.so.

#ifndef _lucene_store_ZIPDirectory_
#define _lucene_store_ZIPDirectory_

#include <stdio.h>
#include <map>
#include <string>
#include "CLucene/store/Directory.h"
#include "CLucene/store/InputStream.h"
#include "CLucene/store/OutputStream.h"
#include "CLucene/store/Lock.h"

CL_NS_DEF(store)

// The place of a file.
struct data {
    int offset;
    int size;
    data(int o, int s) : offset(o), size(s) {}
};

class ZIPDirectory : public Directory
{
    // Locking and writing: stubs.
    class ZIPLock : public LuceneLock {
    public:
        bool obtain() { return true; }
        void release() {}
        bool isLocked() { return true; }
        TCHAR *toString() { return NULL; }
    };

    class ZIPIndexOutput : public OutputStream {
    protected:
        void flushBuffer(const uint8_t *b, const int32_t len) {}
    public:
        int64_t Length() { return 0; }
    };

    class ZIPIndexInput : public BufferedIndexInput {
        char path[256];
        FILE *file;
        int offset;
    protected:
        ZIPIndexInput(ZIPIndexInput &clone);
        void readInternal(uint8_t *b, const int32_t offset, const int32_t len);
        void seekInternal(const int64_t pos);
    public:
        ZIPIndexInput(char *path, int offset, int size);
        ~ZIPIndexInput();
        InputStream *clone();
        void close();
    };

    char path[256];
    mutable std::map<std::string, data> files;

public:
    ZIPDirectory(char *path);

    char **list() const;
    bool fileExists(const char *name) const;
    int64_t fileModified(const char *name) const;
    int64_t fileLength(const char *name) const;
    InputStream *openFile(const char *name);

    void touchFile(const char *name) {}
    void deleteFile(const char *name, const bool throwError = true) {}
    void renameFile(const char *from, const char *to) {}
    OutputStream *createFile(const char *name) { return _CLNEW ZIPIndexOutput(); }
    LuceneLock *makeLock(const char *name) { return _CLNEW ZIPLock(); }
    void close();
};

CL_NS_END

#endif // _lucene_store_ZIPDirectory_
