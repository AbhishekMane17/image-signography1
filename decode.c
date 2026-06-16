#include<stdio.h>
#include "decode.h"
#include<string.h>
#include "types.h"
#include "common.h"



Status open_decodefiles(DecodeInfo *decInfo)
{

   // read stego.bmp file
    decInfo->fptr_stego_image= fopen(decInfo->stego_image_fname, "rb");
    // Do Error handling

    if (decInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

    	return e_failure;
    }


    // open output.txt in write mode

    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");
    // Do Error handling
    if (decInfo->fptr_output == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n",decInfo->output_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}



Status read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo)
{
     if((strstr(argv[2],".bmp"))!=NULL)
     {
        decInfo->stego_image_fname=argv[2];
     }

     else
     {
        return e_failure;
     }

     
     if(argv[3]!=NULL)
     {
        decInfo->output_fname=argv[3];
     }

     else
     {
        // decInfo->output_fname="output.txt";
         decInfo->output_fname="default.txt";
     }

        return e_success;

}

char decode_byte_from_lsb(char *image_buffer)
{
    char data = 0;

    for (int i = 0; i < 8; i++)
    {
        data |= ((image_buffer[i] & 1) << i);
    }

    return data;
}

Status decode_magic_string(char *magic_string, DecodeInfo *decInfo)
{

   //encode_data_to_image(magic_string, strlen(magic_string),decInfo);
       // return e_success;

       char decoded_str[strlen(magic_string)+1];

       fseek(decInfo->fptr_stego_image,54,SEEK_SET);

        for (int i = 0; i < strlen(magic_string); i++)
        {

       fread(decInfo->image_data, 1,8, decInfo->fptr_stego_image);
       decoded_str[i]= decode_byte_from_lsb(decInfo->image_data);

        }

        decoded_str[strlen(magic_string)] = '\0';
        

      if (strcmp(decoded_str, magic_string) == 0)
     {
        return e_success;
     }
   
     else
    {
        return e_failure;
    }

}

Status decode_stego_file_extn_size(int *size, DecodeInfo *decInfo)
{

      int extn_size=0;
      char str[32];

      fread(str,1,32,decInfo->fptr_stego_image);

      for(int i=0;i<32;i++)
      {
        extn_size|= ((str[i]&1)<<i);
      }

      *size=extn_size;

      return e_success;


}

Status decode_stigo_file_extn(char *extn_output_file,DecodeInfo *decInfo)
{

    // 54 + 8*magic string length + 32 bits for extn_size already read)
    int new_size=54+ 8* strlen(MAGIC_STRING)+32;

    fseek(decInfo->fptr_stego_image,new_size,SEEK_SET);

 for(int i=0;i<decInfo->extn_size;i++)
 {

    fread(decInfo->image_data,1,8,decInfo->fptr_stego_image);

    extn_output_file[i]=decode_byte_from_lsb(decInfo->image_data);

 }

 extn_output_file[decInfo->extn_size] = '\0';

    return e_success;

}

Status decode_stego_file_size(long *size_stego_file,DecodeInfo *decInfo)
{
     long file_size=0;
     char str[32];

    fread(str,1,32,decInfo->fptr_stego_image);

    for(int i=0;i<32;i++)
    {
        file_size|=((long)(str[i]&1)<<i);
    }

    *size_stego_file=file_size;

    return e_success;
}

Status decode_stego_file_data(DecodeInfo *decInfo)
{
     char ch;

     for(long i=0;i<decInfo->size_stego_file;i++)
     {
        fread(decInfo->image_data,1,8,decInfo->fptr_stego_image);

        ch=decode_byte_from_lsb(decInfo->image_data);

        fputc(ch, decInfo->fptr_output);
     }

return e_success;

}

Status do_decoding(DecodeInfo *decInfo)
{
    if (open_decodefiles(decInfo) == e_failure)
    {
        printf("Failed to open decode files\n");
        return e_failure;
    }

    if (decode_magic_string(MAGIC_STRING, decInfo) == e_success)
    {
        printf("Magic string decoded successfully\n");



     if(decode_stego_file_extn_size(&decInfo->extn_size, decInfo)==e_success)
    {
        printf("Decoded stego file extension size successfully\n");

        if(decode_stigo_file_extn(decInfo->extn_output_file, decInfo)==e_success)
        {
            printf("Decoded stego file extension successfully\n");

            if(decode_stego_file_size(&decInfo->size_stego_file, decInfo)==e_success)
            {
               printf("Decoded stego file size successfully\n");
              // printf("Secret file size = %ld\n", decInfo->size_stego_file);


               if(decode_stego_file_data(decInfo)==e_success)
               {
                printf("Decoded stego file data successfully\n");
               }
               else
               {
                 printf(" Failed to decode stego file data\n");
                 return e_failure;
               }
            }
            else
            {
              printf("Failed to decode stego file size\n");   
              return e_failure;
            }
        }
        else
        {
            printf("Failed to decode stego file extension\n");
            return e_failure;
        }
    }
    else
    {
         printf("Failed to decode stego file extension size\n");
        return e_failure;
    }

    }
     else
    {
        printf("Failed to decode Magic string\n");
        return e_failure;
    }
 
    
return e_success;

}


