# bsd.local.mk.sample - Sandbox for local modification to ports framework.
#
# To use this feature, copy this file to Mk/bsd.local.mk, and modify as required
#

.if !defined(_POSTMKINCLUDED) && !defined(Local_Pre_Include)

Local_Pre_Include=	bsd.local.mk

#
# Here is where any code that needs to run at bsd.port.pre.mk inclusion
# time should live.
#

# Note: This setup is for testing purposes only and not ready
# for committing to the ports tree in this state.

.if !empty(WITH_LTO)

# Gotta figure out how to make this non-recursive/dependency loop
#.if !empty(.CURDIR:M/*/ports*/devel/binutils)
# Need binutils:strip at the moment
#BUILD_DEPENDS+=${LOCALBASE}/bin/strip:devel/binutils
#.endif

AR=     llvm-ar
RANLIB= llvm-ranlib
NM=     llvm-nm
OBJDUMP=llvm-objdump

# binutils strip is the only one that doesnt fata/error on LTO bitcode
STRIP_CMD=${LOCALBASE}/bin/strip
BINARY_ALIAS+=	strip=${STRIP_CMD}

.if !empty(USES:Mlibtool)
.endif

LTO_TOOLCHAIN+=	AR=${AR} \
		RANLIB=${RANLIB} \
		NM=${NM} \
		OBJDUMP=${OBJDUMP} \
		STRIP=${STRIP_CMD}

MAKE_ENV+=              ${LTO_TOOLCHAIN}
.if defined(GNU_CONFIGURE)
CONFIGURE_ARGS+=        ${LTO_TOOLCHAIN}
CONFIGURE_ENV+=		ac_cv_prog_STRIP=${STRIP_CMD} \
			ac_cv_path_STRIP=${STRIP_CMD}
.elif defined(HAS_CONFIGURE)
CONFIGURE_ENV+=         ${LTO_TOOLCHAIN}
.endif
.endif

.endif # !defined(_POSTMKINCLUDED) && !defined(Local_Pre_Include)

.if defined(_POSTMKINCLUDED) && !defined(Local_Post_Include)

Local_Post_Include=	bsd.local.mk

#
# here is where any code that needs to run at bsd.port.post.mk inclusion
# time should live.
#

.endif # defined(_POSTMKINCLUDED) && !defined(Local_Post_Include)
