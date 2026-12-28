#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "quirc/quirc.h"

/* Decode first QR code from 8-bit grayscale image.
 * Returns malloc'd UTF-8 string (caller frees with qr_free_str) or NULL. */
char *qr_decode_luma(const uint8_t *gray, size_t gray_len, int w, int h) {
    (void)gray_len;
    if (!gray || w <= 0 || h <= 0) return NULL;
    struct quirc *q = quirc_new();
    if (!q) return NULL;
    if (quirc_resize(q, w, h) < 0) { quirc_destroy(q); return NULL; }
    int qw = 0, qh = 0;
    uint8_t *buf = quirc_begin(q, &qw, &qh);
    if (!buf) { quirc_destroy(q); return NULL; }
    for (int y = 0; y < qh; y++) {
        for (int x = 0; x < qw; x++) {
            uint8_t v = 0;
            if (x < w && y < h) v = gray[(size_t)y * (size_t)w + (size_t)x];
            buf[(size_t)y * (size_t)qw + (size_t)x] = v;
        }
    }
    quirc_end(q);
    int count = quirc_count(q);
    for (int i = 0; i < count; i++) {
        struct quirc_code code;
        struct quirc_data data;
        quirc_extract(q, i, &code);
        quirc_decode_error_t err = quirc_decode(&code, &data);
        if (err == QUIRC_SUCCESS) {
            int len = data.payload_len;
            char *out = (char *)malloc((size_t)len + 1);
            if (!out) { quirc_destroy(q); return NULL; }
            memcpy(out, data.payload, (size_t)len);
            out[len] = '\0';
            quirc_destroy(q);
            return out;
        }
    }
    quirc_destroy(q);
    return NULL;
}

void qr_free_str(char *p) { free(p); }
