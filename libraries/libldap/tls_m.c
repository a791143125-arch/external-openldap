/* tls_m.c - Handle tls/ssl using mbedtls */
/* $OpenLDAP$ */
/* This work is part of OpenLDAP Software <http://www.openldap.org/>.
 *
 * Copyright 2008-2021 The OpenLDAP Foundation.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted only as authorized by the OpenLDAP
 * Public License.
 *
 * A copy of this license is available in the file LICENSE in the
 * top-level directory of the distribution or, alternatively, at
 * <http://www.OpenLDAP.org/license.html>.
 */

#include "portable.h"

#ifdef HAVE_MBEDTLS

#include "ldap_config.h"

#include <stdio.h>

#include <ac/stdlib.h>
#include <ac/errno.h>
#include <ac/socket.h>
#include <ac/string.h>
#include <ac/ctype.h>
#include <ac/time.h>
#include <ac/unistd.h>
#include <ac/param.h>
#include <ac/dirent.h>

#include "ldap-int.h"
#include "ldap-tls.h"

#include <mbedtls/ssl.h>
#include <mbedtls/version.h>

typedef struct tlsm_ctx {
	mbedtls_ssl_config *ssl_config;
	//gnutls_certificate_credentials_t cred;
	//gnutls_dh_params_t dh_params;
	unsigned long verify_depth;
	int refcount;
	//int reqcert;
	//gnutls_priority_t prios;
#ifdef LDAP_R_COMPILE
	ldap_pvt_thread_mutex_t ref_mutex;
#endif
} tlsm_ctx;

typedef struct tlsm_session {
	mbedtls_ssl_context ssl_ctx;
	tlsm_ctx *config;
} tlsm_session;

#ifdef LDAP_R_COMPILE
static void tlsm_thr_init( void )
{
}
#endif /* LDAP_R_COMPILE */

/*
 * Initialize TLS subsystem. Should be called only once.
 */
static int
tlsm_init( void )
{
	return 0;
}

/*
 * Tear down the TLS subsystem. Should only be called once.
 */
static void
tlsm_destroy( void )
{
}

static tls_ctx *
tlsm_ctx_new( struct ldapoptions *lo )
{
	tlsm_ctx *ctx;

	ctx = ber_memcalloc ( 1, sizeof (*ctx) );
	if ( ctx ) {
		ctx->refcount = 1;
		mbedtls_ssl_config_init(ctx->ssl_config);
#ifdef LDAP_R_COMPILE
		ldap_pvt_thread_mutex_init( &ctx->ref_mutex );
#endif
	}
	return (tls_ctx *)ctx;
}

static void
tlsm_ctx_ref( tls_ctx *ctx )
{
	tlsm_ctx *c = (tlsm_ctx *)ctx;
	LDAP_MUTEX_LOCK( &c->ref_mutex );
	c->refcount++;
	LDAP_MUTEX_UNLOCK( &c->ref_mutex );
}

static void
tlsm_ctx_free ( tls_ctx *ctx )
{
	tlsm_ctx *c = (tlsm_ctx *)ctx;
	int refcount;

	if ( !c ) return;

	LDAP_MUTEX_LOCK( &c->ref_mutex );
	refcount = --c->refcount;
	LDAP_MUTEX_UNLOCK( &c->ref_mutex );
	if ( refcount )
		return;

	mbedtls_ssl_config_free(c->ssl_config);
	ber_memfree ( c );
}

/*
 * initialize a new TLS context
 */
static int
tlsm_ctx_init( struct ldapoptions *lo, struct ldaptls *lt, int is_server, char *errmsg )
{
	// Set all options for the connection
	return 0;
}

static tls_session *
tlsm_session_new( tls_ctx *ctx, int is_server )
{
	tlsm_ctx *c = (tlsm_ctx *)ctx;
	tlsm_session *session;

	session = ber_memcalloc ( 1, sizeof (*session) );
	if ( !session )
		return NULL;

	session->config = c;

	mbedtls_ssl_init(&(session->ssl_ctx));

	return (tls_session *)session;
}

