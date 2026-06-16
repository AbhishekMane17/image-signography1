#ifndef DECODE_H
#define DECODE_H

#include "types.h"



#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4



typedef struct _DecodeInfo
{
    /* stego Image Info*/
    char *stego_image_fname;
    int extn_size;
    FILE *fptr_stego_image;
    uint bits_per_pixel;
    char image_data[MAX_IMAGE_BUF_SIZE];
     long size_stego_file;


    /* output File Info */
    char *output_fname;
    FILE *fptr_output;
    char extn_output_file[MAX_FILE_SUFFIX];
    char output_data[MAX_SECRET_BUF_SIZE];
    

  

}DecodeInfo;


/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);


/* Perform the Decoding */
Status do_decoding(DecodeInfo *decInfo);


/* Get File pointers for i/p and o/p files */
Status open_decodefiles(DecodeInfo *decInfo);

/* Decode  Magic String */
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo);

/* Decode stego file extenstion size*/
Status decode_stego_file_extn_size(int *extn_size, DecodeInfo *decInfo);


/* decode stigo file extenstion */
Status decode_stigo_file_extn(char *extn_output_file,DecodeInfo *decInfo);


/* decode stigo file extenstion */
Status decode_stego_file_size(long *size_stego_file,DecodeInfo *decInfo);


/* Decode secret file data*/
Status decode_stego_file_data(DecodeInfo *decInfo);



#endif