#include "steganography.h"

Status validate_encode_arguments(int argc, char *argv[])
{
    if(argc > 5)
        printf("Too many arguments!\n");

    // Check bmp extension
    char *exten = return_exten(argv[2]);
    if(exten == argv[2])
    {
        printf("No file extension!\n");
        return failure;
    }
    if(strcmp(exten, ".bmp"))
    {
        printf("Extension of source image should be .bmp!\n");
        return failure;
    }

    // Check source image is present
    FILE *srcfptr = fopen(argv[2], "r");
    if(srcfptr == NULL)
    {
        perror("Cannot open source image file! ");
        return failure;
    }

    // Signature Check (i.e Check first two bytes is B and M)
    char signature[2];
    fread(signature, 1, 2, srcfptr);
    if(signature[0] != 'B' || signature[1] != 'M')
    {
        printf("Image file signature mismatch!\n");
        fclose(srcfptr);
        return failure;
    }

    fclose(srcfptr);

    // Check secret file present
    FILE *secfptr = fopen(argv[3], "r");
    if(secfptr == NULL)
    {
        perror("Cannot open secret file!\n");
        return failure;
    }

    // Check secret file extension lenght (<=3)
    exten = return_exten(argv[3]);
    if(exten == argv[3])
    {
        printf("No extension for secret file!\n");
        fclose(secfptr);
        return failure;
    }
    if(strlen(exten) > MAX_FILE_SUFFIX)
    {
        printf("Secret file extension length too long!\n");
        fclose(secfptr);
        return failure;
    }

    fclose(secfptr);

    // Check extension for optional 5th argument for output file name
    if(argc == 5)
    {
        exten = return_exten(argv[4]);
        if(exten == argv[4])
        {
            printf("No extension for secret file!\n");
            return failure;
        }
        if(strcmp(exten, ".bmp"))
        {
            printf("Invalid file extension of output image file!\n");
            return failure;
        }
    }
    return success;
}

Status assign_encode_info(EncodeInfo *encinf, int argc, char *argv[])
{
    // Assigning source image info
    // Source image file name 
    encinf->src_image_fname = argv[2];
    FILE *ptr_src_image = fopen(encinf->src_image_fname, "r");
    
    // Calculate image size
    uint width;
    uint height;
    fseek(ptr_src_image, 18, SEEK_SET);
    fread(&width, 4, 1,ptr_src_image);
    fread(&height, 4, 1, ptr_src_image);
    uint image_size = width * height * 3;

    // Read Bits Per Pixel from BMP File Header
    uint bits_per_pixel;
    fseek(ptr_src_image, 28, SEEK_SET);
    fread(&bits_per_pixel, 2, 1, ptr_src_image);
    if(!(bits_per_pixel == 24))
    {
        printf("Incompatible Bits per Pixel!\n");
        fclose(ptr_src_image);
        return failure;
    }

    // Check width % 4 == 0 else will have padding bytes for 24bpp
    if(width%4)
    {
        printf("Resolution width must be divisible by 4!\n");
        fclose(ptr_src_image);
        return failure;
    }

    // Read compression config
    uint compression;
    fread(&compression, 4, 1, ptr_src_image);
    if(compression != 0)
    {
        printf("Source image has compression!\n");
        fclose(ptr_src_image);
        return failure;
    }

    fclose(ptr_src_image);

    // Assigning secret file name
    encinf->secret_fname = argv[3];
    FILE *ptr_secret_file = fopen(encinf->secret_fname, "r");

    // Size of secret file
    fseek(ptr_secret_file, 0, SEEK_END);
    encinf->size_secret_file = ftell(ptr_secret_file);

    // Secret file extension
    char *temp = argv[3];
    while(*temp++ != '.');
    strcpy(encinf->exten_secret_file, temp);

    fclose(ptr_secret_file);

    // Check if secret file can be encoded into the source image
    if((encinf->size_secret_file + MAGICLEN + strlen(encinf->exten_secret_file) + 8) * 8  > image_size)
    {
        printf("Secret file too big to be stored in the image file\n");
        return failure;
    }

    // Assign optional stegofile info, if not present then assign a default file name
    if(argc != 5)
    {
        printf("No stego file name given, Assigning default file name\n");
        encinf->stego_image_fname = "Stego_image.bmp";
    }
    else
        encinf->stego_image_fname = argv[4];
}

