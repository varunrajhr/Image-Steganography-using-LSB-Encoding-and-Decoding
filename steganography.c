#include "steganography.h"

// Check mode of operation
OperationTpye check_mode(int argc, char *argv[])
{
    if(argc < 3)
    {
        if(argc == 2)
        {
            if(!strcmp(argv[1], "-h"))
                return help_mode;
        }
        printf("Enter valid number of arguments!\n");
        printf("Use argument -h\n");
        return unsupported;
    }
    if(!strcmp(argv[1], "-e"))
        return encode_mode;
    if(!strcmp(argv[1], "-d"))
        return decode_mode;
    printf("Wrong Arguments!\n");
    printf("Use argument -h\n");
    return unsupported;
}

void help_display()
{
    printf("USAGE:\n");
    printf("    To encode:          ./LSB_Steganography.exe -e <source_image.bmp> <secret_file.*> [output_image.bmp]\n");
    printf("    To decode:          ./LSB_Steganography.exe -d <encoded_image.bmp> [output_file_name.*]\n");
    printf("OPTION:\n");
    printf("    -e  encode mode.\n");
    printf("    -d  decode mode.\n");
    printf("ARGUMENTS:\n");
    printf("    <source_image.bmp>      Required source image file of extension .bmp.\n");
    printf("    <secret_file.*>         Secret file to be encoded in the image of any type.\n");
    printf("    <encoded_image.bmp>     Encoded image file to be decoded.\n");
    printf("    [output_image.bmp]      Optional encoded output image file name.\n");
    printf("    [output_file_name.*]    Optional output file name.\n");
}

char *return_exten(char * arg)
{
    char *exten = arg;
    while(*exten)
        exten++;
    while(*exten != '.' && exten != arg)
        exten--;
    return exten;
}