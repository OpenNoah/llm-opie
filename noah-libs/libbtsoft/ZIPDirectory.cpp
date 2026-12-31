// ZIPDirectory: see ZIPDirectory.h.

#include "CLucene/StdHeader.h"
#include "ZIPDirectory.h"
#include "CLucene/util/VoidMap.h"
#include "CLucene/util/VoidList.h"
#include "CLucene/util/Misc.h"

CL_NS_USE(util)
CL_NS_DEF(store)

// The end of a pack: offset and size of _0.cfs, offset and size of segments, index size.
ZIPDirectory::ZIPDirectory(char *path)
{
    strcpy(this->path, path);
    int offset = 0;
    int size = 0;
    std::string segments("segments");
    std::string cfs("_0.cfs");
    FILE *f = fopen(this->path, "rb");
    fseek(f, -20, SEEK_END);
    fread(&offset, 4, 1, f);
    fread(&size, 4, 1, f);
    files.insert(std::pair<std::string, data>(cfs, data(offset, size)));
    fread(&offset, 4, 1, f);
    fread(&size, 4, 1, f);
    files.insert(std::pair<std::string, data>(segments, data(offset, size)));
    fclose(f);
}

char **ZIPDirectory::list() const
{
    CLVector<char *> names;
    std::map<std::string, data>::iterator it = files.begin();
    while (it != files.end()) {
        names.push_back(lucenestrdup(it->first.c_str()));
        it++;
    }
    int n = names.size();
    char **ret = _CL_NEWARRAY(char *, n + 1);
    for (int i = 0; i < n; i++)
        ret[i] = names[i];
    ret[n] = NULL;
    return ret;
}

bool ZIPDirectory::fileExists(const char *name) const
{
    std::map<std::string, data>::iterator it = files.find(name);
    return it != files.end();
}

int64_t ZIPDirectory::fileModified(const char *name) const
{
    return Misc::currentTimeMillis();
}

int64_t ZIPDirectory::fileLength(const char *name) const
{
    std::map<std::string, data>::iterator it = files.find(name);
    if (it != files.end())
        return it->second.size;
    return 0;
}

// Residual: operand order of one compare.
InputStream *ZIPDirectory::openFile(const char *name)
{
    if (!fileExists(name))
        _CLTHROWA(CL_ERR_IO, "require index file not found in zip");
    std::map<std::string, data>::iterator it = files.find(name);
    if (it != files.end())
        return _CLNEW ZIPIndexInput(path, it->second.offset, it->second.size);
    // not reached
#ifndef __mips__
    return NULL;
#endif
}

void ZIPDirectory::close()
{
}

ZIPDirectory::ZIPIndexInput::ZIPIndexInput(char *path, int offset, int size)
{
    this->offset = offset;
    strcpy(this->path, path);
    file = fopen(this->path, "rb");
    if (!file)
        _CLTHROWA(CL_ERR_IO, "Open File Failed");
    _length = size;
    fseek(file, this->offset, SEEK_SET);
}

ZIPDirectory::ZIPIndexInput::ZIPIndexInput(ZIPIndexInput &clone)
    : BufferedIndexInput(clone)
{
    strcpy(path, clone.path);
    file = fopen(path, "rb");
    if (!file)
        _CLTHROWA(CL_ERR_IO, "Open File Failed");
    _length = clone._length;
    offset = clone.offset;
    fseek(file, offset, SEEK_SET);
}

ZIPDirectory::ZIPIndexInput::~ZIPIndexInput()
{
    close();
}

InputStream *ZIPDirectory::ZIPIndexInput::clone()
{
    return _CLNEW ZIPIndexInput(*this);
}

// The file is not set to 0: close() and then delete closes it twice (CompoundFileReader is
// changed to only delete).
void ZIPDirectory::ZIPIndexInput::close()
{
    InputStream::close();           // not BufferedIndexInput's: the buffer stays
    if (file)
        fclose(file);
}

void ZIPDirectory::ZIPIndexInput::readInternal(uint8_t *b, const int32_t offset, const int32_t len)
{
    // One item of len bytes: a short read gives 0.
    bufferLength = len * fread(b + offset, len, 1, file);
    if (bufferLength == 0)
        _CLTHROWA(CL_ERR_IO, "read past EOF");
    if (bufferLength == -1)
        _CLTHROWA(CL_ERR_IO, "read error");
}

void ZIPDirectory::ZIPIndexInput::seekInternal(const int64_t pos)
{
    if (fseek(file, offset + pos, SEEK_SET) == -1)
        _CLTHROWA(CL_ERR_IO, "File IO Seek error");
}

CL_NS_END
