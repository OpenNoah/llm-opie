// The table of contents at the end of a sentence library.

#ifndef CREADZIP_H
#define CREADZIP_H

class CReadZip
{
public:
    CReadZip(const char *path);
    virtual ~CReadZip();
    bool isValid();
    const char *path();                 // not used (vendor)
    bool init();
    // 0: found, else an error (10001 not a library, 10002 not readable, 10003 not there)
    int search_file(const char *name, int *offset, int *size);
private:
    void loadHead();
    void loadData();

    char  m_mark[4];                    // "SENT"
    char  m_version[4];
    int   m_fileNum;
    int   m_head1, m_head2, m_head3, m_head4, m_head5, m_head6, m_head7, m_head8;
    int   m_tableSize;                  // from the start of the table to the end of the file
    char *m_path;
    unsigned char *m_table;             // 12 bytes each: name, offset, size
    char *m_names;
    int   m_error;
};

#endif // CREADZIP_H
