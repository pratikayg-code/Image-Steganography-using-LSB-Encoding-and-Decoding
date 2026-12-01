#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"

/* Read and validate decoding arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // step 1 -> check argv[2] is having .bmp or not
    // yes -> store filename in decInfo
    // no -> return e_failure
    if(strstr(argv[2], ".bmp")==NULL)
    {
        return e_failure;
    }
    decInfo->stego_image_fname = argv[2];

    // step 2 -> check argv[3] is available or not
    // yes -> store filename in decInfo
    // no -> return e_failure

    if(argv[3]==NULL)
    {
        return e_failure;
    }

    decInfo->output_image_fname = argv[3];

    return e_success;
}

/* Open files */
Status open_decode_files(DecodeInfo *decInfo)
{
    // step 1 -> open stego image in read mode
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    // step 2 -> check whether file opened successfully or not
    if(decInfo->fptr_stego_image == NULL)
    {
        return e_failure;
    }

    return e_success;
}

/* Perform decoding */
Status do_decoding(DecodeInfo *decInfo)
{
    char output_fname[256];

    // step 1 -> check open_decode_files(decInfo) is returning e_success or not
    if(open_decode_files(decInfo) != e_success)
    {
        printf("Error unable to open stego image\n");
        return e_failure;
    }
    printf("Stego image opened successfully\n");

    // step 2 -> call decode_magic_string(MAGIC_STRING, decInfo)
    if(decode_magic_string(MAGIC_STRING, decInfo) != e_success)
    {
        printf("Error decoding magic string\n");
        return e_failure;
    }
    printf("Magic string decoded successfully\n");

    // step 3 -> call decode_secret_file_extn_size(decInfo)
    if(decode_secret_file_extn_size(decInfo) != e_success)
    {
        printf("Error decoding extension size\n");
        return e_failure;
    }
    //printf("Extension size = %d\n", decInfo->size_extn_secret_file);

    // step 4 -> call decode_secret_file_extn(decInfo)
    if(decode_secret_file_extn(decInfo) != e_success)
    {
        printf("Error decoding secret file extension\n");
        return e_failure;
    }
    printf("Secret file extension decoded successfully\n");

    // step 5 -> combine output filename and extension
    snprintf(output_fname, sizeof(output_fname), "%s%s",
             decInfo->output_image_fname,
             decInfo->extn_secret_file);

    // step 6 -> open output file in write mode
    decInfo->fptr_output_image = fopen(output_fname, "wb");

    if(decInfo->fptr_output_image == NULL)
    {
        printf("Error unable to create output file\n");
        return e_failure;
    }
    printf("Output file created successfully\n");

    // step 7 -> call decode_secret_file_size(decInfo)
    if(decode_secret_file_size(decInfo) != e_success)
    {
        printf("Error decoding secret file size\n");
        return e_failure;
    }

    // step 8 -> call decode_secret_file_data(decInfo)
    if(decode_secret_file_data(decInfo) != e_success)
    {
        printf("Error decoding secret file data\n");
        return e_failure;
    }
    printf("Secret file data decoded successfully\n");

    // return e_success
    return e_success;
}

/* Decode magic string */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char image_buffer[8];
    char data;

    // step 1 -> skip 54 bytes of BMP header
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    // step 2 -> repeat loop for magic string length
    for(int i = 0; magic_string[i] != '\0'; i++)
    {
        // step 3 -> read 8 bytes from stego image
        fread(image_buffer, 8, 1, decInfo->fptr_stego_image);

        // step 4 -> decode one character
        decode_byte_from_lsb(image_buffer, &data);

        // step 5 -> compare decoded character with magic string
        if(data != magic_string[i])
        {
            return e_failure;
        }
    }

    return e_success;
}

/* Decode extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    int size = 0;

    fread(image_buffer, 32, 1, decInfo->fptr_stego_image);

    decode_size_from_lsb(image_buffer, &size);

    // check extension size
    if(size <= 0 || size >= sizeof(decInfo->extn_secret_file))
    {
        return e_failure;
    }

    decInfo->size_extn_secret_file = size;

    return e_success;
}

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char data;

    // step 1 -> repeat loop for extension size
    for(int i = 0; i < decInfo->size_extn_secret_file; i++)
    {
        // step 2 -> read 8 bytes
        fread(image_buffer, 8, 1, decInfo->fptr_stego_image);

        // step 3 -> decode one character
        decode_byte_from_lsb(image_buffer, &data);

        // step 4 -> store character in extension array
        decInfo->extn_secret_file[i] = data;
    }

    // step 5 -> add null character
    decInfo->extn_secret_file[decInfo->size_extn_secret_file] = '\0';
    

    return e_success;
}

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    int size = 0;

    // step 1 -> read 32 bytes
    fread(image_buffer, 32, 1, decInfo->fptr_stego_image);

    // step 2 -> decode size
    decode_size_from_lsb(image_buffer, &size);

    // step 3 -> store secret file size
    decInfo->size_secret_file = size;

    return e_success;
}

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char data;

    // step 1 -> repeat loop for secret file size
    for(long i = 0; i < decInfo->size_secret_file; i++)
    {
        // step 2 -> read 8 bytes
        fread(image_buffer, 8, 1, decInfo->fptr_stego_image);

        // step 3 -> decode one character
        decode_byte_from_lsb(image_buffer, &data);

        // step 4 -> write decoded character into output file
        fwrite(&data, 1, 1, decInfo->fptr_output_image);
    }

    return e_success;
}

/* Decode one byte from LSB */
Status decode_byte_from_lsb(char *image_buffer, char *data)
{
    unsigned char value = 0;

    // step 1 -> repeat loop 8 times
    for(int i = 0; i < 8; i++)
    {
        // step 2 -> extract LSB
        // step 3 -> shift value left by 1
        // step 4 -> combine LSB using OR
        value = (value << 1) | ((unsigned char)image_buffer[i] & 1);
    }

    // step 5 -> store decoded character
    *data = value;
    //printf("Decoded character: %c\n", *data);

    return e_success;
}

/* Decode size from LSB */
Status decode_size_from_lsb(char *imageBuffer, int *size)
{
    unsigned int value = 0;

    // step 1 -> repeat loop 32 times
    for(int i = 0; i < 32; i++)
    {
        // step 2 -> extract LSB
        // step 3 -> shift value left by 1
        // step 4 -> combine LSB using OR
        value = (value << 1) | ((unsigned char)imageBuffer[i] & 1);
    }

    // step 5 -> store decoded size
    *size = (int)value;

    return e_success;
}
