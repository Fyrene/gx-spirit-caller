/* Test process only. Keep both LCDs in memory and emit one SHA-256 per LCD. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include "scanout.h"

static HCRYPTPROV provider;

static int hash_screen(const PcScreen *screen, char *out) {
    static const char digits[] = "0123456789abcdef";
    BYTE bytes[32];
    DWORD size = sizeof bytes;
    HCRYPTHASH hash;
    if (!CryptCreateHash(provider, CALG_SHA_256, 0, 0, &hash))
        return 0;
    int ok = CryptHashData(hash, (const BYTE *)screen, sizeof *screen, 0) &&
             CryptGetHashParam(hash, HP_HASHVAL, bytes, &size, 0) && size == sizeof bytes;
    CryptDestroyHash(hash);
    if (!ok)
        return 0;
    for (unsigned i = 0; i < size; ++i) {
        out[2*i] = digits[bytes[i] >> 4];
        out[2*i + 1] = digits[bytes[i] & 15];
    }
    out[64] = 0;
    return 1;
}

int test_hash_display(const PcDisplay *display) {
    static unsigned index;
    char upper[65], lower[65];
    if (!display)
        return !provider || CryptReleaseContext(provider, 0);
    if (!provider && !CryptAcquireContextA(&provider, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT))
        return 0;
    return hash_screen(&display->upper, upper) && hash_screen(&display->lower, lower) &&
           printf("%u %s %s\n", index++, upper, lower) > 0;
}
