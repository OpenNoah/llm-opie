// noah-qws: class KSSL for host builds, included by kssl.cc instead of its own
// code.  KDE's is written for the inside of OpenSSL 0.9 and its lists of
// certificates of 2005.  This one uses the system's OpenSSL and the system's
// certificates; verifyCertificate() in tcpslavebase.cpp asks before a page
// with a wrong certificate is opened.
// This library is free software; you can redistribute it and/or modify it
// under the terms of the GNU Library General Public License, version 2 or later.
#include <arpa/inet.h>
#include <errno.h>
#include <poll.h>
#include <string.h>
#include <sys/mman.h>
// ksslcertificate.h and others declare classes of these names if they are
// built without OpenSSL
#define X509 HostX509
#define EVP_PKEY HostEVP_PKEY
#define PKCS7 HostPKCS7
#define PKCS12 HostPKCS12
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <openssl/x509v3.h>
extern "C" void X509_free(X509 *);	// OpenSSL joins this name from the macro

// Certificates accepted by the user until the program ends.  Every connection
// is a process of its own (kio's Launcher), so they are in shared memory,
// made before main() starts the launcher.
struct HostAccepted {
	enum { Max = 64 };
	int count;
	unsigned char id[Max][SHA256_DIGEST_LENGTH];
};
static HostAccepted *hostAccepted()
{
	static void *p = mmap(0, sizeof(HostAccepted), PROT_READ | PROT_WRITE,
	                      MAP_SHARED | MAP_ANONYMOUS, -1, 0);
	return p == MAP_FAILED ? 0 : (HostAccepted *)p;
}
static HostAccepted *s_hostAccepted = hostAccepted();

class KSSLPrivate {
public:
	KSSLPrivate() : ssl(0), ctx(0), session(0) {}
	SSL *ssl;
	SSL_CTX *ctx;
	QString peer;
	KSSLSession *session;		// always empty: nothing is resumed
	// certificate and name of the computer together
	bool id(unsigned char *md) {
		X509 *x = ssl ? SSL_get1_peer_certificate(ssl) : 0;
		if (!x)
			return false;
		unsigned int n = 0;
		unsigned char h[EVP_MAX_MD_SIZE];
		bool ok = X509_digest(x, EVP_sha256(), h, &n) == 1;
		X509_free(x);
		QCString name = peer.lower().utf8();
		EVP_MD_CTX *c = EVP_MD_CTX_new();
		ok = ok && c && EVP_DigestInit_ex(c, EVP_sha256(), 0) == 1 &&
		     EVP_DigestUpdate(c, h, n) == 1 &&
		     EVP_DigestUpdate(c, name.data(), name.length()) == 1 &&
		     EVP_DigestFinal_ex(c, md, 0) == 1;
		EVP_MD_CTX_free(c);
		return ok;
	}
	// waits until the connection can go on; 0: not within the time
	bool wait(int rc) {
		int e = SSL_get_error(ssl, rc);
		struct pollfd p;
		p.fd = SSL_get_fd(ssl);
		p.events = e == SSL_ERROR_WANT_WRITE ? POLLOUT : POLLIN;
		if (e != SSL_ERROR_WANT_WRITE && e != SSL_ERROR_WANT_READ)
			return false;
		for (;;) {
			int n = poll(&p, 1, 60000);
			if (n >= 0 || errno != EINTR)
				return n > 0;
		}
	}
};

KSSL::KSSL(bool init) : m_bInit(false), m_bAutoReconfig(true), m_cfg(new KSSLSettings()), d(new KSSLPrivate) {
	if (init)
		initialize();
}

KSSL::~KSSL() {
	close();
	delete m_cfg;
	delete d;
}

int KSSL::seedWithEGD() { return 0; }

bool KSSL::TLSInit() { return initialize(); }

bool KSSL::initialize() {
	if (m_bInit)
		return false;
	if (m_bAutoReconfig)
		m_cfg->load();
	m_pi.reset();
	d->ctx = SSL_CTX_new(TLS_client_method());
	if (!d->ctx)
		return false;
	SSL_CTX_set_min_proto_version(d->ctx, TLS1_2_VERSION);
	SSL_CTX_set_default_verify_paths(d->ctx);
	// the result is looked at after the connection stands
	SSL_CTX_set_verify(d->ctx, SSL_VERIFY_NONE, 0);
	SSL_CTX_set_mode(d->ctx, SSL_MODE_AUTO_RETRY);
	// many servers of today close without the last message
	SSL_CTX_set_options(d->ctx, SSL_OP_IGNORE_UNEXPECTED_EOF);
	m_bInit = true;
	return true;
}

bool KSSL::setSession(const KSSLSession *) { return false; }

void KSSL::close() {
	if (!m_bInit)
		return;
	delete d->session;
	d->session = 0;
	if (d->ssl) {
		ERR_clear_error();
		SSL_shutdown(d->ssl);
		SSL_free(d->ssl);
		d->ssl = 0;
	}
	SSL_CTX_free(d->ctx);
	d->ctx = 0;
	m_bInit = false;
}

bool KSSL::reInitialize() {
	close();
	return initialize();
}

bool KSSL::setVerificationLogic() { return true; }

int KSSL::accept(int) { return -1; }

