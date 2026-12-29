/* hostipmsg.cpp: libipmsg for host builds (noah-qws), instead of the vendor's nh*.c.
 *
 * The same functions (UI_...) and the same packets, so it talks to real devices, but written
 * anew, as the vendor's trusts every length that comes from the network and shares its lists
 * between seven threads:
 *  - one thread for the network, which never calls the program: what arrives waits until the
 *    program asks for it with UI_Deliver(), in its own thread;
 *  - only the computers of the own private network are heard and answered;
 *  - lengths, offsets, texts and names are checked, and there is a limit for everything
 *    another computer can make grow;
 *  - a file is received under a temporary name and gets its own when it is complete; an
 *    existing file stays until then. The sender's name for it has no folders;
 *  - only the computer a file was offered to can fetch it, once;
 *  - no wireless network is made or joined.
 * Nothing here is encrypted and nobody proves who he is: that is the devices' protocol.
 *
 * Paths come in the device's form (GBK, /mnt/...). */
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <poll.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include <deque>
#include <list>
#include <string>
#include <vector>

#ifdef NOAH_HOST_ROOTFS
#include <qpe/noahrootfs.h>
static std::string hostPath(const char *p) { return std::string(NOAH_PATH_C(p)); }
#else
static std::string hostPath(const char *p) { return p; }        // the test
#endif

typedef unsigned int U32;

struct Tag { U32 host, no; };
struct Card {                   // 328 bytes, sent as it is
    U32 id;
    int state;                  // 4: left
    int sex, head, year, month, day;
    char name[20], university[20], interest[20], remark[240];
};
struct FileInfo { Tag id; char name[128]; int size, mtime, unused; };
struct FileAttr { char *name; int mtime, size; };

typedef int (*CardFunc)(const Card *);
typedef int (*MessageFunc)(U32, Tag, char *, int);
typedef int (*OfferFunc)(U32, Tag, Tag, FileAttr);
typedef int (*TransferFunc)(int, Tag, int);

enum { Port = 2423, HeadLen = 41, PartLen = 1459, PackLen = 50, BlockLen = 1444 };
enum { UserInfo = 0x05, SendMsg = 0x20, RecvMsg = 0x21, GetFileData = 0x60, ReleaseFiles = 0x61,
       FileError = 99, FileSize = 100, OptAnswer = 0x100000, OptFile = 0x200000, OptCheck = 0x400000 };
enum { BlkTransfer = 1, BlkCancelled, BlkError, BlkComplete };          // the state of a block
enum { EvCancelSend, EvAccept, EvReject, EvError, EvComplete, EvProgress };
enum { CtrlCancelSend, CtrlAccept, CtrlReject };

// Limits
enum { MaxMessage = 65536, MaxUsers = 256, MaxParts = 32, MaxPartsOfOne = 4, MaxSeen = 1024, MaxEvents = 1000,
       MaxOffers = 64, MaxOffersOfOne = 16, MaxConns = 32, MaxConnsOfOne = 8, MaxUnsent = 1000 };
enum { PartLife = 5000, SeenLife = 5000, ConnLife = 15000, CardPause = 200 };   // ms

struct User { U32 addr; long long answered; };
struct Unsent { U32 to; Tag id; std::string packet; std::string data; U32 command; Tag qid; long long next; int tries; };
struct Parts { U32 from; Tag id, qid; U32 command; std::string data; std::vector<bool> have; unsigned missing; long long until; };
struct Seen { U32 from; Tag id; long long until; };
struct Event { int kind; U32 user; Tag qid, fid; int cmd, offset, size, mtime; std::string data; Card card; };
struct File { U32 peer; Tag id; std::string path; int size; bool busy, cancel; };

struct Conn {
    int sock;
    U32 peer;
    bool sending;               // we send the file
    int step;                   // see onInput()
    std::string out, in;
    size_t need;
    bool closing;               // after out is written
    long long until;
    Tag id;
    FILE *fp;
    int size, offset;
    int block;                  // state of the block that waits for its answer
    int answer;                 // what the answer in out says
    std::string path, temp;
    bool existed;
    long long told;
};
enum { StepAsked, StepAnswer, StepConnect, StepSize, StepBlockHead, StepBlock };

static pthread_mutex_t s_lock = PTHREAD_MUTEX_INITIALIZER;     // everything below
static pthread_t s_thread;
static bool s_running, s_stop;
static int s_udp = -1, s_tcp = -1, s_wake[2] = { -1, -1 };
static U32 s_addr, s_mask, s_broadcast, s_no;
static Card s_card;
// Never destroyed: the program leaves in one of its last destructors
static std::list<User> &s_users = *new std::list<User>;
static std::list<Unsent> &s_unsent = *new std::list<Unsent>;
static std::list<Parts> &s_parts = *new std::list<Parts>;
static std::list<Seen> &s_seen = *new std::list<Seen>;
static std::deque<Event> &s_events = *new std::deque<Event>;
static std::list<File> &s_offered = *new std::list<File>;      // by us
static std::list<File> &s_incoming = *new std::list<File>;     // to us
static std::list<Conn> &s_conns = *new std::list<Conn>;
static CardFunc s_cardFunc;
static MessageFunc s_messageFunc;
static OfferFunc s_offerFunc;
static TransferFunc s_transferFunc;

class Lock {
public:
    Lock() { pthread_mutex_lock(&s_lock); }
    ~Lock() { pthread_mutex_unlock(&s_lock); }
};