void encode(EncodeInfo *encinf)
{
    // Open source file in read mode and output file in write mode
    FILE *ptr_src_image = fopen(encinf->src_image_fname, "r");
    FILE *ptr_stego_image = fopen(encinf->stego_image_fname, "w");

    // Calculate Total source image file size
    fseek(ptr_src_image, 0, SEEK_END);
    uint src_file_size = ftell(ptr_src_image);

    // Obtain DataOffset from header of bmp
    uint DataOffset;
    fseek(ptr_src_image, 10, SEEK_SET);
    fread(&DataOffset, 4, 1, ptr_src_image);

    rewind(ptr_src_image);

    // Copy header file to output as it is
    char *buffer = malloc(DataOffset);
    fread(buffer, 1, DataOffset, ptr_src_image);
    fwrite(buffer, 1, DataOffset, ptr_stego_image);
    free(buffer);

    // Encode magic string
    char *magic_string = MAGICSTR;
    for(int i = 0; i < MAGICLEN; i++)
        encode_byte(magic_string[i], ptr_src_image, ptr_stego_image);

    // Encode secret file extension length
    uint exten_size = strlen(encinf->exten_secret_file);
    encode_uint(exten_size, ptr_src_image, ptr_stego_image);

    // Encode secret file extension
    for(int i = 0; i < exten_size; i++)
        encode_byte(encinf->exten_secret_file[i], ptr_src_image, ptr_stego_image);

    // Encode secret file size
    encode_uint(encinf->size_secret_file, ptr_src_image, ptr_stego_image);

    // create and store secret file contents to a buffer
    char *secret_buffer = malloc(encinf->size_secret_file);
    FILE *ptr_secret_file = fopen(encinf->secret_fname, "r");
    fread(secret_buffer, 1, encinf->size_secret_file, ptr_secret_file);

    // Encode secret file data 
    for(int i = 0; i < encinf->size_secret_file; i++)
        encode_byte(secret_buffer[i], ptr_src_image, ptr_stego_image);

    free(secret_buffer);

    uint Encoded_file_last_byte = ftell(ptr_src_image);

    // Calculate reamining source image bytes and copy as it is to output file
    uint remaining_size = src_file_size - Encoded_file_last_byte;
    char *remaining_bytes = malloc(remaining_size);

    fread(remaining_bytes, 1, remaining_size, ptr_src_image);
    fwrite(remaining_bytes, 1, remaining_size, ptr_stego_image);

    free(remaining_bytes);

    fclose(ptr_src_image);
    fclose(ptr_secret_file);
    fclose(ptr_stego_image);
}

void encode_byte(char ebyte, FILE *ptr_src_image, FILE *ptr_stego_image)
{
    for(int j = 0; j < 8; j++)
    {
        char byte;
        fread(&byte, 1, 1, ptr_src_image);
        if(ebyte & (1<<j))
            byte |= 1;
        else
            byte &= ~1;
        fwrite(&byte, 1, 1, ptr_stego_image);
    }
}

void encode_uint(uint num, FILE *ptr_src_image, FILE *ptr_stego_image)
{
    for(int i = 0; i < sizeof(uint)*8; i++)
    {
        char byte;
        fread(&byte, 1, 1, ptr_src_image);
        if(num & (1<<i))
            byte |= 1;
        else
            byte &= ~1;
        fwrite(&byte, 1, 1, ptr_stego_image);
    }
}