#ifndef STEGANOGRAPHY_H
#define STEGANOGRAPHY_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SECRET_BUFFER_SIZE 1
#define MAX_IMAGE_BUFFER_SIZE (8 * MAX_SECRET_BUFFER_SIZE)
#define MAX_FILE_SUFFIX 4
#define MAGICLEN 2
#define MAGICSTR "#*"

typedef unsigned int uint;

typedef enum{
    unsupported,
    encode_mode,
    decode_mode,
    help_mode
}OperationTpye;

typedef enum{
    success,
    failure
}Status;

typedef struct
{
    // Source Image Info
    char *src_image_fname;
     
    // Secret File Info
    char *secret_fname;
    uint size_secret_file;
    char exten_secret_file[MAX_FILE_SUFFIX];

    // Encoded File Info
    char *stego_image_fname;

}EncodeInfo;

typedef struct
{
    // Encoded File Info
    char *stego_image_fname;

    // Secret File Info
    char *secret_fname;
    uint size_secret_file;
    char exten_secret_file[MAX_FILE_SUFFIX];

}DecodeInfo;

void help_display();

OperationTpye check_mode(int, char *argv[]);

// Encode

Status validate_encode_arguments(int, char *argv[]);

char *return_exten(char*);

Status assign_encode_info(EncodeInfo*, int, char *argv[]);

void encode_byte(char, FILE*, FILE*);

void encode_uint(uint, FILE*, FILE*);

void encode(EncodeInfo*);

// Decode

Status validate_decode_arguments(int, char *argv[]);

Status assign_decode_info(DecodeInfo*, int, char *argv[]);

void decode_byte(char*, FILE*);

void decode_uint(uint*, FILE*);

Status decode(DecodeInfo*);

#endif