// NK2ReadZip (see nk2readzip.h). Vendor object 11, third part (0x43fb40..0x441550).

#include "nk2readzip.h"
#include "tqcrypt.h"

#include <stdlib.h>
#include <string.h>
#include <iconv.h>

void NK2ReadZip::mseek(long offset, long whence)
{
    if (!m_map)
        return;
    if (whence == 0)
        ;
    else if (whence == 1)
        offset += m_pos - m_map->data;
    else
        offset += m_map->length;
    // Vendor quirk: a negative offset is not clamped.
    if (offset >= 0 && (unsigned long)offset > m_map->length)
        offset = m_map->length;
    m_pos = m_map->data + offset;
}

unsigned long NK2ReadZip::mread(void *buf, unsigned long len)
{
    // RE: same behaviour, not instruction-identical: registers only.
    if (!m_map)
        return 0;
    unsigned long n = m_map->length - (m_pos - m_map->data);
    if (len < n)
        n = len;
    memcpy(buf, m_pos, n);
    m_pos += n;
    return n;
}

// Binary search of the index; name with or without the leading '/'.
int NK2ReadZip::findFile(const char *name, unsigned long *offset, unsigned long *size)
{
    // RE: same behaviour, not instruction-identical: registers only.
    if (!m_map) {
        m_error = 5;
        return 0;
    }
    if (!name || !offset || !size) {
        m_error = 7;
        return 0;
    }
    if (isSpecialFile(name, offset, size))
        return 1;
    int high = m_head.info.count - 1;
    if (high >= 0) {
        char path[1024];
        memset(path, 0, sizeof(path));
        int low = 0;
        do {
            int mid = (low + high) / 2;
            NK2ZipEntry *e = &m_entries[mid];
            strcpy(path, m_names + e->nameOffset);
            if (path[0] != '/') {
                m_error = 4;
                return 0;
            }
            int r;
            if (name[0] == '/')
                r = strcmp(name, path);
            else
                r = strcmp(name, path + 1);
            if (r == 0) {
                *offset = e->offset;
                *size = e->size;
                return 1;
            }
            if (r < 0)
                high = mid - 1;
            else
                low = mid + 1;
        } while (low <= high);
    }
    return 0;
}

int NK2ReadZip::loadHead()
{
    if (!m_map)
        return 0;
    m_size = m_map->length;
    mseek(-(long)sizeof(NK2ZipFileHead), 2);
    NK2ZipFileHead head;
    memset(&head, 0, sizeof(head));
    if (mread(&head, sizeof(head)) != sizeof(head)) {
        m_error = 2;
        return 0;
    }
    memcpy(m_head.magic, head.magic, 4);
    m_head.magic[4] = 0;
    if (strcmp(m_key, m_head.magic) != 0) {
        m_error = 2;
        return 0;
    }
    m_head.version = head.version;
    m_head.versionEnd[0] = 0;
    m_head.info = head.info;
    if (m_size <= m_head.info.indexSize) {
        m_error = 2;
        return 0;
    }
    return 1;
}

int NK2ReadZip::readFile(unsigned long offset, unsigned long *size, char **buf)
{
    if (!size) {
        m_error = 7;
        return 0;
    }
    unsigned long len = *size;
    *buf = (char *)malloc(len + 1);
    if (!*buf) {
        m_error = 6;
        return 0;
    }
    memset(*buf, 0, len + 1);
    mseek(offset, 0);
    *size = mread(*buf, len);
    return 1;
}

bool NK2ReadZip::init()
{
    m_map = (NK2DictMap *)malloc(sizeof(NK2DictMap));
    if (!m_map) {
        m_error = 6;
        return false;
    }
    m_map->length = 0;
    m_map->data = 0;
    m_map->base = 0;
    if (!NK2_DictMMap(m_file, m_map)) {
        m_error = 1;
        return false;
    }
    m_pos = m_map->data;
    unsigned long sig = 0;
    memcpy(&sig, m_pos, 4);
    if (sig != 0x04034b50) {     // "PK\3\4"
        m_error = 2;
        return false;
    }
    return loadHead() && loadData();
}

