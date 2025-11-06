#include <stdlib.h>
#include <unistd.h> 
#include <string.h>
#include "../include/base64.h"

#define OPT_STRING "edf"
#define USAGE "Usage:\n./[executable name] [-e / -d] [text]\n./[executable name] [-e / -d] [-f] [in_file] [out_file]"

enum FLAG{
   ENCODE = 1,
   DECODE = 2,
   OP_FILE = 4
};

int has_flag(int flags, enum FLAG flag){
   return (flags & flag) == flag;
}

int has_decode_or_encode(int flags){
   return has_flag(flags, ENCODE) || has_flag(flags, DECODE);
}

void process_text(char ** argv, enum FLAG decode_encode){
   char * data = argv[optind];
   size_t data_length = strlen(data);

   size_t coded_data_length;
   char * coded_data = 
      (decode_encode == ENCODE)
      ? base64_encode(data, data_length, &coded_data_length) 
      : base64_decode(data, data_length, &coded_data_length);
      
   printf("%s\n", coded_data);
   free(coded_data);
}

void process_files(char ** argv, enum FLAG decode_encode){
   FILE * in_file = fopen(argv[optind++], "rb");
   if (in_file == NULL){
      printf("Unable to open in file.\n");
      return;
   }

   FILE * out_file = fopen(argv[optind], "wb");
   if (out_file == NULL){
      printf("Unable to open out file.\n");
      fclose(in_file);
      return;
   }

   int code_result = -1;
   if (decode_encode == ENCODE){
      code_result = base64_encode_f(in_file, out_file);
   }else{
      code_result = base64_decode_f(in_file, out_file);
   }

   if (code_result == -1){
      printf("Unable to encode/decode in file to out file.\n");
   }else{
      printf("Encode/decode success.\n");
   }

   fclose(in_file);
   fclose(out_file);
}

int main(int argc, char ** argv){
   int opt = -1;
   int flags = 0;
   while ((opt = getopt(argc, argv, OPT_STRING)) != -1){
      switch (opt)
      {
      case 'e':
         flags |= ENCODE;
         break;
      case 'd':
         flags |= DECODE;
         break;
      case 'f':
         flags |= OP_FILE;
         break;
      default:
         break;
      }
   }

   if (has_flag(flags, ENCODE) && has_flag(flags, DECODE)){
      printf("You may only encode or decode text or files.\n%s", USAGE);
      return EXIT_FAILURE;
   }

   enum FLAG decode_encode;
   int remaining_args = argc - optind;
   if (has_flag(flags, OP_FILE) && has_decode_or_encode(flags) && remaining_args >= 2){
      decode_encode = has_flag(flags, ENCODE) ? ENCODE : DECODE;
      process_files(argv, decode_encode);
      return EXIT_SUCCESS;
   }else if (has_decode_or_encode(flags) && remaining_args >= 1){
      decode_encode = has_flag(flags, ENCODE) ? ENCODE : DECODE;
      process_text(argv, decode_encode);
      return EXIT_SUCCESS;
   }else{
      printf("Invalid Usage.\n%s", USAGE);
      return EXIT_FAILURE;
   }

   return EXIT_SUCCESS;
}