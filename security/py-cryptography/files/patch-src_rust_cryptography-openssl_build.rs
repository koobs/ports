--- src/rust/cryptography-openssl/build.rs.orig	2025-05-05 07:29:45 UTC
+++ src/rust/cryptography-openssl/build.rs
@@ -33,7 +33,7 @@ fn main() {
         println!("cargo:rustc-cfg={cfg_name}");
         if env::var_os("CARGO_CFG_UNIX").is_some() {
             match env::var("CARGO_CFG_TARGET_OS").as_deref() {
-                Ok("macos") => println!("cargo:rustc-link-lib=c++"),
+                Ok("macos") | Ok("freebsd") => println!("cargo:rustc-link-lib=c++"), 
                 _ => println!("cargo:rustc-link-lib=stdc++"),
             }
         }
