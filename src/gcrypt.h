// TRAAITT Compatibility Stub for gcrypt.h
// Minimal stub for compilation

#pragma once

#include <stddef.h>

// Minimal gcrypt stubs
typedef void *gcry_error_t;
typedef void *gcry_mpi_t;
typedef void *gcry_sexp_t;
typedef void *gcry_md_hd_t;

// Algorithm definitions
#define GCRY_MD_SHA256 8
#define GCRY_MD_FLAG_SECURE 1

#define GPG_ERR_NO_ERROR 0

// S-expression functions
inline void gcry_sexp_release(gcry_sexp_t sexp) {}
inline gcry_error_t gcry_sexp_build(gcry_sexp_t *retsexp, size_t *erroff, const char *format, ...) { return nullptr; }
inline gcry_sexp_t gcry_sexp_find_token(gcry_sexp_t list, const char *tok, size_t toklen) { return nullptr; }

// Message digest functions
inline gcry_error_t gcry_md_open(gcry_md_hd_t *hd, int algo, unsigned int flags) { return nullptr; }
inline void gcry_md_close(gcry_md_hd_t hd) {}
inline void gcry_md_putc(gcry_md_hd_t hd, int c) {}
inline void gcry_md_write(gcry_md_hd_t hd, const void *buffer, size_t length) {}
inline unsigned char *gcry_md_read(gcry_md_hd_t hd, int algo) { static unsigned char dummy[32] = {0}; return dummy; }
inline unsigned int gcry_md_get_algo_dlen(int algo) { return 32; }