NK2ReadZip::~NK2ReadZip()
{
    if (m_map) {
        NK2_UnmapDict(m_map);
        if (m_map) {
            free(m_map);
            m_map = 0;
        }
    }
    if (m_file) {
        delete[] m_file;
        m_file = 0;
    }
    if (m_names) {
        delete[] m_names;
        m_names = 0;
    }
    if (m_entries) {
        delete[] m_entries;
        m_entries = 0;
    }
}

int NK2ReadZip::isSpecialFile(const char *name, unsigned long *offset, unsigned long *size)
{
    if (strcmp(name, "/info.cfg") == 0 || strcmp(name, "info.cfg") == 0) {
        *offset = m_head.info.infoOffset;
        *size = m_head.info.infoSize;
        return 1;
    }
    if (strcmp(name, "/title.gif") == 0 || strcmp(name, "title.gif") == 0) {
        *offset = m_head.info.titleOffset;
        *size = m_head.info.titleSize;
        return 1;
    }
    if (strcmp(name, "/topic.index/_0.cfs") == 0 || strcmp(name, "topic.index/_0.cfs") == 0) {
        *offset = m_head.info.cfsOffset;
        *size = m_head.info.cfsSize;
        return 1;
    }
    if (strcmp(name, "/topic.index/segments") == 0
        || strcmp(name, "topic.index/segments") == 0) {
        *offset = m_head.info.segmentsOffset;
        *size = m_head.info.segmentsSize;
        return 1;
    }
    return 0;
}

int NK2ReadZip::readFileAndDecrypt(unsigned long offset, unsigned long *size, char **buf)
{
    long base = getDecryptOffset();
    if (base == -1) {
        if (m_error == 0) {
            m_error = 4;
            return 0;
        }
    } else if (readFile(offset, size, buf)) {
        if (decrypt_one_tq((unsigned char *)*buf, offset - base, *size) == 1)
            return 1;
        if (*buf) {
            free(*buf);
            *buf = 0;
        }
        m_error = 11;
        return 0;
    }
    return 0;
}

// The text of a knowledge point: the CDATA of its <qb> element. The file is read in
// 10 KB steps until the end of the element is in.
int NK2ReadZip::readKpText(unsigned long offset, char **text, unsigned long *size)
{
    // RE: same behaviour, not instruction-identical: one early-out block is not merged.
    char *buf = 0;
    unsigned long len = 0x2800;
    if (!size) {
        m_error = 7;
        return 0;
    }
    if (!readFileAndDecrypt(offset, &len, &buf))
        return 0;
    if (buf[0] == '<' && buf[1] == 'q') {
        char *p = strstr(buf, "<qb><![CDATA[");
        if (!p) {
            free(buf);
            m_error = 4;
            buf = 0;
            return 0;
        }
        p += strlen("<qb><![CDATA[");
        int start = p - buf;
        unsigned long want = 0x2800;
        char *s;
        char *end;
        for (;;) {
            s = &buf[start];
            end = strstr(s, "]]> </qb>");
            if (end || (end = strstr(s, "]]></qb>")))
                break;
            bool last = len < want;
            want += 0x2800;
            if (last) {
                if (buf) {
                    free(buf);
                    buf = 0;
                }
                m_error = 4;
                return 0;
            }
            if (buf) {
                free(buf);
                buf = 0;
            }
            len = want;
            if (!readFileAndDecrypt(offset, &len, &buf))
                return 0;
        }
        unsigned long n = end - s;
        *text = (char *)malloc(n + 1);
        if (*text) {
            memcpy(*text, s, n);
            (*text)[n] = 0;
            *size = n;
            if (buf)
                free(buf);
            return 1;
        }
        m_error = 6;
        if (buf)
            free(buf);
        return 0;
    }
    m_error = 7;
    if (buf)
        free(buf);
    return 0;
}

int NK2ReadZip::readKpTextSize(unsigned long offset, unsigned long *size)
{
    if (!size) {
        m_error = 7;
        return 0;
    }
    if (m_kpTextOffset == offset) {
        *size = m_kpTextSize;
        return 1;
    }
    char *text = 0;
    if (!readKpText(offset, &text, size))
        return 0;
    if (text) {
        free(text);
        text = 0;
    }
    m_kpTextOffset = offset;
    m_kpTextSize = *size;
    return 1;
}

