#include <stdio.h>
#include "steganography.h"

int main(int argc, char *argv[])
{
    OperationTpye ret = check_mode(argc, argv);
    if(ret == unsupported)
        return 1;

    if(ret == help_mode)
    {
        help_display();
    }
    else if(ret == encode_mode)
    {
        printf("Encode Mode\n");
        if(validate_encode_arguments(argc, argv) == failure)
            return 2;

        printf("Encode Arguments valid\n");
        
        EncodeInfo encodeinfo;

        if(assign_encode_info(&encodeinfo, argc, argv) == failure)
            return 3;

        printf("Assigning encode info successfull\n");
        
        encode(&encodeinfo);

        printf("Encoding Successful!\n");
    }
    else
    {
        printf("Decode Mode\n");

        if(validate_decode_arguments(argc, argv) == failure)
            return 4;
        
        printf("Decode Arguments Valid\n");

        DecodeInfo decodeinfo;

        if(assign_decode_info(&decodeinfo, argc, argv) == failure)
            return 5;

        printf("Assigning decode info successful\n");

        if(decode(&decodeinfo) == failure)
            return 6;
        printf("Decoding Successful!\n");
    }

    return 0;
}