PORTNAME?=	postgresql
DISTVERSION?=	17.5
# PORTREVISION must be ?= otherwise, all slave ports get this PORTREVISION and
# not their own.  Probably best to keep it at ?=0 when reset here too.
PORTREVISION?=	1
CATEGORIES?=	databases
MASTER_SITES=	PGSQL/source/v${DISTVERSION}
#DISTFILES+=	${PORTNAME}-${DISTVERSION}-docs.tar.bz:docs
PKGNAMESUFFIX?= ${PORTVERSION:R}${COMPONENT}

MAINTAINER?=	pgsql@FreeBSD.org
COMMENT?=	PostgreSQL is the most advanced open-source database available anywhere
WWW=		https://www.postgresql.org/

LICENSE=	PostgreSQL

CONFLICTS+=	${PORTNAME}1[^${PORTVERSION:R:C/.*([0-9]$)/\\1/}]*

##WRKSRC=		${WRKDIR}/postgresql-${DISTVERSION}
DIST_SUBDIR=	postgresql

OPTIONS_SUB=	yes

PKGINSTALL?=	${PKGDIR}/pkg-install${COMPONENT}
USE_PERL5=	build
USES+=		bison perl5 tar:bzip2 cpe
##.if !defined(NO_BUILD)
##GNU_CONFIGURE_MANPREFIX=${PREFIX}/share
##.endif

PG_USER?=	postgres
PG_GROUP?=	postgres
PG_UID?=	770

## Flagged for removal
##INCLUDES+=	-I${LOCALBASE}/include
##		--enable-thread-safety
##		PTHREAD_LIBS="-lpthread" \
##		LDFLAGS_SL="${LDFLAGS_SL}"
##LDFLAGS+=	-lpthread

PLIST=		${PKGDIR}/pkg-plist${COMPONENT}

INSTALL_DIRS?=	src/common src/timezone src/backend \
		src/backend/utils/mb/conversion_procs \
		src/backend/snowball src/backend/replication/libpqwalreceiver \
		src/backend/replication/pgoutput \
		src/bin/initdb src/bin/pg_ctl \
		src/bin/pg_archivecleanup src/bin/pg_basebackup \
		src/bin/pg_checksums \
		src/bin/pg_controldata src/bin/pg_resetwal src/pl \
		src/bin/pg_rewind \
		src/bin/pg_test_fsync src/bin/pg_test_timing \
		src/bin/pg_waldump src/bin/pg_upgrade

BUILD_DIRS?=	src/port ${INSTALL_DIRS}

#####################
# Server Only Base
#####################

.if !defined(CLIENT_ONLY) && !defined(SLAVE_ONLY)
SERVER_ONLY=	yes
COMPONENT=	-server
USE_RC_SUBR=	postgresql
USES+=		pgsql:${DISTVERSION:C/([0-9]\.?[0-9]).*/\1/g}
USERS=		${PG_USER}
GROUPS=		${PG_GROUP}
SUB_FILES+=	502.pgsql
.endif

#####################
# Server Only OPTIONS
#####################

.if defined(SERVER_ONLY)
OPTIONS_DEFINE=		DOCS DTRACE ICU LDAP LLVM TZDATA XML
OPTIONS_DEFAULT+=	ICU LLVM XML

ICU_DESC=	ICU Collation/Locale Support
LDAP_DESC=	LDAP Authentication Support
LLVM_DESC=	JIT Query Compilation Support
TZDATA_DESC=	Use internal timezone database
XML_DESC=	XML Datatype Support

DTRACE_MESON_ENABLED=	dtrace
DTRACE_LDFLAGS=		-lelf
#DTRACE_INSTALL_TARGET=	install

ICU_MESON_ENABLED=	icu
ICU_LIB_DEPENDS+=	libicudata.so:devel/icu
ICU_USES=		pkgconfig

LLVM_MESON_ENABLED=     llvm
LLVM_CONFIGURE_ENV=     LLVM_CONFIG=${LLVM_CONFIG} \
                        CLANG=${LOCALBASE}/bin/clang${LLVM_VERSION}
LLVM_USES=              llvm:min=11,lib
LLVM_VARS_ON=		INSTALL_DIRS+=src/backend/jit/llvm

#####################
# Server Version-Specific
#####################

.  if ${DISTVERSION:C/([0-9][0-9]).*/\1/g} >= 14
OPTIONS_DEFINE+=	LZ4
OPTIONS_DEFAULT+=	LZ4
LZ4_DESC=		LZ4 Compression Support
LZ4_MESON_ENABLED=	lz4
LZ4_LIB_DEPENDS=	liblz4.so:archivers/liblz4
.  endif

.  if ${DISTVERSION:C/([0-9][0-9]).*/\1/g} >= 15
OPTIONS_DEFINE+=	ZSTD
OPTIONS_DEFAULT+=	ZSTD
ZSTD_DESC=		ZSTD Compression Support
ZSTD_MESON_ENABLED=	zstd
ZSTD_LIB_DEPENDS=	libzstd.so:archivers/zstd
.  endif

