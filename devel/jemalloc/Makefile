PORTNAME=	jemalloc
DISTVERSION=	g20250514
CATEGORIES=	devel

MAINTAINER=	freebsd@instance-20250325-2006
COMMENT=	General purpose malloc(3) implementation
WWW=		https://jemalloc.net/

LICENSE=	BSD2CLAUSE
#LICENSE_FILE=

# Dont use pathfix, it strips DESTDIR
# LIBDIR has DESTDIR prepended.
USES=		autoreconf gmake
USE_GITHUB=	yes

OPTIONS_DEFINE=		DEBUG DOCS FILL STATS UTRACE
OPTIONS_DEFAULT=	DOCS FILL SHARED STATIC STATS UTRACE

OPTIONS_MULTI=			LIBRARIES
OPTIONS_MULTI_LIBRARIES=	SHARED STATIC

OPTIONS_SUB=	yes

FILL_DESC=		Support for junk/zero filling
SHARED_DESC=		Build shared library
STATIC_DESC=		Build static library
STATS_DESC=		Statistics calculation/reporting
UTRACE_DESC=		Enable utrace(2)-based tracing

DEBUG_CONFIGURE_ENABLE=		debug
DOCS_CONFIGURE_ENABLE=		doc
DOCS_BUILD_DEPENDS=		xsltproc:textproc/libxslt
FILL_CONFIGURE_ENABLE=		fill
SHARED_CONFIGURE_ENABLE=	shared
SHARED_VARS=			USE_LDCONFIG=yes
STATIC_CONFIGURE_ENABLE=	static
STATS_CONFIGURE_ENABLE=		stats
UTRACE_CONFIGURE_ENABLE=	utrace

GH_TAGNAME=	3c14707
GNU_CONFIGURE=	yes

CONFIGURE_ARGS+=	--with-version=0.0.0-0-g${GH_TAGNAME}

TEST_TARGET=	check

post-install-SHARED-on:
	${STRIP_CMD} ${STAGEDIR}${LOCALBASE}/lib/libjemalloc.so

.include <bsd.port.mk>
