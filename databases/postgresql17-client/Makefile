PORTNAME=	postgresql
PORTREVISION=	0

COMMENT=	PostgreSQL database (client)

MASTERDIR=	${.CURDIR}/../postgresql17-server

USES=		meson ninja pkgconfig
USE_LDCONFIG=	yes

CLIENT_ONLY=	yes
COMPONENT=	-client

BUILD_DIRS=	config src/include src/interfaces src/port src/bin/pg_amcheck \
		src/bin/pg_dump src/bin/psql src/bin/scripts src/bin/pg_config \
		src/bin/pgbench src/makefiles src/test/regress
INSTALL_DIRS=	${BUILD_DIRS}

OPTIONS_DEFINE+=	DOCS LIBEDIT
LIBEDIT_DESC=		Use BSD-licensed libedit over GPL readline

DOCS_MESON_ENABLED=	docs
DOCS_BUILD_DEPENDS=	docbook-xml>0:textproc/docbook-xml \
			docbook-xsl>=0:textproc/docbook-xsl \
			xmllint:textproc/libxml2 \
			xsltproc:textproc/libxslt
LIBEDIT_MESON_TRUE=	libedit_preferred
LIBEDIT_USES=		libedit
LIBEDIT_USES_OFF=	readline

MESON_ARGS+=		-Dbsd_auth=disabled \
			-Dbonjour=disabled \
			-Ddocs_pdf=disabled \
			-Dldap=disabled \
			-Dpltcl=disabled \
			-Dselinux=disabled \
			-Dsystemd=disabled \
			-Dtap_tests=disabled

.include "${MASTERDIR}/Makefile"