static long long now()
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000LL + t.tv_nsec / 1000000;
}

static bool same(const Tag &a, const Tag &b) { return a.host == b.host && a.no == b.no; }
static U32 get32(const char *p) { U32 v; memcpy(&v, p, 4); return v; }
static void put32(std::string &s, U32 v) { s.append((const char *)&v, 4); }
static void wake() { char c = 0; if (s_wake[1] >= 0 && write(s_wake[1], &c, 1) < 0) { } }

// ---- the network

static bool privateAddress(U32 a)
{
    a = ntohl(a);
    return a >> 24 == 10 || a >> 20 == 0xac1 || a >> 16 == 0xc0a8 || a >> 16 == 0xa9fe;
}

// The private network of the default route, or the first one. Nothing is sent for this.
static bool findNetwork(U32 &addr, U32 &mask, U32 &broadcast)
{
    U32 best = 0;
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s >= 0) {
        struct sockaddr_in to;
        memset(&to, 0, sizeof(to));
        to.sin_family = AF_INET;
        to.sin_port = htons(9);
        to.sin_addr.s_addr = inet_addr("192.0.2.1");
        socklen_t len = sizeof(to);
        if (connect(s, (struct sockaddr *)&to, sizeof(to)) == 0 && getsockname(s, (struct sockaddr *)&to, &len) == 0)
            best = to.sin_addr.s_addr;
        close(s);
    }
    struct ifaddrs *all;
    if (getifaddrs(&all) != 0)
        return false;
    bool found = false;
    for (struct ifaddrs *i = all; i; i = i->ifa_next) {
        if (!i->ifa_addr || i->ifa_addr->sa_family != AF_INET || !i->ifa_netmask || !i->ifa_broadaddr)
            continue;
        const unsigned want = IFF_UP | IFF_BROADCAST;
        if ((i->ifa_flags & (want | IFF_LOOPBACK | IFF_POINTOPOINT)) != want)
            continue;
        U32 a = ((struct sockaddr_in *)i->ifa_addr)->sin_addr.s_addr;
        if (!privateAddress(a) || (found && a != best))
            continue;
        addr = a;
        mask = ((struct sockaddr_in *)i->ifa_netmask)->sin_addr.s_addr;
        broadcast = a | ~mask;
        found = true;
    }
    freeifaddrs(all);
    return found;
}

static bool neighbour(U32 a)
{
    return (a & s_mask) == (s_addr & s_mask) && a != s_addr && a != s_broadcast && a != (s_addr & s_mask);
}

static void setAddress(struct sockaddr_in &a, U32 addr)
{
    memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET;
    a.sin_port = htons(Port);
    a.sin_addr.s_addr = addr;
}

// ---- messages

static void sendParts(U32 to, const Tag &id, const Tag &qid, U32 command, const std::string &data)
{
    struct sockaddr_in a;
    setAddress(a, to);
    for (size_t offset = 0; offset < data.size(); offset += PartLen) {
        size_t n = data.size() - offset;
        if (n > PartLen)
            n = PartLen;
        std::string p("nhcom");
        put32(p, id.host);
        put32(p, id.no);
        put32(p, qid.host);
        put32(p, qid.no);
        put32(p, command);
        put32(p, 0);
        put32(p, offset);
        put32(p, n);
        put32(p, data.size());
        p.append(data, offset, n);
        if (sendto(s_udp, p.data(), p.size(), MSG_NOSIGNAL, (struct sockaddr *)&a, sizeof(a)) < 0) { }
    }
}

// One with OptCheck is sent again after 1 and 2 seconds, and given up after 3
static bool post(U32 to, const Tag &qid, U32 command, const char *data, int len)
{
    Unsent m;
    m.to = to;
    m.id.host = s_addr;
    m.id.no = ++s_no;
    m.qid = qid;
    m.command = command;
    m.data.assign(data, len);
    m.data += '\0';
    if (command & OptCheck) {
        if (s_unsent.size() >= MaxUnsent)
            return false;
        m.next = now() + 1000;
        m.tries = 1;
        s_unsent.push_back(m);
    }
    sendParts(to, m.id, qid, command, m.data);
    return true;
}

static void postCard(U32 to, U32 command)
{
    Tag none = { 0, 0 };
    post(to, none, command, (const char *)&s_card, sizeof(s_card));
}

static void postRelease(U32 to, int command, const Tag &file)
{
    char data[20];
    memset(data, 0, sizeof(data));
    memcpy(data, &command, 4);
    memcpy(data + 4, &file, 8);
    Tag qid = { file.host, 0 };
    post(to, qid, ReleaseFiles | OptCheck, data, sizeof(data));
}

static void event(int kind, U32 user, const Tag &qid, const Tag &fid, const std::string &data, int size, int mtime)
{
    Event e;
    memset(&e.card, 0, sizeof(e.card));
    e.kind = kind;
    e.user = user;
    e.qid = qid;
    e.fid = fid;
    e.cmd = e.offset = 0;
    e.data = data;
    e.size = size;
    e.mtime = mtime;
    s_events.push_back(e);
}

static void cardEvent(const Card &card)
{
    Tag none = { 0, 0 };
    // Only the last one of each counts, unless he left in between
    for (std::deque<Event>::reverse_iterator i = s_events.rbegin(); i != s_events.rend(); ++i) {
        if (i->kind == 'c' && i->user == card.id) {
            if ((i->card.state == 4) == (card.state == 4)) {
                i->card = card;
                return;
            }
            break;
        }
    }
    event('c', card.id, none, none, "", 0, 0);
    s_events.back().card = card;
}

