#ifndef EH_SHA256_H
#define EH_SHA256_H

// ESP-IDF 6 ships mbedTLS 4, which removed the legacy SHA-256 API that ESPFileUpdater 1.6.0 uses.
// These helpers provide the same five operations on top of PSA Crypto under distinct names, so they
// never collide with the SDK's own mbedTLS declarations.

#include <psa/crypto.h>
#include <stddef.h>
#include <stdint.h>

struct ehSha256Ctx {
  psa_hash_operation_t op;
  int started;
};

static inline void ehSha256_init(ehSha256Ctx* ctx) {
  ctx->op = psa_hash_operation_init();
  ctx->started = 0;
}

static inline void ehSha256_free(ehSha256Ctx* ctx) {
  if (ctx->started) psa_hash_abort(&ctx->op);
  ctx->started = 0;
}

static inline int ehSha256_starts(ehSha256Ctx* ctx, int is224) {
  (void)is224;
  if (psa_crypto_init() != PSA_SUCCESS) return -1;
  if (psa_hash_setup(&ctx->op, PSA_ALG_SHA_256) != PSA_SUCCESS) return -1;
  ctx->started = 1;
  return 0;
}

static inline int ehSha256_update(ehSha256Ctx* ctx, const unsigned char* input, size_t ilen) {
  return psa_hash_update(&ctx->op, input, ilen) == PSA_SUCCESS ? 0 : -1;
}

static inline int ehSha256_finish(ehSha256Ctx* ctx, unsigned char output[32]) {
  size_t len = 0;
  psa_status_t st = psa_hash_finish(&ctx->op, output, 32, &len);
  ctx->started = 0;
  return st == PSA_SUCCESS ? 0 : -1;
}

#endif // EH_SHA256_H