int NK2ReadZip::readFile(const char *name, char **buf, unsigned long *size)
{
    if (!name || !size) {
        m_error = 7;
        return 0;
    }
    unsigned long offset = 0;
    unsigned long len = 0;
    if (!findFile(name, &offset, &len))
        return 0;
    *buf = (char *)malloc(len + 1);
    if (!*buf) {
        m_error = 6;
        return 0;
    }
    memset(*buf, 0, len + 1);
    mseek(offset, 0);
    *size = mread(*buf, len);
    return 1;
}

long NK2ReadZip::getDecryptOffset()
{
    unsigned long size = 0;
    if (!m_decryptOffset) {
        if (!findFile("/topic.math/data", &m_decryptOffset, &size))
            m_decryptOffset = (unsigned long)-1;
    }
    return m_decryptOffset;
}

int NK2ReadZip::loadData()
{
    // RE: same behaviour, not instruction-identical: registers only.
    if (!m_map)
        return 0;
    if (m_names) {
        delete[] m_names;
        m_names = 0;
    }
    if (m_entries) {
        delete[] m_entries;
        m_entries = 0;
    }
    mseek(-(long)m_head.info.indexSize, 2);
    m_entries = new NK2ZipEntry[m_head.info.count];
    if (m_entries) {
        memset(m_entries, 0, m_head.info.count * sizeof(NK2ZipEntry));
        mread(m_entries, m_head.info.count * sizeof(NK2ZipEntry));
        unsigned long len = m_head.info.indexSize - m_head.info.count * sizeof(NK2ZipEntry)
                  - sizeof(NK2ZipFileHead);
        m_names = new char[len + 1];
        if (m_names) {
            memset(m_names, 0, len + 1);
            mread(m_names, len);
            for (unsigned long i = 0; i < len; i++)
                if (m_names[i] == '\r')
                    m_names[i] = 0;
            return 1;
        }
    }
    m_error = 6;
    return 0;
}

NK2ReadZip::NK2ReadZip(const char *file, const char *key)
{
    m_error = 0;
    memset(&m_head, 0, sizeof(m_head));
    m_names = 0;
    m_file = 0;
    m_entries = 0;
    m_size = 0;
    m_map = 0;
    m_pos = 0;
    m_decryptOffset = 0;
    m_kpTextOffset = (nk2_ulong32)-1;
    m_kpTextSize = (unsigned long)-1;
    if (!file || !key) {
        m_error = 7;
        return;
    }
    int len = strlen(file);
    m_file = new char[len + 1];
    // Vendor quirk: cleared before the check.
    memset(m_file, 0, len + 1);
    if (!m_file) {
        m_error = 6;
        return;
    }
    strcpy(m_file, file);
    memcpy(m_key, key, 4);
    m_key[4] = 0;
    init();
}

// GB2312 text to UCS-2 (at most max characters, and not more than src has characters).
// Unreferenced; the name is ours.
int nk2GbToUnicode(const char *src, char *dst, int max)
{
    if (!src || !dst)
        return -1;
    size_t inLeft = strlen(src);
    int chars = 0;
    for (const char *p = src; *p; chars++) {
        if (*p < 0)
            p += 2;
        else
            p++;
    }
    size_t outLeft = inLeft * 4 + 2;
    char *in = (char *)malloc(inLeft + 1);
    char *out = (char *)malloc(outLeft);
    strcpy(in, src);
    memset(dst, 0, max * 2);
    if (!in || !out) {
        free(in);
        free(out);
        return -1;
    }
    char *inp = in;
    char *outp = out;
    int n = -1;
    iconv_t cd = iconv_open("utf-8", "gb2312");
    if (cd != 0) {
        memset(outp, 0, outLeft);
        // Vendor quirks: the descriptor is not closed on failure; the count comes from
        // the space left, not the space used.
        if (iconv(cd, &inp, &inLeft, &outp, &outLeft) != (size_t)-1) {
            iconv_close(cd);
            n = ((int)outLeft - 2) / 2;
        }
    }
    if (n < max)
        max = n;
    if (chars < max)
        max = chars;
    for (int i = 0; i < max; i++) {
        dst[2 * i] = out[2 * i + 2];
        dst[2 * i + 1] = out[2 * i + 3];
    }
    free(in);
    free(out);
    return max;
}