static void transferEvent(int cmd, const Tag &fid, int offset)
{
    Tag none = { 0, 0 };
    if (cmd == EvProgress) {
        for (std::deque<Event>::reverse_iterator i = s_events.rbegin(); i != s_events.rend(); ++i) {
            if (i->kind == 't' && same(i->fid, fid)) {
                if (i->cmd != EvProgress)
                    break;
                i->offset = offset;
                return;
            }
        }
    }
    event('t', 0, none, fid, "", 0, 0);
    s_events.back().cmd = cmd;
    s_events.back().offset = offset;
}

static std::list<User>::iterator findUser(U32 addr)
{
    std::list<User>::iterator i = s_users.begin();
    while (i != s_users.end() && i->addr != addr)
        ++i;
    return i;
}

static bool addUser(U32 addr)
{
    if (findUser(addr) != s_users.end())
        return true;
    if (s_users.size() >= MaxUsers)
        return false;
    User u = { addr, 0 };
    s_users.push_back(u);
    return true;
}

// Ends a text of the card, not between the two bytes of a character
static void endText(char *s, int size)
{
    s[size - 1] = 0;
    int i = 0;
    while (s[i]) {
        unsigned char c = s[i];
        if (c >= 0x81) {
            if ((unsigned char)s[i + 1] < 0x40) {
                s[i] = 0;
                break;
            }
            i += 2;
        } else {
            if (c < ' ' && c != '\n')
                s[i] = ' ';
            i++;
        }
    }
    memset(s + i, 0, size - i);
}

static int within(int v, int low, int high) { return v < low ? low : v > high ? high : v; }

static void onCard(U32 from, U32 command, const std::string &data)
{
    if (data.size() < sizeof(Card))
        return;
    Card c;
    memcpy(&c, data.data(), sizeof(c));
    c.id = from;                // not what he says
    if (c.state < 0 || c.state > 4)
        return;
    c.sex = c.sex != 0;
    c.head = within(c.head, 0, 999);
    c.year = within(c.year, 0, 9999);
    c.month = within(c.month, 1, 12);
    c.day = within(c.day, 1, 31);
    endText(c.name, sizeof(c.name));
    endText(c.university, sizeof(c.university));
    endText(c.interest, sizeof(c.interest));
    endText(c.remark, sizeof(c.remark));
    if (c.state == 4) {
        std::list<User>::iterator u = findUser(from);
        if (u != s_users.end()) {
            s_users.erase(u);
            cardEvent(c);
        }
        return;
    }
    if (!addUser(from))
        return;
    cardEvent(c);
    User &u = *findUser(from);
    if (!(command & OptAnswer) && now() - u.answered >= CardPause) {
        u.answered = now();
        postCard(from, UserInfo | OptCheck | OptAnswer);
    }
}

// The last part of the name, without characters that can do harm
static std::string cleanName(const char *s, size_t size)
{
    std::string r;
    for (size_t i = 0; i < size && s[i]; i++) {
        unsigned char c = s[i];
        if (c >= 0x81) {
            if (i + 1 >= size || (unsigned char)s[i + 1] < 0x40)
                break;
            r.append(s + i, 2);
            i++;
        } else if (c == '/' || c == '\\')
            r = "";
        else if (c < ' ' || c == 0x7f || strchr(":*?\"<>|", c))
            r += '_';
        else
            r += c;
    }
    size_t i = 0;
    while (i < r.size() && (r[i] == '.' || r[i] == ' '))
        i++;
    r.erase(0, i);
    return r.empty() ? "file" : r;
}

static std::list<File>::iterator findFile(std::list<File> &list, U32 peer, const Tag &id)
{
    std::list<File>::iterator i = list.begin();
    while (i != list.end() && !(i->peer == peer && same(i->id, id)))
        ++i;
    return i;
}

static std::list<File>::iterator findFile(std::list<File> &list, const Tag &id)
{
    std::list<File>::iterator i = list.begin();
    while (i != list.end() && !same(i->id, id))
        ++i;
    return i;
}

static void onOffer(U32 from, const Tag &qid, const std::string &data)
{
    if (data.size() < sizeof(FileInfo))
        return;
    FileInfo f;
    memcpy(&f, data.data(), sizeof(f));
    if (f.size < 0 || f.id.host != from || s_incoming.size() >= MaxOffers)
        return;
    int n = 0;
    for (std::list<File>::iterator i = s_incoming.begin(); i != s_incoming.end(); ++i) {
        if (i->peer == from) {
            n++;
            if (same(i->id, f.id))
                return;
        }
    }
    if (n >= MaxOffersOfOne)
        return;
    File file;
    file.peer = from;
    file.id = f.id;
    file.size = f.size;
    file.busy = file.cancel = false;
    s_incoming.push_back(file);
    event('f', from, qid, f.id, cleanName(f.name, sizeof(f.name)), f.size, f.mtime);
}