int KSSL::connect(int sock) {
	if (!m_bInit)
		return -1;
	if (d->ssl)
		SSL_free(d->ssl);
	ERR_clear_error();
	d->ssl = SSL_new(d->ctx);
	if (!d->ssl)
		return -1;
	const QCString host = d->peer.utf8();
	unsigned char ip[sizeof(struct in6_addr)];
	if (inet_pton(AF_INET, host, ip) == 1 || inet_pton(AF_INET6, host, ip) == 1) {
		X509_VERIFY_PARAM_set1_ip_asc(SSL_get0_param(d->ssl), host);
	} else {
		// no name: nothing could be compared, so nothing is accepted
		if (host.isEmpty() || SSL_set1_host(d->ssl, host) != 1 ||
		    SSL_set_tlsext_host_name(d->ssl, host.data()) != 1) {
			SSL_free(d->ssl);
			d->ssl = 0;
			return -1;
		}
	}
	int rc = SSL_set_fd(d->ssl, sock);
	if (rc == 1) {
		while ((rc = SSL_connect(d->ssl)) != 1 && d->wait(rc))
			ERR_clear_error();
	}
	if (rc != 1) {
		ERR_print_errors_fp(stderr);
		SSL_free(d->ssl);
		d->ssl = 0;
		return -1;
	}
	setConnectionInfo();
	setPeerInfo();
	delete d->session;
	d->session = new KSSLSession;
	return 1;
}

int KSSL::pending() { return d->ssl ? SSL_pending(d->ssl) : -1; }

int KSSL::peek(void *buf, int len) { return d->ssl ? SSL_peek(d->ssl, buf, len) : -1; }

int KSSL::read(void *buf, int len) {
	if (!d->ssl)
		return -1;
	for (;;) {
		ERR_clear_error();
		int rc = SSL_read(d->ssl, buf, len);
		if (rc > 0)
			return rc;
		int e = SSL_get_error(d->ssl, rc);
		if (e == SSL_ERROR_ZERO_RETURN)
			return 0;
		if (!d->wait(rc))
			return -1;
	}
}

int KSSL::write(const void *buf, int len) {
	if (!d->ssl)
		return -1;
	if (len <= 0)
		return 0;
	for (;;) {
		ERR_clear_error();
		int rc = SSL_write(d->ssl, buf, len);
		if (rc > 0)
			return rc;
		if (!d->wait(rc))
			return -1;
	}
}

bool KSSL::reconfig() { return reInitialize(); }

void KSSL::setAutoReconfig(bool ar) { m_bAutoReconfig = ar; }

bool KSSL::setSettings(KSSLSettings *settings) {
	delete m_cfg;
	m_cfg = settings;
	return reconfig();
}

bool KSSL::m_bSSLWorks = true;

bool KSSL::doesSSLWork() { return m_bSSLWorks; }

void KSSL::setConnectionInfo() {
	const SSL_CIPHER *sc = SSL_get_current_cipher(d->ssl);
	if (!sc)
		return;
	char buf[1024] = "";
	m_ci.m_iCipherUsedBits = SSL_CIPHER_get_bits(sc, &m_ci.m_iCipherBits);
	m_ci.m_cipherVersion = SSL_get_version(d->ssl);
	m_ci.m_cipherName = SSL_CIPHER_get_name(sc);
	m_ci.m_cipherDescription = SSL_CIPHER_description(sc, buf, sizeof(buf));
}

void KSSL::setPeerInfo() { m_pi.setPeerHost(d->peer); }

KSSLConnectionInfo& KSSL::connectionInfo() { return m_ci; }

void KSSL::setPeerHost(QString realHost) { d->peer = realHost; }

void KSSL::setProxyUse(bool, QString, int, QString) {}

KSSLPeerInfo& KSSL::peerInfo() { return m_pi; }

bool KSSL::setClientCertificate(KSSLPKCS12 *) { return false; }

const KSSLSession* KSSL::session() const { return d->session; }

bool KSSL::reusingSession() const { return false; }

// what is wrong with the certificate; empty: nothing
QString KSSL::hostVerify() const {
	if (!d->ssl)
		return "no connection";
	X509 *x = SSL_get1_peer_certificate(d->ssl);
	if (!x)
		return "no certificate";
	X509_free(x);
	long r = SSL_get_verify_result(d->ssl);
	return r == X509_V_OK ? QString::null : QString(X509_verify_cert_error_string(r));
}

bool KSSL::hostAccepted() const {
	unsigned char md[SHA256_DIGEST_LENGTH];
	if (!s_hostAccepted || !d->id(md))
		return false;
	int n = s_hostAccepted->count;
	for (int i = 0; i < n && i < HostAccepted::Max; i++)
		if (!memcmp(s_hostAccepted->id[i], md, sizeof(md)))
			return true;
	return false;
}

void KSSL::hostAccept() {
	unsigned char md[SHA256_DIGEST_LENGTH];
	if (!s_hostAccepted || hostAccepted() || !d->id(md))
		return;
	int n = __sync_fetch_and_add(&s_hostAccepted->count, 1);
	if (n >= 0 && n < HostAccepted::Max)
		memcpy(s_hostAccepted->id[n], md, sizeof(md));
	else
		__sync_fetch_and_sub(&s_hostAccepted->count, 1);
}
#undef X509
#undef EVP_PKEY
#undef PKCS7
#undef PKCS12
