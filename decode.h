#ifndef DECODE_H
#define DECODE_H
#include<stdio.h>
#include"types.h"

typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname; 
    FILE *fptr_stego_image;

    //Output image info
    char *output_image_fname;
    FILE *fptr_output_image;

    //Secret file info
    char extn_secret_file[5];
    int size_extn_secret_file; 
    char secret_data[100];    
    long size_secret_file;   
}DecodeInfo;

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decInfo);

/* Remove Magic String */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/*Decode extension size*/
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* decode a byte from LSB of image data array */
Status decode_byte_from_lsb(char *image_buffer, char *data);

// Decode a size from lsb
Status decode_size_from_lsb(char *imageBuffer, int *size);

#endif