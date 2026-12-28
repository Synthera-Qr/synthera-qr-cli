#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "qrcodegen.h"

/* Encode UTF-8 text into a QR code.
 * Returns malloc'd buffer: [size:i32_le][version:i32_le][modules size*size bytes], or NULL.
 * Caller frees with qr_free. */
uint8_t *qr_encode_text(const uint8_t *text, size_t len, int ecc) {
    if (!text) return NULL;
    int buf_len = qrcodegen_BUFFER_LEN_MAX;
    uint8_t *qrcode = (uint8_t *)malloc((size_t)buf_len);
    uint8_t *temp = (uint8_t *)malloc((size_t)buf_len);
    if (!qrcode || !temp) { free(qrcode); free(temp); return NULL; }

    char *s = (char *)malloc(len + 1);
    if (!s) { free(qrcode); free(temp); return NULL; }
    memcpy(s, text, len);
    s[len] = '\0';

    enum qrcodegen_Ecc e;
    switch (ecc) {
        case 0: e = qrcodegen_Ecc_LOW; break;
        case 1: e = qrcodegen_Ecc_MEDIUM; break;
        case 2: e = qrcodegen_Ecc_QUARTILE; break;
        case 3: e = qrcodegen_Ecc_HIGH; break;
        default: e = qrcodegen_Ecc_MEDIUM; break;
    }
    bool ok = qrcodegen_encodeText(s, temp, qrcode, e, qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX, qrcodegen_Mask_AUTO, false);
    free(s);
    free(temp);
    if (!ok) { free(qrcode); return NULL; }
    int size = qrcodegen_getSize(qrcode);
    int version = (size - 17) / 4;
    size_t n = (size_t)size * (size_t)size;
    uint8_t *out = (uint8_t *)malloc(8 + n);
    if (!out) { free(qrcode); return NULL; }
    /* store little-endian size/version */
    out[0] = (uint8_t)(size & 0xff);
    out[1] = (uint8_t)((size >> 8) & 0xff);
    out[2] = (uint8_t)((size >> 16) & 0xff);
    out[3] = (uint8_t)((size >> 24) & 0xff);
    out[4] = (uint8_t)(version & 0xff);
    out[5] = (uint8_t)((version >> 8) & 0xff);
    out[6] = (uint8_t)((version >> 16) & 0xff);
    out[7] = (uint8_t)((version >> 24) & 0xff);
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            out[8 + (size_t)y * (size_t)size + (size_t)x] = qrcodegen_getModule(qrcode, x, y) ? 1 : 0;
        }
    }
    free(qrcode);
    return out;
}

void qr_free(uint8_t *p) { free(p); }