.endif

####################
# Server & Client
####################

.if !defined(SLAVE_ONLY)
OPTIONS_DEFINE+=	DOCS GSSAPI NLS PAM SSL
GSSAPI_DESC=		GSSAPI Support from base (security/krb5)
NLS_DESC=		Native Language Support (i18n)
PAM_DESC=		PAM Support
SSL_DESC=		SSL support (OpenSSL)

OPTIONS_DEFAULT+=	SSL

GSSAPI_MESON_ENABLED=	gssapi
GSSAPI_USES=		gssapi:mit

PATCH_DIST_STRIP=-p1
.endif # !SLAVE_ONLY

LDAP_MESON_ENABLED=     ldap
LDAP_USES=              ldap

NLS_MESON_ENABLED=      nls
NLS_USES=               gettext

PAM_MESON_ENABLED=      pam

TZDATA_MESON_ARGS=      -Dsystem_tzdata==/usr/share/zoneinfo

SSL_USES=		ssl
SSL_MESON_ARGS=		-Dssl=openssl

XML_MESON_ENABLED=	libxml
XML_LIB_DEPENDS=	libxml2.so:textproc/libxml2

PLIST_SUB+=		PG_VERSION=${PORTVERSION:R} \
			PG_USER=${PG_USER} \
			PG_USER_regex=[[:<:]]${PG_USER}[[:>:]] \
			PG_GROUP=${PG_GROUP} \
			PG_GROUP_regex=[[:<:]]${PG_GROUP}[[:>:]]
SUB_LIST+=		PG_VERSION=${PORTVERSION:R} \
			PG_GROUP=${PG_GROUP} \
			PG_USER=${PG_USER} \
			PG_UID=${PG_UID}

.include <bsd.port.options.mk>

# For testing files in FILESDIR
.include <bsd.port.pre.mk>

.if defined(SERVER_ONLY)
pre-build:
#	@${SH} ${PKGINSTALL} ${PORTNAME} PRE-INSTALL
.endif

.if !defined(NO_BUILD) && !target(do-build)

do-build:
#	@ cd ${WRKSRC}/src/backend && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${MAKE_CMD} generated-headers
#	@ for dir in ${BUILD_DIRS}; do \
#		cd ${WRKSRC}/$${dir} && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${MAKE_CMD} ; \
#	done
.  if defined(CLIENT_ONLY)
#	@ cd ${WRKSRC}/doc && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${MAKE_CMD} man
.  endif
.  if exists(${FILESDIR}/pkg-message${COMPONENT}.in)
SUB_FILES+=	pkg-message${COMPONENT}
PKGMESSAGE=	${WRKSRC}/pkg-message${COMPONENT}
.  endif
.  if exists(${FILESDIR}/pkg-install${COMPONENT}.in)
SUB_FILES+=	pkg-install${COMPONENT}
.  endif

#post-patch:
#.  if defined(CLIENT_ONLY) && !defined(OPENSSL_PORT)
#	@${REINPLACE_CMD} \
#		-e '/^PKG_CONFIG_REQUIRES_PRIVATE = libssl libcrypto/d' \
#		${WRKSRC}/src/interfaces/libpq/Makefile
#.  endif

#do-install:
#	@for dir in ${INSTALL_DIRS}; do \
#	    cd ${WRKSRC}/$${dir} && \
#		${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${MAKE_CMD} ${MAKE_ARGS} ${INSTALL_TARGET}; \
#	done
#.  if defined(SERVER_ONLY)
#	@ ${MKDIR} ${STAGEDIR}${PREFIX}/share/postgresql ;\
#	${MKDIR} ${STAGEDIR}${PREFIX}/etc/periodic/daily ;\
#	${INSTALL_SCRIPT} ${WRKDIR}/502.pgsql \
#			${STAGEDIR}${PREFIX}/etc/periodic/daily
#.  endif # SERVER_ONLY
#.  if defined(CLIENT_ONLY)
#	@ cd ${WRKSRC}/src && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${MAKE_CMD} ${MAKE_ARGS} install-local
#	@ cd ${WRKSRC}/doc/src/sgml && ${COPYTREE_SHARE} "man1 man3 man7" ${STAGEDIR}${PREFIX}/share/man
#.  endif
#	@ if [ -r ${PKGMESSAGE} ]; then \
#		${MKDIR} ${STAGEDIR}${DOCSDIR} ;\
#		${INSTALL_DATA} ${PKGMESSAGE} ${STAGEDIR}${DOCSDIR}/README${COMPONENT} ;\
#	fi
.endif # !NO_BUILD

.if defined(SERVER_ONLY)
check:
	@if [ `id -u` != 0 ] ; then \
	  ${ECHO} "Running postgresql regressions tests" ;\
	  cd ${WRKSRC}; ${MAKE_CMD} check ;\
	 else \
	  ${ECHO} "You cannot run regression tests when postgresql is built as user root." ; \
	  ${ECHO} "Clean and rebuild the port as a regular user to run the tests." ;\
	 fi
.endif
.include <bsd.port.post.mk>
