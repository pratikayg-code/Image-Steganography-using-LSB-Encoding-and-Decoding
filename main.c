/*
Name:        Pratika Y.G.
Start date:  10/10/2026
End date:    28/10/2026
description: Steganograpy  
*/

#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[]) // .aout -e <source_file> <secret_data_file> <optional>
{
    //step 1 -> check check_operation_type(argv[1]) is returning e_encode or not
        // yes -> EncodeInfo encInfo;
    if(check_operation_type(argv[1])==e_encode)
    {
        EncodeInfo encInfo;
        // check read_and_validate_encode_args(argv, &encInfo) is returning e_success or e_failure
        // failure -> print error msg and stop
        // success -> print success msg 
        // check do_encoding(&encInfo) is returning e_success or e_failure
        // failure -> print error msg and stop
        // success -> print success msg and stop
        if(read_and_validate_encode_args(argv, &encInfo)==e_success)
        {
            printf("Validation is done successfully\n");
            if(do_encoding(&encInfo)==e_success)
            {
                printf("Encoding is done successfully\n");
            }
            else 
               printf("Failed encoding\n");
        }
        else  
            printf("Failed validation\n");
    }

    //step 2 -> check check_operation_type(argv[1]) is returning e_decode or not
        // yes -> DecodeInfo decInfo;
        // check read_and_validate_decode_args(argv, &decInfo) is returning e_success or e_failure
        // failure -> print error msg and stop
        // success -> print success msg// check do_decoding(&decInfo) is returning e_success or e_failure
        // failure -> print error msg and stop
        // success -> print success msg and stop

    else if(check_operation_type(argv[1])==e_decode)
    {
        DecodeInfo decInfo;
        if(read_and_validate_decode_args(argv, &decInfo)==e_success)
        {
            printf("Validation is done successfully\n");
            if(do_decoding(&decInfo)==e_success)
            {
                printf("Decoding is done successfully\n");
            }
            else
                printf("Failed decoding\n");
        }
        else
            printf("Failed validation\n");
    }

    //step 3 -> if operation is neither e_encode nor e_decode
        // print unsupported operation
    else
    {
        printf("Unsupported operation\n");
    }

    return 0;
}

OperationType check_operation_type(char *symbol)
{
    //step 1 -> check symbol is -e or not
        // yes -> return e_encode
    if(strcmp(symbol, "-e")==0)
    {
        return e_encode;
    }
    
    // step 2 -> check symbol is -d or not
        // yes -> return e_decode
    if(strcmp(symbol, "-d")==0)
    {
        return e_decode;
    }
    
    // return e_unsupported
    return e_unsupported;
}
