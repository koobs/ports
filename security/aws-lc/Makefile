PORTNAME=	aws-lc
PORTVERSION=	1.57.1
DISTVERSIONPREFIX=	v
CATEGORIES=	security

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	AWS libcrypto
WWW=		https://github.com/aws/aws-lc

# It is actually (APACHE20 or ISCL) and BSD3CLAUSE and MIT and OpenSSL
LICENSE=	APACHE20 BSD3CLAUSE ISCL MIT OpenSSL
LICENSE_COMB=	multi
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake pathfix

CFLAGS+=	-Wno-error
CMAKE_OFF=	BUILD_TESTING \
		ENABLE_DATA_INDEPENDENT_TIMING \
		ENABLE_FIPS_ENTROPY_CPU_JITTER \
		MY_ASSEMBLER_IS_TOO_OLD_FOR_512AVX \
		MY_ASSEMBLER_IS_TOO_OLD_FOR_AVX \
		ENABLE_PRE_SONAME_BUILD
CMAKE_ON=	BUILD_LIBSSL \
		BUILD_SHARED_LIBS \
		BUILD_TOOL \
		DISABLE_GO \
		DISABLE_PERL

USE_GITHUB=	yes
GH_ACCOUNT=	aws

CONFLICTS_INSTALL=	boringssl libressl* openssl*

PORTSCOUT=	limit:^[0-9]*\.

#post-install:
#	${MV} ${STAGEDIR}${PREFIX}/lib/libcrypto.so ${STAGEDIR}${PREFIX}/lib/libcrypto.so.1
#	${RLN} ${STAGEDIR}${PREFIX}/lib/libcrypto.so.1 ${STAGEDIR}${PREFIX}/lib/libcrypto.so
#	${MV} ${STAGEDIR}${PREFIX}/lib/libssl.so ${STAGEDIR}${PREFIX}/lib/libssl.so.1
#	${RLN} ${STAGEDIR}${PREFIX}/lib/libssl.so.1 ${STAGEDIR}${PREFIX}/lib/libssl.so

.include <bsd.port.mk>
