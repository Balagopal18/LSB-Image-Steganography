#include <stdio.h>
#include "decode.h"
#include "types.h"
#include <string.h>
#include "common.h"

Status open_files_decode(DecodeInfo *decInfo)           //function to open file
{
    printf("INFO: Opening required Files\n");
    decInfo->fptr_encoded_image = fopen(decInfo->encoded_image_fname, "r");      //opening the encoded file(.bmp)
	if (decInfo->fptr_encoded_image == NULL)            //if file not opened
	{
		fprintf(stderr, "Decoding: ./a.out -d <.bmp file> [output file]\n");      //error message
		return e_failure;        //return e_failure
	}
    printf("INFO: Opened %s\n",decInfo->encoded_image_fname);
    return e_success;            //if file opened successfully .... return e_success
}

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)      //function to read and validate the CLA(files passed as arguments)
{
    // Validate source image file (.bmp)
    if (argv[2] == NULL)                                 //if user doesnot enter any file name in CLA then...its error
    {
        fprintf(stderr, "Decoding: ./a.out -d <.bmp file> [output file]\n");       //error message
        return e_failure;
    }

    char *bmp_ext = strstr(argv[2], ".bmp");        //if .bmp is not present, it returns NULL
    if (bmp_ext == NULL || strcmp(bmp_ext, ".bmp") != 0)
    {
        fprintf(stderr, "Decoding: ./a.out -d <.bmp file> [output file]\n");
        return e_failure;
    }
    decInfo->encoded_image_fname = argv[2];         //storing the encoded file name in structure member
    
    //validating destination image file
    if (argv[3] == NULL)             //if the user did not enter any files 
    {
        printf("INFO: Output File not mentioned. Creating real_msg.txt as default file\n");
        decInfo->output_fname = "real_msg.txt";          //default file name
        return e_success;                                //return e_success
    }

    char *dot = strrchr(argv[3], '.');        // find last '.'
    if (dot == NULL)                          //if file syntax is not correct
    {
        fprintf(stderr, "Decoding: ./a.out -d <.bmp file> [output file]\n");       //display error message
        return e_failure;                     //return e_failure
    }

    // Allowed extensions ....user can pass any of these
    if (!(strcmp(dot, ".txt") == 0 || strcmp(dot, ".c") == 0 || strcmp(dot, ".h") == 0 || strcmp(dot, ".sh") == 0))
    {
        fprintf(stderr, "Decoding: ./a.out -d <.bmp file> [output file]\n");    //error msg
        return e_failure;         //return e_failure ... if extension is not valid
    }
    decInfo->output_fname = argv[3];         //saving output file name
    return e_success;
}

Status skip_bmp_header(FILE *fptr_src_image)         //function to skip the header(54 Bytes) from input file 
{
    fseek(fptr_src_image, 54, SEEK_SET);
    return e_success;
}

Status decode_magic_string(const char *magic_string , DecodeInfo *decInfo)      //function to decode magic string 
{
    printf("INFO: Decoding Magic String Signature\n");
    char ch;
    char arr[8];
    char magic[10];
    int i=0;
    for( ; i<strlen(magic_string) ; i++)        //loop runs for length of magic string
    {
        fread(arr,1,8,decInfo->fptr_encoded_image);        //get 8bytes of data from input file
        byte_to_lsb_decode(arr,&ch);            //function call where - 8bytes converted to 1byte
        magic[i]=ch;                            //store that ch in a temp array
    }
    magic[i]='\0';                              //store null at last
    if(strcmp(magic, MAGIC_STRING) == 0)        //if magic strings are same the return e_success
    {
        printf("INFO: Done\n");
        return e_success;
    }
    printf("INFO: Fail\n");
    return e_failure;                            //else, return e_failure
}

Status byte_to_lsb_decode(char arr[], char* res)          //coverts 8bytes to 1byte character 
{
    for(int i=0 ; i<8 ; i++)                     //loop runs for 8 times ... each for 1byte operation
    {
        *res = ((*res) << 1) | (arr[i] & 1);     //logic to convert 8bytes data to 1byte 
    }
    return e_success;
}

