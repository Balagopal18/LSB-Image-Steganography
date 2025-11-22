#ifndef DECODE_H
#define DECODE_H

#include "types.h"           // Contains user defined types

typedef struct _DecodeInfo
{
    /* Encoded image file */
    char *encoded_image_fname;
    FILE *fptr_encoded_image;

    /* Output image file */
    char *output_fname;
    FILE *fptr_output;
    char extn_output_file[5];
    char buffer[5];
    char output_data[100];
    long extn_output_size;
    long size_encoded_file;

} DecodeInfo;


/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for only i/p file */
Status open_files_decode(DecodeInfo *decInfo);

/* Get file size */
uint get_file_size(FILE *fptr);

/* Skip bmp image header */
Status skip_bmp_header(FILE *fptr_src_image);

/* Decode store Magic String */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* Decode secret file extenstion */
Status decode_encoded_file_extn(DecodeInfo *encInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Converts 32 bytes of data in arr to 4 bytes of integer */
Status decode_int_to_lsb(char arr[], int* res);//32 byte

/* converts 8byte of data in arr to one byte character */
Status byte_to_lsb_decode(char arr[], char* res);

/* Decode secret file extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Get File pointers for only o/p file */
Status open_and_check(DecodeInfo *decInfo);

#endif