static int
tlsm_session_connect( LDAP *ld, tls_session *sess, const char *name_in )
{
	return 0;
}

static int
tlsm_session_accept( tls_session *sess )
{
	return 0;
}

static int
tlsm_session_upflags( Sockbuf *sb, tls_session *sess, int rc )
{
	return 0;
}

static char *
tlsm_session_errmsg( tls_session *sess, int rc, char *buf, size_t len )
{
	return NULL;
}

static int
tlsm_session_my_dn( tls_session *sess, struct berval *der_dn )
{
	return 0;
}

static int
tlsm_session_peer_dn( tls_session *sess, struct berval *der_dn )
{
	return 0;
}

static int
tlsm_session_chkhost( LDAP *ld, tls_session *sess, const char *name_in )
{
	return 0;
}

static int
tlsm_session_strength( tls_session *sess )
{
	return 0;
}

static int
tlsm_session_unique( tls_session *sess, struct berval *buf, int is_server)
{
	return 0;
}

static int
tlsm_session_endpoint( tls_session *sess, struct berval *buf, int is_server )
{
	return 0;
}

static const char *
tlsm_session_version( tls_session *sess )
{
	return NULL;
}

static const char *
tlsm_session_cipher( tls_session *sess )
{
	return NULL;
}

static int
tlsm_session_peercert( tls_session *sess, struct berval *der )
{
	return 0;
}

static int
tlsm_session_pinning( LDAP *ld, tls_session *sess, char *hashalg, struct berval *hash )
{
	return 0;
}

/*
 * TLS support for LBER Sockbufs
 */

struct tls_data {
	Sockbuf_IO_Desc		*sbiod;
};


static int
tlsm_sb_setup( Sockbuf_IO_Desc *sbiod, void *arg )
{
	return 0;
}

static int
tlsm_sb_remove( Sockbuf_IO_Desc *sbiod )
{
	return 0;
}

static int
tlsm_sb_close( Sockbuf_IO_Desc *sbiod )
{
	return 0;
}

static int
tlsm_sb_ctrl( Sockbuf_IO_Desc *sbiod, int opt, void *arg )
{
	return 0;
}

static ber_slen_t
tlsm_sb_read( Sockbuf_IO_Desc *sbiod, void *buf, ber_len_t len)
{
	return 0;
}

static ber_slen_t
tlsm_sb_write( Sockbuf_IO_Desc *sbiod, void *buf, ber_len_t len)
{
	return 0;
}

static Sockbuf_IO tlsm_sbio =
{
	tlsm_sb_setup,		/* sbi_setup */
	tlsm_sb_remove,		/* sbi_remove */
	tlsm_sb_ctrl,		/* sbi_ctrl */
	tlsm_sb_read,		/* sbi_read */
	tlsm_sb_write,		/* sbi_write */
	tlsm_sb_close		/* sbi_close */
};

tls_impl ldap_int_tls_impl = {
	"OpenSSL",

	tlsm_init,
	tlsm_destroy,

	tlsm_ctx_new,
	tlsm_ctx_ref,
	tlsm_ctx_free,
	tlsm_ctx_init,

	tlsm_session_new,
	tlsm_session_connect,
	tlsm_session_accept,
	tlsm_session_upflags,
	tlsm_session_errmsg,
	tlsm_session_my_dn,
	tlsm_session_peer_dn,
	tlsm_session_chkhost,
	tlsm_session_strength,
	// tlsm_session_unique,
	// tlsm_session_endpoint,
	// tlsm_session_version,
	// tlsm_session_cipher,
	// tlsm_session_peercert,
	// tlsm_session_pinning,

	&tlsm_sbio,

#ifdef LDAP_R_COMPILE
	tlsm_thr_init,
#else
	NULL,
#endif

	0
};

#endif /* HAVE_MBEDTLS */