Status decode_int_to_lsb(char arr[], int* res)           //converts 32bytes to 4byte of integer 
{
    for(int i=0 ; i<32 ; i++)                    //loop runs for 32 times
    {
        *res = ((*res) << 1) | (arr[i] & 1);     //logic to convert 32bytes data to 4bytes of data 
    }
    return e_success;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)           //function to extract encoded extension file size
{
    printf("INFO: Decoding Output File Extension Size\n");
    int size = 0;
    char arr[32];
    fread(arr,1,32,decInfo->fptr_encoded_image);         //getting 32bytes from encoded image
    decode_int_to_lsb(arr,&size);                        //function call where - 32bytes converted to 4byte
    decInfo->extn_output_size = size;                    //storing the size to structure member
    printf("INFO: Done\n");
    return e_success;                                    //return e_success
}

Status decode_encoded_file_extn(DecodeInfo *decInfo)        //function to extract encoded file extension
{
    printf("INFO: Decoding Output File Extension\n");
    char ch=0;
    char arr[8];
    for(int i=0 ; i<decInfo->extn_output_size ; i++)          //loop runs till extension output size
    {
        fread(arr,1,8,decInfo->fptr_encoded_image);           //get 8bytes of data from input file
        byte_to_lsb_decode(arr,&ch);           //converts 8bytes of data to 1byte character
        decInfo->buffer[i]=ch;                 //keep updating the ch to buffer(structure member)
    }
    printf("INFO: Done\n");
    return e_success;
}

Status open_and_check(DecodeInfo *decInfo)            //function to open the new file and check for other file validation
{
    char* ret = strstr(decInfo->output_fname , decInfo->buffer);      //if user entered file name has same extension of the one extracted from encoded file....then return e_success
    if(ret == NULL)          //if the extension is not found
    {
        char* ptr = strtok(decInfo->output_fname , ".");       //seperating the file name and extension
        char* temp = strcat(ptr,decInfo->buffer);              //concatinating the file name with the extension extracted from encoded file
        decInfo->output_fname = ptr;                           //store the new file name to structure member(ouput file)
    }

    decInfo->fptr_output = fopen(decInfo->output_fname, "w");      //open the updated output file in "w" mode.
	if (decInfo->fptr_output == NULL)         //if file opening failed
	{
		fprintf(stderr, "Decoding: ./a.out -d <.bmp file> [output file]\n");   //error message
		return e_failure;          
	}
    printf("INFO: Opened %s file\n",decInfo->output_fname);
    printf("INFO: Done Opened all required files\n");
    return e_success;     //if file opening successfully return e_success 
}


Status decode_secret_file_size(DecodeInfo *decInfo)       //function to find the size of secret data encoded
{
    printf("INFO: Decoding %s File Size\n",decInfo->encoded_image_fname);
    int res = 0;
    char arr[32];
    fread(arr,1,32,decInfo->fptr_encoded_image);          //get next 32bytes from enocoded image and then paste it to array
    decode_int_to_lsb(arr,&res);                          //converts 32bytes of data to 4bytes of integer data
    decInfo->size_encoded_file = res;                     //update the structure member
    printf("INFO: Done\n");
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)        //function to decode the secret data from encoded file
{
    printf("INFO: Decoding %s File Data\n",decInfo->encoded_image_fname);
    char ch=0;
    char arr[8];
    int i=0;
    for( ; i<decInfo->size_encoded_file ; i++)             //loop runs for - secret data file size times
    {
        fread(arr,1,8,decInfo->fptr_encoded_image);        //for each time get 8 bytes from encoded file
        byte_to_lsb_decode(arr,&ch);                       //convert 8bytes of data to 1byte of character
        decInfo->output_data[i]=ch;                        //update in structure member
    }
    decInfo->output_data[i]='\0';                          //add null at last
    printf("INFO: Done\n");
    fwrite(decInfo->output_data,1,strlen(decInfo->output_data),decInfo->fptr_output);     //store the secret data in the output file
    return e_success;
}


Status do_decoding(DecodeInfo *decInfo)                    //function to decode seret data
{
    if (open_files_decode(decInfo) == e_success)
    {
        if (skip_bmp_header(decInfo->fptr_encoded_image) == e_success)
        {
            if (decode_magic_string(MAGIC_STRING, decInfo) == e_success)
            {
                if(decode_secret_file_extn_size(decInfo) == e_success)
                {
                    if(decode_encoded_file_extn(decInfo) == e_success)
                    {
                        if(open_and_check(decInfo) == e_success)
                        {
                        if(decode_secret_file_size(decInfo) == e_success)
                        {
                            if(decode_secret_file_data(decInfo) == e_success)
                            {
                                return e_success;
                            }
                        }
                        }
                    }    
                }
            }
        }
    }
    return e_failure;            //if any one function fails return e_failure
}