#include <stdio.h>
// Must be multiple of 4
#define MAX_BUF 5012 

// Map decimal to base64 characters
const static char ENCODE_LOOKUP_TABLE[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

// Map ASCII characters to base64 value
const static char DECODE_LOOKUP_TABLE[] = {
    80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80,
    80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80,
    80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 62, 80, 80, 80, 63,
    52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 80, 80, 80, 64, 80, 80,
    80,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 80, 80, 80, 80, 80,
    80, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
    41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 80, 80, 80, 80, 80
};

char * base64_encode(const char *, size_t, size_t *);
char * base64_decode(const char *, size_t, size_t *);
int base64_f(FILE *, FILE *, char * (*) (const char *, size_t, size_t *));
int base64_encode_f(FILE *, FILE *);
int base64_decode_f(FILE *, FILE *);