static void onMessage(U32 from, const Tag &id, const Tag &qid, U32 command, const std::string &data)
{
    if (command & OptCheck) {
        if (s_events.size() >= MaxEvents)
            return;                     // not confirmed: it comes again
        char answer[20];
        memset(answer, 0, sizeof(answer));
        memcpy(answer, &id, 8);
        post(from, qid, RecvMsg, answer, sizeof(answer));
        for (std::list<Seen>::iterator i = s_seen.begin(); i != s_seen.end(); ++i)
            if (i->from == from && same(i->id, id))
                return;
        if (s_seen.size() >= MaxSeen)
            s_seen.pop_front();
        Seen s = { from, id, now() + SeenLife };
        s_seen.push_back(s);
    }
    switch (command & 0xff) {
    case UserInfo:
        if (s_events.size() < MaxEvents)
            onCard(from, command, data);
        break;
    case SendMsg:
        if (s_events.size() >= MaxEvents)
            break;
        if (findUser(from) == s_users.end()) {
            if (!addUser(from))
                break;
            Card c;                     // until his own comes
            memset(&c, 0, sizeof(c));
            c.id = from;
            c.month = c.day = 1;
            struct in_addr a;
            a.s_addr = from;
            strncpy(c.name, inet_ntoa(a), sizeof(c.name) - 1);
            cardEvent(c);
            postCard(from, UserInfo | OptCheck);
        }
        if (command & OptFile)
            onOffer(from, qid, data);
        else
            event('m', from, qid, qid, std::string(data.c_str()), 0, 0);
        break;
    case ReleaseFiles: {
        if (data.size() < 12)
            break;
        U32 what = get32(data.data());
        Tag fid = { get32(data.data() + 4), get32(data.data() + 8) };
        std::list<File> &list = what == CtrlCancelSend ? s_incoming : s_offered;
        if (what != CtrlCancelSend && what != CtrlReject)
            break;
        std::list<File>::iterator f = findFile(list, from, fid);
        if (f != list.end() && !f->busy) {
            list.erase(f);
            transferEvent(what == CtrlCancelSend ? EvCancelSend : EvReject, fid, 0);
        }
        break;
    }
    case RecvMsg: {
        if (data.size() < 8)
            break;
        Tag which = { get32(data.data()), get32(data.data() + 4) };
        for (std::list<Unsent>::iterator i = s_unsent.begin(); i != s_unsent.end(); ++i) {
            if (i->to == from && same(i->id, which)) {
                s_unsent.erase(i);
                break;
            }
        }
        break;
    }
    }
}

static void onPacket(U32 from, const char *p, size_t len)
{
    if (len < HeadLen || memcmp(p, "nhcom", 5) != 0)
        return;
    Tag id = { get32(p + 5), get32(p + 9) }, qid = { get32(p + 13), get32(p + 17) };
    U32 command = get32(p + 21), offset = get32(p + 29), part = get32(p + 33), total = get32(p + 37);
    if (total == 0 || total > MaxMessage || offset >= total || offset % PartLen != 0
        || part != (total - offset > PartLen ? (U32)PartLen : total - offset) || len != HeadLen + part)
        return;
    p += HeadLen;
    // A device does not send a last part of one byte; it is the 0 after a text
    const bool lastLost = total > 1 && total % PartLen == 1;
    if (lastLost && part == 1)
        return;
    if (part == total) {
        onMessage(from, id, qid, command, std::string(p, part));
        return;
    }
    std::list<Parts>::iterator i;
    int n = 0;
    for (i = s_parts.begin(); i != s_parts.end(); ++i) {
        if (i->from == from) {
            if (same(i->id, id))
                break;
            n++;
        }
    }
    if (i == s_parts.end()) {
        if (s_parts.size() >= MaxParts || n >= MaxPartsOfOne)
            return;
        Parts q;
        q.from = from;
        q.id = id;
        q.qid = qid;
        q.command = command;
        q.data.assign(total, '\0');
        q.have.assign((total + PartLen - 1) / PartLen, false);
        q.missing = q.have.size() - (lastLost ? 1 : 0);
        q.until = now() + PartLife;
        i = s_parts.insert(s_parts.end(), q);
    }
    if (i->data.size() != total || i->have[offset / PartLen])
        return;
    i->have[offset / PartLen] = true;
    i->data.replace(offset, part, p, part);
    if (--i->missing == 0) {
        Parts whole = *i;
        s_parts.erase(i);
        onMessage(from, whole.id, whole.qid, whole.command, whole.data);
    }
}

// ---- files

static std::string pack(U32 a, U32 b)
{
    std::string s;
    put32(s, a);
    put32(s, b);
    s.append(PackLen - s.size(), '\0');
    return s;
}

static bool nonBlocking(int s)
{
    return fcntl(s, F_SETFL, fcntl(s, F_GETFL) | O_NONBLOCK) == 0 && fcntl(s, F_SETFD, FD_CLOEXEC) == 0;
}

static void initConn(Conn &c, int sock, U32 peer, bool sending)
{
    c.sock = sock;
    c.peer = peer;
    c.sending = sending;
    c.step = StepAsked;
    c.need = PackLen;
    c.closing = false;
    c.until = now() + ConnLife;
    c.id.host = c.id.no = 0;
    c.fp = 0;
    c.size = c.offset = 0;
    c.block = c.answer = 0;
    c.existed = false;
    c.told = 0;
}

static void forget(Conn &c)
{
    std::list<File> &list = c.sending ? s_offered : s_incoming;
    std::list<File>::iterator f = findFile(list, c.peer, c.id);
    if (f != list.end() && f->busy)
        list.erase(f);
}

