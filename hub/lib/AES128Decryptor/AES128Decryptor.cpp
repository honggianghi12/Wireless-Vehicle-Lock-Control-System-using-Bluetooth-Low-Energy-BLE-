#include "AES128Decryptor.h"
#include "mbedtls/aes.h"

AES128Decryptor::AES128Decryptor(const unsigned char *k) {
  for (int i=0;i<16;i++) key[i]=k[i];
}

bool AES128Decryptor::decryptBlock(const uint8_t *input16, uint8_t *output16) {
  mbedtls_aes_context aes;
  mbedtls_aes_init(&aes);
  int ret = mbedtls_aes_setkey_dec(&aes, key, 128);
  if (ret != 0) {
    mbedtls_aes_free(&aes);
    return false;
  }
  ret = mbedtls_aes_crypt_ecb(&aes, MBEDTLS_AES_DECRYPT, input16, output16);
  mbedtls_aes_free(&aes);
  return (ret == 0);
}
