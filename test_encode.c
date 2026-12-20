/*
Name: Vinay Phopare
Project name:Stegnography
Date:11/10/2026
Batch:26018_328
*/

#include <stdio.h>
#include "decode.h"
#include "types.h"
#include "encode.h"
#include<string.h>
int main(int argc,char *argv[])
{
  if(check_operation_type(argv)==e_encode)
  {
    printf("INFO: Encoder operation is selected\n");
    EncodeInfo encfo;
    if(read_and_validate_encode_args(argv,&encfo)==e_success)
    {
      printf("INFO: Encoder read and validation argc is Successfully\n");
      do_encoding(&encfo);

    }
    else
    {
      printf("INFO:  Error in reading and validating encode argc\n");
    }

  }
  else if(check_operation_type(argv)==e_decode)
  {
    printf("INFO: decoder operation is selected\n");
         DecodeInfo decinfo;
   // DecodeInfo decinfo;
   if(read_and_validate_decode_args(argv,&decinfo)==e_success)
    {
      printf("INFO: Decoder read and validation argc is Successfully\n");
     // read_and_save_output_file_name(argv,&decinfo);
      read_and_save_output_file_name(argv,&decinfo);
      printf("INFO: Source image file name is %s\n",decinfo.output_fname);
      do_decoding(&decinfo);

    }
    else
    {
      printf("INFO: Error in reading and validating decode argc\n");
    }
  }
  else
  {
    printf("INFO: unsupported  operation \n");
    printf("*************Usage*******************\n");
    printf("To Encode: ./a.out <-e> <source_Img file> <secret file> <stego Img>\n");
    printf("To Decode: ./a.out <-d> <stego Img> <output txt file> \n");
    printf("*************************************\n");

  }

}
/* operation checking function*/
 OperationType check_operation_type(char *argv[])
{
 if(argv[1]!=NULL&&strcmp(argv[1],"-e")==0)
 {
  return e_encode;
 }
 else if(argv[1]!=NULL&&strcmp(argv[1],"-d")==0)
 {
  return e_decode;
 }
else
{
  return e_unsupported;
}
}