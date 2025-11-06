#include "../include/base64.h"
#include <stdlib.h>
#include <string.h>

char * base64_encode(const char * data, size_t data_length, size_t * encoded_length){
    *encoded_length = 4 * ((data_length + 2) / 3);

    char * encoded_data = (char *) malloc(*encoded_length + 1);
    if (encoded_data == NULL){
        return NULL; 
    }

    size_t i = 0, j = 0; 
    while (i < data_length){
        unsigned int octet_a = data[i];
        unsigned int octet_b = (i + 1 < data_length) ? data[i + 1] : 0;
        unsigned int octet_c = (i + 2 < data_length) ? data[i + 2] : 0;
        
        // Combine into one number for easier processing
        unsigned int triple = (octet_a << 16) | (octet_b << 8) | (octet_c);
        
        // And with 0x3F to clear upper bits
        int index_one = (triple >> 18) & 0x3F; 
        int index_two = (triple >> 12) & 0x3F; 
        int index_three = (triple >> 6) & 0x3F; 
        int index_four = triple & 0x3F; 
        
        encoded_data[j] = ENCODE_LOOKUP_TABLE[index_one];
        encoded_data[j + 1] = ENCODE_LOOKUP_TABLE[index_two];
        encoded_data[j + 2] = (i + 1 >= data_length) ? '=' : ENCODE_LOOKUP_TABLE[index_three];
        encoded_data[j + 3] = (i + 2 >= data_length) ? '=' : ENCODE_LOOKUP_TABLE[index_four];

        i += 3; 
        j += 4;
    }
    
    // Actual length
    *encoded_length = j;
    encoded_data[*encoded_length] = '\0';
    return encoded_data;
}

char * base64_decode(const char * encoded_data, size_t encoded_length, size_t * decoded_length){
    // Length isn't exact but, only needs to never underestimate
    *decoded_length = (encoded_length / 4) * 3;

    char * decoded_data = (char *) malloc(*decoded_length + 1);
    if (decoded_data == NULL){
        return NULL;
    }

    size_t i = 0, j = 0;
    while (i < encoded_length){
        unsigned int sextet_a = DECODE_LOOKUP_TABLE[encoded_data[i]];
        unsigned int sextet_b = DECODE_LOOKUP_TABLE[encoded_data[i + 1]];
        unsigned int sextet_c = DECODE_LOOKUP_TABLE[encoded_data[i + 2]];
        unsigned int sextet_d = DECODE_LOOKUP_TABLE[encoded_data[i + 3]];

        // Group 24 bits together
        unsigned int quad = (sextet_a << 18) | (sextet_b << 12) | (sextet_c << 6) | (sextet_d);

        decoded_data[j++] = (quad >> 16) & 0xFF;

        if (encoded_data[i + 2] != '='){
            decoded_data[j++] = (quad >> 8) & 0xFF;
        }

        if (encoded_data[i+3] != '='){
            decoded_data[j++] = quad & 0xFF;
        }

        i += 4;
    }

    // Actual length
    *decoded_length = j;
    decoded_data[*decoded_length] = '\0';
    return decoded_data;
}

/*
Applies a base64 function f to a file.
Returns:
    1 - on success (EOF or success completely writing),
   -1 - on failure
*/
int base64_f(FILE * in_file, FILE * out_file, char * (*base64_f_ptr)(const char *, size_t, size_t *)) {
    char buf[MAX_BUF];
    size_t bytes_read;
    size_t encoded_length = 0;

    while ((bytes_read = fread(buf, 1, MAX_BUF, in_file)) > 0) {
        char * data = (*base64_f_ptr)(buf, bytes_read, &encoded_length);
        if (data == NULL) {
            return -1;
        }

        if (fwrite(data, 1, encoded_length, out_file) != encoded_length) {
            free(data);
            return -1;
        }

        free(data);
    }

    return 1;
}

int base64_encode_f(FILE * in_file, FILE * out_file){
    return base64_f(in_file, out_file, &base64_encode);
}

int base64_decode_f(FILE * in_file, FILE * out_file){
    return base64_f(in_file, out_file, &base64_decode);
}