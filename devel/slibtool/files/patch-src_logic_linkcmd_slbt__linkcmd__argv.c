Link in-tree ELF shared libraries directly by path and preserve trailing -L flags.

1. Pass in-tree ELF DSOs directly to the linker (matching -module handling)
   instead of splitting into -L<dir> -l<name>, preventing -L/usr/local/lib
   in LDFLAGS from shadowing newly built libraries during live upgrades.

2. Preserve trailing -L flags during link argument finalization for linkers
   such as ld.lld that apply -L search paths globally across the command line.

--- src/logic/linkcmd/slbt_linkcmd_argv.c.orig	2026-12-26 10:36:19 UTC
+++ src/logic/linkcmd/slbt_linkcmd_argv.c
@@ -454,8 +454,10 @@ slbt_hidden int slbt_exec_link_adjust_argument_vector(
 				dlen = strlen(dctx->cctx->settings.dsoprefix);
 
-				/* -module? (todo: non-portable usage, display warning) */
-				if (strncmp(++slash,dctx->cctx->settings.dsoprefix,dlen)) {
-					*--slash = '/';
+				/* -module or ELF dso: link directly by path to avoid -L shadowing */
+				*slash = '/';
+				if ((!slbt_host_objfmt_is_coff(dctx)
+						&& !slbt_host_objfmt_is_macho(dctx))
+						|| strncmp(slash + 1,dctx->cctx->settings.dsoprefix,dlen)) {
 					strcpy(*carg,arg);
 					*aarg++ = *carg++;
 				} else {
@@ -1007,24 +1009,12 @@ slbt_hidden int slbt_exec_link_finalize_argument_vecto
 	if (ectx->dlpreopen)
 		*dst++ = ectx->dlpreopen;
 
-	/* join all other args, eliminate no-op linker path args */
+	/* join all other args (preserve trailing -L for linkers like lld) */
 	src = aargv;
 	cap = aarg;
 
 	for (; src<cap; ) {
-		if ((src[0][0] == '-') && (src[0][1] == 'L')) {
-			for (larg=0,rarg=src; *rarg && !larg; rarg++)
-				if ((rarg[0][0] == '-') && (rarg[0][1] == 'l'))
-					larg = rarg;
-
-			if (larg) {
-				*dst++ = *src++;
-			} else {
-				src++;
-			}
-		} else {
-			*dst++ = *src++;
-		}
+		*dst++ = *src++;
 	}
 
 	/* replace -lltdl with -lsltdl as needed */
