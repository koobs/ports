PORTNAME=	samurai
DISTVERSION=	1.3
PORTREVISION=	1
CATEGORIES=	devel
MASTER_SITES=	https://github.com/michaelforney/${PORTNAME}/releases/download/${DISTVERSION}/

MAINTAINER=	adamw@FreeBSD.org
COMMENT=	Ninja-compatible build tool written in C
WWW=		https://github.com/michaelforney/samurai

LICENSE=	APACHE20 MIT
LICENSE_COMB=	multi
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cpe
CPE_VENDOR=	${PORTNAME}_project

# Upstream Makefile passes -std=c99 without defining feature-test macros on
# the command line (relying on in-file #define _POSIX_C_SOURCE 200809L, which
# arrives too late under -D_FORTIFY_SOURCE=2 on FreeBSD) and omits BSD
# visibility required for getloadavg(3).
CFLAGS+=	-DHAVE_GETLOADAVG -D_XOPEN_SOURCE=700 -D__BSD_VISIBLE=1


PLIST_FILES=	bin/samu \
		share/man/man1/samu.1.gz

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/samu ${STAGEDIR}${PREFIX}/bin
	${INSTALL_MAN} ${WRKSRC}/samu.1 ${STAGEDIR}${PREFIX}/share/man/man1

.include <bsd.port.mk>