static bool cancelled(Conn &c)
{
    std::list<File> &list = c.sending ? s_offered : s_incoming;
    std::list<File>::iterator f = findFile(list, c.peer, c.id);
    return f != list.end() && f->cancel;
}

static void dropTemp(Conn &c)
{
    if (c.fp) {
        fclose(c.fp);
        c.fp = 0;
    }
    if (!c.temp.empty()) {
        unlink(c.temp.c_str());
        c.temp = "";
    }
}

// The transfer is over; the user is told, unless it was he who stopped it
static void finish(Conn &c, int cmd)
{
    dropTemp(c);
    if (c.id.host && !cancelled(c))
        transferEvent(cmd, c.id, c.offset);
    forget(c);
    c.id.host = c.id.no = 0;
}

static void nextBlock(Conn &c)
{
    char buf[BlockLen];
    size_t n = 0;
    if (cancelled(c))
        c.block = BlkCancelled;
    else {
        size_t want = c.size - c.offset;
        if (want > BlockLen)
            want = BlockLen;
        n = fread(buf, 1, want, c.fp);
        if (n != want)
            c.block = BlkError;
        else
            c.block = c.offset + (int)n == c.size ? BlkComplete : BlkTransfer;
    }
    put32(c.out, c.block);
    if (c.block == BlkCancelled || c.block == BlkError)
        c.out.append(BlockLen, '\0');
    else {
        c.out.append(buf, n);
        c.offset += n;
    }
    c.step = StepAnswer;
    c.need = PackLen;
}

// Another computer asks for a file
static void onAsked(Conn &c)
{
    Tag id = { get32(c.in.data() + 4), get32(c.in.data() + 8) };
    std::list<File>::iterator f = findFile(s_offered, c.peer, id);
    if (get32(c.in.data()) == GetFileData && f != s_offered.end() && !f->busy) {
        f->busy = true;
        c.id = id;
        transferEvent(EvAccept, id, 0);
        struct stat st;
        c.fp = fopen(f->path.c_str(), "rb");
        if (c.fp && fstat(fileno(c.fp), &st) == 0 && S_ISREG(st.st_mode) && st.st_size > 0 && st.st_size <= f->size) {
            c.size = st.st_size;
            c.out += pack(FileSize, c.size);
            nextBlock(c);
            return;
        }
        finish(c, EvError);
    }
    c.out += pack(FileError, 0);
    c.closing = true;
}

static bool saveFile(Conn &c)
{
    bool ok = fflush(c.fp) == 0 && !ferror(c.fp);
    if (fclose(c.fp) != 0)
        ok = false;
    c.fp = 0;
    if (!ok)
        return false;
    // A file that came into being meanwhile is not the one the user agreed to replace
    if (!c.existed) {
        std::string name = c.path;
        for (int i = 2; i < 1000; i++) {
            if (link(c.temp.c_str(), name.c_str()) == 0) {
                unlink(c.temp.c_str());
                c.temp = "";
                return true;
            }
            if (errno != EEXIST)
                break;
            char add[16];
            sprintf(add, "(%d)", i);
            size_t slash = c.path.rfind('/'), dot = c.path.rfind('.');
            if (dot == std::string::npos || (slash != std::string::npos && dot < slash))
                dot = c.path.size();
            name = c.path.substr(0, dot) + add + c.path.substr(dot);
        }
        struct stat st;                 // a file system without links
        if (lstat(c.path.c_str(), &st) == 0)
            return false;
    }
    if (rename(c.temp.c_str(), c.path.c_str()) != 0)
        return false;
    c.temp = "";
    return true;
}

static void answerBlock(Conn &c, int state)
{
    c.out += pack(state, c.offset);
    if (state == BlkTransfer) {
        c.step = StepBlockHead;
        c.need = 4;
    } else
        c.closing = true;
}

// Returns false to close the connection
static bool onInput(Conn &c)
{
    std::string in;
    U32 state = c.in.size() >= 4 ? get32(c.in.data()) : 0;
    switch (c.step) {
    case StepAsked:
        onAsked(c);
        break;
    case StepAnswer:
        if (state == BlkCancelled)
            finish(c, EvReject);
        else if (c.block == BlkTransfer && state == BlkTransfer) {
            if (now() - c.told >= 100) {
                c.told = now();
                transferEvent(EvProgress, c.id, c.offset);
            }
            c.in = "";
            nextBlock(c);
            return true;
        } else if (c.block == BlkComplete && state == BlkComplete)
            finish(c, EvComplete);
        else
            finish(c, EvError);
        return false;
    case StepSize: {
        int size = c.in.size() >= 8 ? (int)get32(c.in.data() + 4) : 0;
        // Not more than the user agreed to
        if (state != FileSize || size <= 0 || size > c.size) {
            finish(c, EvError);
            return false;
        }
        c.size = size;
        c.step = StepBlockHead;
        c.need = 4;
        break;
    }
    case StepBlockHead:
        if (state == BlkTransfer || state == BlkComplete) {
            int left = c.size - c.offset;
            if (state != (left <= BlockLen ? (U32)BlkComplete : (U32)BlkTransfer)) {
                finish(c, EvError);
                answerBlock(c, BlkError);
                break;
            }
            c.block = state;
            c.step = StepBlock;
            c.need = left < BlockLen ? left : (int)BlockLen;
        } else {
            finish(c, state == BlkCancelled ? EvCancelSend : EvError);
            answerBlock(c, state == BlkCancelled ? BlkCancelled : BlkError);
        }
        break;
    case StepBlock:
        if (cancelled(c)) {
            finish(c, EvReject);
            answerBlock(c, BlkCancelled);
        } else if (fwrite(c.in.data(), 1, c.in.size(), c.fp) != c.in.size()) {
            finish(c, EvError);
            answerBlock(c, BlkError);
        } else {
            c.offset += c.in.size();
            if (c.block == BlkComplete) {
                bool ok = saveFile(c);
                finish(c, ok ? EvComplete : EvError);
                answerBlock(c, ok ? BlkComplete : BlkError);
            } else {
                if (now() - c.told >= 100) {
                    c.told = now();
                    transferEvent(EvProgress, c.id, c.offset);
                }
                answerBlock(c, BlkTransfer);
            }
        }
        break;
    }
    c.in = "";
    return true;
}

