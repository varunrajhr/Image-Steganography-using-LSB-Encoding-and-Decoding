#include "steganography.h"

Status validate_decode_arguments(int argc, char *argv[])
{
    if(argc < 3)
    {
        printf("Not enough arguments!\n");
        return failure;
    }

    if(argc > 4)
    {
        printf("Too many arguments!\n");
        return failure;
    }

    char *temp = return_exten(argv[2]);
    if(temp == argv[2])
    {
        printf("No extension for image file!\n");
    }
    if(strcmp(temp, ".bmp"))
    {
        printf("Extension of image should be .bmp!\n");
        return failure;
    }

    FILE *stegofptr = fopen(argv[2], "r");

    if(stegofptr == NULL)
    {
        perror("Cannot open image file!\n");
        return failure;
    }

    char signature[2];
    fread(signature, 1, 2, stegofptr);

    if(!(signature[0] == 'B' && signature[1] == 'M'))
    {
        printf("Image file signature mismatch!\n");
        fclose(stegofptr);
        return failure;
    }

    fclose(stegofptr);
    
    return success;
}

Status assign_decode_info(DecodeInfo *decinf, int argc, char *argv[])
{
    decinf->stego_image_fname = argv[2];

    FILE *stegoptr = fopen(decinf->stego_image_fname, "r");

    uint bits_per_pixel;
    fseek(stegoptr, 28, SEEK_SET);
    fread(&bits_per_pixel, 2, 1, stegoptr);
    
    if(!(bits_per_pixel == 24))
    {
        printf("Unsupported bits per pixel!\n");
        fclose(stegoptr);
        return failure;
    }

    int width;
    fseek(stegoptr, 18, SEEK_SET);
    fread(&width, 4, 1, stegoptr);
    if(width%4)
    {
        printf("Resolution width must be divisible by 4!\n");
        fclose(stegoptr);
        return failure;
    }

    uint compresison;
    fseek(stegoptr, 30, SEEK_SET);
    fread(&compresison, 4, 1, stegoptr);
    if(compresison)
    {
        printf("Image has compression!\n");
        fclose(stegoptr);
        return failure;
    }

    fclose(stegoptr);

    if(argc < 4)
    {
        printf("No secret file name given, Assigning a default file name!\n");
        decinf->secret_fname = "Decoded_file";
    }
    else
        decinf->secret_fname = argv[3];

    return success;
}

Status decode(DecodeInfo *decinf)
{
    FILE *stegoptr = fopen(decinf->stego_image_fname, "r");

    uint DataOffset;
    fseek(stegoptr, 10, SEEK_SET);
    fread(&DataOffset, 4, 1, stegoptr);

    fseek(stegoptr, DataOffset, SEEK_SET);

    // Decode magic string
    char magic_str[MAGICLEN];
    for(int i = 0; i < MAGICLEN; i++)
        decode_byte(&magic_str[i], stegoptr);

    if(strcmp(magic_str, MAGICSTR))
    {
        printf("Magic String not found!\n");
        printf("Image is not encoded with secret information!\n");
        return failure;
    }

    uint len_exten;
    decode_uint(&len_exten, stegoptr);

    char exten[len_exten+1];
    for(int i = 0; i < len_exten; i++)
        decode_byte(&exten[i], stegoptr);
    exten[len_exten] = '\0';

    char secret_file_name[strlen(decinf->secret_fname) + len_exten + 1];
    strcpy(secret_file_name, decinf->secret_fname);

    char *temp = secret_file_name;
    while(*temp != '.' && *temp)
        temp++;
    *temp = '\0';

    strcat(secret_file_name, ".");
    strcat(secret_file_name, exten);
    FILE *secptr = fopen(secret_file_name, "w");

    uint secret_file_size;
    decode_uint(&secret_file_size, stegoptr);

    for(int i = 0; i < secret_file_size; i++)
    {
        char sec_ch = 0;
        decode_byte(&sec_ch, stegoptr);
        fwrite(&sec_ch, 1, 1, secptr);
    }

    fclose(stegoptr);
    fclose(secptr);
}

void decode_byte(char *dbyte, FILE *stegoptr)
{
    for(int j = 0; j < 8; j++)
    {
        char byte;
        fread(&byte, 1, 1, stegoptr);
        if(byte & 1)
            *dbyte |= 1<<j;
        else
            *dbyte &= ~(1<<j);
    }
}

void decode_uint(uint *pnum, FILE *stegoptr)
{
    *pnum = 0;
    for(int i = 0; i < sizeof(uint)*8; i++)
    {
        char byte;
        fread(&byte, 1, 1, stegoptr);
        if(byte & 1)
            *pnum |= 1<<i;
    }
}