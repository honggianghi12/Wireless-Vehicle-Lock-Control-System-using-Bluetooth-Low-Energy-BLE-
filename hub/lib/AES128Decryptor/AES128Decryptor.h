#ifndef AES128DECRYPTOR_H
#define AES128DECRYPTOR_H

#include <Arduino.h>

class AES128Decryptor {
  private:
    uint8_t key[16];
  public:
    AES128Decryptor(const unsigned char *k);
    // decrypt single 16-byte block; input must be 16 bytes
    // output buffer must be at least 17 bytes (null-terminated)
    bool decryptBlock(const uint8_t *input16, uint8_t *output16);
};

#endif