static bool onConnected(Conn &c)
{
    int err = 0;
    socklen_t len = sizeof(err);
    if (getsockopt(c.sock, SOL_SOCKET, SO_ERROR, &err, &len) != 0 || err != 0)
        return false;
    put32(c.out, GetFileData);
    put32(c.out, c.id.host);
    put32(c.out, c.id.no);
    c.out.append(PackLen - 12, '\0');
    c.step = StepSize;
    c.need = PackLen;
    return true;
}

// Returns false to close the connection
static bool work(Conn &c, short events)
{
    if (c.step == StepConnect) {
        if (!(events & (POLLOUT | POLLERR | POLLHUP)))
            return true;
        if (!onConnected(c))
            return false;
    }
    // A few blocks at once, then it is another one's turn
    for (int turn = 0; turn < 64; turn++) {
        while (!c.out.empty()) {
            ssize_t n = send(c.sock, c.out.data(), c.out.size(), MSG_NOSIGNAL);
            if (n < 0)
                return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR;
            c.out.erase(0, n);
            c.until = now() + ConnLife;
        }
        if (c.closing)
            return false;
        char buf[BlockLen];
        while (c.in.size() < c.need) {
            size_t want = c.need - c.in.size();
            ssize_t n = recv(c.sock, buf, want < sizeof(buf) ? want : sizeof(buf), 0);
            if (n < 0)
                return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR;
            if (n == 0)
                return false;
            c.in.append(buf, n);
            if (c.id.host)              // one who has not asked yet gets no more time
                c.until = now() + ConnLife;
        }
        if (!onInput(c))
            return false;
    }
    return true;
}

static void closeConn(std::list<Conn>::iterator i)
{
    Conn &c = *i;
    if (c.id.host) {
        // The sender still waits if we never got to its first block
        if (!c.sending && (c.step == StepConnect || c.step == StepSize))
            postRelease(c.peer, CtrlReject, c.id);
        finish(c, EvError);
    }
    dropTemp(c);
    close(c.sock);
    s_conns.erase(i);
}

static void onAccept()
{
    struct sockaddr_in a;
    socklen_t len = sizeof(a);
    int s = accept(s_tcp, (struct sockaddr *)&a, &len);
    if (s < 0)
        return;
    int n = 0;
    for (std::list<Conn>::iterator i = s_conns.begin(); i != s_conns.end(); ++i)
        n += i->peer == a.sin_addr.s_addr;
    if (!neighbour(a.sin_addr.s_addr) || s_conns.size() >= MaxConns || n >= MaxConnsOfOne || !nonBlocking(s)) {
        close(s);
        return;
    }
    Conn c;
    initConn(c, s, a.sin_addr.s_addr, true);
    s_conns.push_back(c);
}

// ---- the thread

static void onTime()
{
    long long t = now();
    for (std::list<Unsent>::iterator i = s_unsent.begin(); i != s_unsent.end();) {
        if (t < i->next) {
            ++i;
        } else if (i->tries >= 3) {
            // The other side never heard of the file
            if ((i->command & OptFile) && i->data.size() >= 8) {
                Tag fid = { get32(i->data.data()), get32(i->data.data() + 4) };
                std::list<File>::iterator f = findFile(s_offered, i->to, fid);
                if (f != s_offered.end() && !f->busy) {
                    s_offered.erase(f);
                    transferEvent(EvAccept, fid, 0);    // the list takes an error only after this
                    transferEvent(EvError, fid, 0);
                }
            }
            i = s_unsent.erase(i);
        } else {
            i->tries++;
            i->next = t + 1000;
            sendParts(i->to, i->id, i->qid, i->command, i->data);
            ++i;
        }
    }
    for (std::list<Parts>::iterator i = s_parts.begin(); i != s_parts.end();)
        i = t >= i->until ? s_parts.erase(i) : ++i;
    while (!s_seen.empty() && t >= s_seen.front().until)
        s_seen.pop_front();
    for (std::list<Conn>::iterator i = s_conns.begin(); i != s_conns.end();) {
        std::list<Conn>::iterator c = i++;
        if (t >= c->until)
            closeConn(c);
    }
}

