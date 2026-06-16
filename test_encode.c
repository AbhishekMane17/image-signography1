#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "decode.h"


int main( int argc,char *argv[])
{
    EncodeInfo E1;
    DecodeInfo D1;

    if (argc < 2)
{
    printf("Invalid Option\nUsage:\n");
    printf("For Encoding : ./a.out -e beautiful.bmp secret.txt stego.bmp\n");
    printf("For Decoding : ./a.out -d stego.bmp output.txt\n");
    return 1;
}
    

 int choice= check_operation_type(argv);

if(choice==e_encode)
{

    if (argc < 4)
    {
        printf("Invalid Option\nUsage:\n");
        printf("For Encoding : ./a.out -e beautiful.bmp secret.txt stego.bmp\n");
        printf("For Decoding : ./a.out -d stego.bmp output.txt\n");
        return 1;
    }

    printf("Encoding is selected\n");

    if(read_and_validate_encode_args(argv, &E1)==e_success)
    {
        printf("INFO : Read and validate is success\n");

        if(do_encoding(&E1)==e_success)
        {
            printf("Encoding is successfull\n");
        }
        else
        {
            printf("Failed to encode\n");
            return 0;
        }
    }
    
    else
    {
        printf("Failed to read and validate encode args\n");
        return 0;
    }

}


else if(choice==e_decode)
{
    if (argc < 3)
    {
        printf("Invalid Option\nUsage:\n");
        printf("For Encoding : ./a.out -e beautiful.bmp secret.txt stego.bmp\n");
        printf("For Decoding : ./a.out -d stego.bmp output.txt\n");
        return 1;
    }

      printf("Decoding is selected\n");

      if(read_and_validate_decode_args(argv, &D1)==e_success)
      {
         printf("INFO : Read and validate is success\n");

         if(do_decoding(&D1)==e_success)
        {
            printf("Decoding is successfull\n");
            
        }
        else
        {
            printf("Failed to decode\n");
            return 0;
        }

      }
      else
      {
          printf("Failed to read and validate Decode args\n");
        return 0;
      }


}


else if(choice==e_unsupported)
{
    printf("Invalid Option\nUsage:\n");
    printf("For Encoding : ./a.out -e beautiful.bmp secret.txt stego.bmp\n");
    printf("For Decoding : ./a.out -d stego.bmp output.txt\n");
    
}


    return 0;
}

 OperationType check_operation_type(char *argv[])
    {

        if(strcmp(argv[1],"-e")==0)
        {
            return e_encode;
        }
        else if(strcmp(argv[1],"-d")==0)
        {
            return e_decode;
        }
        else
        {
            return e_unsupported;
        }

    }

