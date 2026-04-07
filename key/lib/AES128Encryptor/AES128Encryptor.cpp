#include "AES128Encryptor.h"

// Simple AES implementation for ESP32
#include "mbedtls/aes.h"

AES128Encryptor::AES128Encryptor(const unsigned char *key)
{
    for (int i = 0; i < 16; i++)
    {
        this->key[i] = key[i];
    }
}

void AES128Encryptor::encrypt(const unsigned char *input, unsigned char *output)
{
    mbedtls_aes_context aes;
    mbedtls_aes_init(&aes);
    mbedtls_aes_setkey_enc(&aes, this->key, 128);
    mbedtls_aes_crypt_ecb(&aes, MBEDTLS_AES_ENCRYPT, input, output);
    mbedtls_aes_free(&aes);
}

// String AES128Encryptor::encryptToString(const String &input)

// {
//     unsigned char paddedInput[16] = {0};
//     unsigned char encrypted[16] = {0};

//     int len = input.length();
//     if (len > 16)
//         len = 16;
//     for (int i = 0; i < len; i++)
//     {
//         paddedInput[i] = input.charAt(i);
//     }

//     encrypt(paddedInput, encrypted);

//     String result = "";
//     for (int i = 0; i < 16; i++)
//     {
//         if (encrypted[i] < 16)
//             result += "0";
//         result += String(encrypted[i], HEX);
//     }
//     return result;
// }