static void *run(void *)
{
    std::vector<struct pollfd> fds;
    std::vector<char> buf(65536);
    pthread_mutex_lock(&s_lock);
    while (!s_stop) {
        fds.clear();
        struct pollfd p = { s_wake[0], POLLIN, 0 };
        fds.push_back(p);
        p.fd = s_udp;
        fds.push_back(p);
        p.fd = s_tcp;
        fds.push_back(p);
        for (std::list<Conn>::iterator i = s_conns.begin(); i != s_conns.end(); ++i) {
            p.fd = i->sock;
            p.events = i->step == StepConnect || !i->out.empty() ? POLLOUT : POLLIN;
            fds.push_back(p);
        }
        pthread_mutex_unlock(&s_lock);
        poll(&fds[0], fds.size(), 250);
        pthread_mutex_lock(&s_lock);
        if (s_stop)
            break;
        if (fds[0].revents) {
            char c[64];
            if (read(s_wake[0], c, sizeof(c)) < 0) { }
        }
        // Not more than so many at once, the files have to go on too
        for (int n = 0; fds[1].revents && n < 200; n++) {
            struct sockaddr_in a;
            socklen_t len = sizeof(a);
            memset(&a, 0, sizeof(a));
            ssize_t got = recvfrom(s_udp, &buf[0], buf.size(), 0, (struct sockaddr *)&a, &len);
            if (got < 0)
                break;
            if (a.sin_family == AF_INET && a.sin_port == htons(Port) && neighbour(a.sin_addr.s_addr))
                onPacket(a.sin_addr.s_addr, &buf[0], got);
        }
        // Only this thread closes; new ones are at the end of the list
        std::list<Conn>::iterator i = s_conns.begin();
        for (size_t k = 3; k < fds.size() && i != s_conns.end(); k++) {
            std::list<Conn>::iterator c = i++;
            if (fds[k].revents && !work(*c, fds[k].revents))
                closeConn(c);
        }
        if (fds[2].revents)
            onAccept();
        onTime();
    }
    pthread_mutex_unlock(&s_lock);
    return 0;
}

static bool openSockets()
{
    struct sockaddr_in a;
    setAddress(a, htonl(INADDR_ANY));
    int on = 1;
    s_udp = socket(AF_INET, SOCK_DGRAM, 0);
    s_tcp = socket(AF_INET, SOCK_STREAM, 0);
    if (s_udp < 0 || s_tcp < 0 || pipe(s_wake) != 0)
        return false;
    // After a connection the port would be taken for a minute
    setsockopt(s_tcp, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));
    if (setsockopt(s_udp, SOL_SOCKET, SO_BROADCAST, &on, sizeof(on)) != 0
        || bind(s_udp, (struct sockaddr *)&a, sizeof(a)) != 0)
        return false;
    a.sin_addr.s_addr = s_addr;
    return bind(s_tcp, (struct sockaddr *)&a, sizeof(a)) == 0 && listen(s_tcp, 10) == 0 && nonBlocking(s_udp)
        && nonBlocking(s_tcp) && nonBlocking(s_wake[0]) && nonBlocking(s_wake[1]);
}

static void closeSockets()
{
    int *all[] = { &s_udp, &s_tcp, &s_wake[0], &s_wake[1] };
    for (int i = 0; i < 4; i++) {
        if (*all[i] >= 0)
            close(*all[i]);
        *all[i] = -1;
    }
}

// ---- for the program

extern "C" {

int UI_InitUserInfoFuc(CardFunc f) { s_cardFunc = f; return f ? 0 : -1; }
int UI_InitReciveMsgFuc(MessageFunc f) { s_messageFunc = f; return f ? 0 : -1; }
int UI_InitReceiveFileFuc(OfferFunc f) { s_offerFunc = f; return f ? 0 : -1; }
int UI_InitFileTransfFuc(TransferFunc f) { s_transferFunc = f; return f ? 0 : -1; }

int UI_GetHostId(U32 *id)
{
    Lock lock;
    U32 addr = s_addr, mask, broadcast;
    if (!s_running && !findNetwork(addr, mask, broadcast))
        return 1;
    if (id)
        *id = addr;
    return 0;
}

// The network UI_InitDevice() would use, as 192.168.1.0/24 (32 bytes)
int UI_GetNetwork(char *text)
{
    U32 addr, mask, broadcast;
    if (!findNetwork(addr, mask, broadcast))
        return 1;
    int bits = 0;
    for (U32 m = ntohl(mask); m & 0x80000000u; m <<= 1)
        bits++;
    struct in_addr a;
    a.s_addr = addr & mask;
    char name[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &a, name, sizeof(name));
    sprintf(text, "%s/%d", name, bits);
    return 0;
}

// Starts the network and sends the card to all: only after the user said so
int UI_InitDevice(Card *info)
{
    Lock lock;
    if (s_running)
        return 0;
    if (!findNetwork(s_addr, s_mask, s_broadcast))
        return 1;
    if (!openSockets()) {
        closeSockets();
        return 1;
    }
    struct timeval tv;
    gettimeofday(&tv, 0);
    s_no = tv.tv_sec % 86400 * 1000 + tv.tv_usec / 1000;
    s_card = *info;
    s_card.id = s_addr;
    s_stop = false;
    if (pthread_create(&s_thread, 0, run, 0) != 0) {
        closeSockets();
        return 1;
    }
    s_running = true;
    postCard(s_broadcast, UserInfo);
    return 0;
}

int UI_DestroyDevice(void)
{
    {
        Lock lock;
        if (!s_running)
            return 0;
        s_card.state = 4;
        postCard(s_broadcast, UserInfo);
        s_stop = true;
        wake();
    }
    pthread_join(s_thread, 0);
    Lock lock;
    while (!s_conns.empty()) {
        s_conns.front().id.host = 0;
        closeConn(s_conns.begin());
    }
    closeSockets();
    s_users.clear();
    s_unsent.clear();
    s_parts.clear();
    s_seen.clear();
    s_events.clear();
    s_offered.clear();
    s_incoming.clear();
    s_running = false;
    return 0;
}

// Forgets all users and asks who is there
int UI_FreshUser(Card *)
{
    Lock lock;
    if (!s_running)
        return 1;
    s_users.clear();
    postCard(s_broadcast, UserInfo);
    return 0;
}

int UI_UserInfoChange(Card *info)
{
    Lock lock;
    if (!s_running)
        return 1;
    s_card = *info;
    s_card.id = s_addr;
    postCard(s_broadcast, UserInfo);
    return 0;
}

int UI_SendMsg(U32 user, Tag qid, const char *msg, int len)
{
    Lock lock;
    if (!s_running || !msg || len < 0 || len >= MaxMessage || findUser(user) == s_users.end())
        return 1;
    return post(user, qid, SendMsg | OptCheck, msg, len) ? 0 : 1;
}

// Offers a file. An empty one cannot be sent: a device waits for a block that never comes.
int UI_SendFile(U32 user, Tag qid, Tag fid, const char *path)
{
    Lock lock;
    if (!s_running || !path || findUser(user) == s_users.end() || findFile(s_offered, fid) != s_offered.end()
        || s_offered.size() >= MaxOffers)
        return 1;
    File f;
    struct stat st;
    f.path = hostPath(path);
    if (stat(f.path.c_str(), &st) != 0 || !S_ISREG(st.st_mode) || st.st_size <= 0 || st.st_size > 0x7fffffff)
        return 1;
    fid.host = s_addr;
    f.peer = user;
    f.id = fid;
    f.size = st.st_size;
    f.busy = f.cancel = false;
    FileInfo info;
    memset(&info, 0, sizeof(info));
    info.id = fid;
    std::string name = cleanName(path, strlen(path));
    size_t n = 0;                       // a long name is cut between two characters
    while (n < name.size()) {
        size_t next = n + ((unsigned char)name[n] >= 0x81 ? 2 : 1);
        if (next >= sizeof(info.name))
            break;
        n = next;
    }
    memcpy(info.name, name.data(), n);
    info.size = f.size;
    info.mtime = st.st_mtime;
    if (!post(user, qid, SendMsg | OptCheck | OptFile, (const char *)&info, sizeof(info)))
        return 1;
    s_offered.push_back(f);
    return 0;
}

// command: do not send the file, receive it as path, do not receive it
int UI_FileTransfCtrl(int command, Tag fid, const char *path)
{
    Lock lock;
    if (!s_running)
        return 1;
    std::list<File> &list = command == CtrlCancelSend ? s_offered : s_incoming;
    std::list<File>::iterator f = findFile(list, fid);
    if (f == list.end())
        return 1;
    if (command == CtrlCancelSend || command == CtrlReject) {
        if (f->busy)
            f->cancel = true;           // at the next block
        else {
            postRelease(f->peer, command, fid);
            list.erase(f);
        }
        return 0;
    }
    if (command != CtrlAccept || !path || f->busy)
        return 1;
    Conn c;
    initConn(c, -1, f->peer, false);
    c.id = fid;
    c.size = f->size;
    c.path = hostPath(path);
    struct stat st;
    if (lstat(c.path.c_str(), &st) == 0) {
        if (!S_ISREG(st.st_mode))
            return 1;
        c.existed = true;
    }
    std::string temp = c.path + ".XXXXXX";
    std::vector<char> name(temp.begin(), temp.end());
    name.push_back(0);
    int fd = mkstemp(&name[0]);
    if (fd < 0)
        return 1;
    c.temp = &name[0];
    mode_t mask = umask(077);
    umask(mask);
    fchmod(fd, 0666 & ~mask);
    c.fp = fdopen(fd, "wb");
    c.sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in a;
    setAddress(a, c.peer);
    if (!c.fp || c.sock < 0 || !nonBlocking(c.sock)
        || (connect(c.sock, (struct sockaddr *)&a, sizeof(a)) != 0 && errno != EINPROGRESS)) {
        if (!c.fp)
            close(fd);
        dropTemp(c);
        if (c.sock >= 0)
            close(c.sock);
        postRelease(c.peer, CtrlReject, fid);
        list.erase(f);
        return 1;
    }
    c.step = StepConnect;
    f->busy = true;
    s_conns.push_back(c);
    wake();
    return 0;
}

// Calls the program's functions for all that has arrived, in the calling thread, without a lock.
// Returns the number.
int UI_Deliver(void)
{
    std::deque<Event> events;
    {
        Lock lock;
        events.swap(s_events);
    }
    for (std::deque<Event>::iterator e = events.begin(); e != events.end(); ++e) {
        std::vector<char> text(e->data.begin(), e->data.end());
        text.push_back(0);
        FileAttr attr = { &text[0], e->mtime, e->size };
        if (e->kind == 'c' && s_cardFunc)
            s_cardFunc(&e->card);
        else if (e->kind == 'm' && s_messageFunc)
            s_messageFunc(e->user, e->qid, &text[0], e->data.size());
        else if (e->kind == 'f' && s_offerFunc)
            s_offerFunc(e->user, e->qid, e->fid, attr);
        else if (e->kind == 't' && s_transferFunc)
            s_transferFunc(e->cmd, e->fid, e->offset);
    }
    return events.size();
}

}
