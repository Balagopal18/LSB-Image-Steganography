#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "common.h"

/* Function Definitions */

uint get_image_size_for_bmp(FILE *fptr_image)       //function to get source file size
{
	uint width, height;
	// Seek to 18th byte
	fseek(fptr_image, 18, SEEK_SET);

	// Read the width (an int)
	fread(&width, sizeof(int), 1, fptr_image);   
	//printf("width = %u\n", width);

	// Read the height (an int)
	fread(&height, sizeof(int), 1, fptr_image);      
	//printf("height = %u\n", height);

	// Return image capacity
	return width * height * 3;
}

Status open_files(EncodeInfo *encInfo)            //function to open files
{
	// Src Image file
	encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");       //open source file in read only mode
	if (encInfo->fptr_src_image == NULL)             //if file opening failed....display error message
	{
		fprintf(stderr, "INFO: Opening of %s File Failed\n", encInfo->src_image_fname);     //error message
		return e_failure;     
	}
	else{
		printf("INFO: Opened %s\n",encInfo->src_image_fname);
	}

	// Secret file
	encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");         //open secret file in read only mode
	if (encInfo->fptr_secret == NULL)             //if file opening failed ... display error message
	{
		fprintf(stderr, "INFO: Opening of %s File Failed\n", encInfo->secret_fname);      //error message
		return e_failure;
	}
	else{
		printf("INFO: Opened %s\n",encInfo->secret_fname);
	}

	// Stego Image file
	encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");         //opening the output file in write only mode
	if (encInfo->fptr_stego_image == NULL)            //if file opening failed .... display error message 
	{
		fprintf(stderr, "INFO: Opening of %s File Failed\n", encInfo->stego_image_fname);      //error message
		return e_failure;
	}
	else{
		printf("INFO: Opened %s\n",encInfo->stego_image_fname);
	}

	// No failure then, return e_success
	return e_success;
}

/* Read and validate Encode args from argv */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
	
    // Validate source image file (.bmp)
    if (argv[2] == NULL)           //if user doesnot enter source file
    {
        fprintf(stderr, "Encoding: ./a.out -e <.bmp file> <.txt file>[output file <.bmp file>]\n");      //error message
        return e_failure; 
    }

    char *bmp_ext = strstr(argv[2], ".bmp");             //check if source file extension is (.bmp)
    if (bmp_ext == NULL || strcmp(bmp_ext, ".bmp") != 0)       //if (.bmp) not found ... display error message
    {
        fprintf(stderr, "Encoding: ./a.out -e <.bmp file> <.txt file> [output file <.bmp file>].\n");
        return e_failure;
    }
    encInfo->src_image_fname = argv[2];         //store the source file name in structure member

    // Validate secret file (.txt, .c, .h, .sh)
    if (argv[3] == NULL)            //if user does not enter any secret file
    {
        fprintf(stderr, "Encoding: ./a.out -e <.bmp file> <.txt file> [output file <.bmp file>]\n");         //error message 
        return e_failure;
    }

    char *dot = strrchr(argv[3], '.');          // find last '.' present
    if (dot == NULL)          //if file name has no '.' operator , then error
    {
        fprintf(stderr, "Encoding: ./a.out -e <.bmp file> <.txt file> [output file <.bmp file>]\n");      //error message
        return e_failure;
    }

    // Allowed extensions that are valid
    if (!(strcmp(dot, ".txt") == 0 || strcmp(dot, ".c") == 0 || strcmp(dot, ".h") == 0 || strcmp(dot, ".sh") == 0))
    {
        fprintf(stderr, "Encoding: ./a.out -e <.bmp file> <.txt file> [output file <.bmp file>]\n");    //if user anyother than these extensions...display error message
        return e_failure;
    }

    encInfo->secret_fname = argv[3];           //store the secret file name 
    strcpy(encInfo->extn_secret_file, dot);    // store secret file extension

    // Validate or assign stego image file name
    if (argv[4] == NULL)         //if user doesnot enter any output file
    {
		printf("INFO: Output File not mentioned. Creating stego_default.bmp as default\n");
        encInfo->stego_image_fname = "stego_default.bmp";         //take default name as output file name and store it
    }
    else    //if user enters a filename
    {
        char *bmp_out = strstr(argv[4], ".bmp");            //check if output filename is (.bmp) ... it is must
        if (bmp_out == NULL || strcmp(bmp_out, ".bmp") != 0)        //if not...display error message
        {
            fprintf(stderr, "Encoding: ./a.out -e <.bmp file> <.txt file> [output file <.bmp file>]\n");     //error message
            return e_failure;
        }
        encInfo->stego_image_fname = argv[4];           //store the output filename in structure member
    }

    return e_success;
}


Status check_capacity(EncodeInfo *encInfo)
{
	printf("INFO: Checking for %s size\n",encInfo->secret_fname);
	encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
	if(encInfo->size_secret_file == 0)
	{
		printf("INFO: Done. Empty\n");
	}
	else{
		printf("INFO: Done. Not Empty\n");
	}
	encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
	int size_req = ((strlen(MAGIC_STRING) + 4 + strlen(encInfo->extn_secret_file) + 4 + encInfo->size_secret_file) * 8) + 54;
	printf("INFO: Checking for %s capacity to handle %s\n",encInfo->src_image_fname, encInfo->secret_fname);
	if (encInfo->image_capacity > size_req)
	{
		printf("INFO: Done. Found OK\n");
		return e_success;
	}
	else
	{
		printf("INFO: Done. Capacity is exceeding\n");
		return e_failure;
	}
	// if(get_image_size_for_bmp())>(sizeof(magic_string)+4+sizeof(extension.size)+4+get_file_size(secret.file)*8)+54
	// copy bmp header -> 54 bytes
	// encode_magic_string function  -> 16 byte
	// for encoding size of extension we need 32 byte data
	// next store the extension by calling the next function -(2 * 8) or (3 * 8) or (4 * 8)
	// secret file size encoding (integer value) so we need 32 byte data
	// store the secret data -> 24 * 8
}

// inside this function only we will call all the encoding functions
Status do_encoding(EncodeInfo *encInfo)           //function to perform encoding operation
{
	// call the open file function
	if (open_files(encInfo) == e_success)
	{
		printf("INFO: Done\n");
		printf("INFO: ## Encoding Procedure Started ##\n");
		if (check_capacity(encInfo) == e_success)
		{
			if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
			{
				if (encode_magic_string(MAGIC_STRING, encInfo) == e_success)
				{
					if (encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo) == e_success)
					{
						if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
						{
							if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
							{
								if (encode_secret_file_data(encInfo) == e_success)
								{
									int size_req = ((strlen(MAGIC_STRING) + 4 + strlen(encInfo->extn_secret_file) + 4 + encInfo->size_secret_file) * 8) + 54;
									long size = encInfo->image_capacity - size_req;
									if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image, size) == e_success)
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
	}
	return e_failure;
}

uint get_file_size(FILE *fptr)         //function to get the size of file
{
	fseek(fptr, 0, SEEK_END);    // move to the end of file
	uint size = ftell(fptr);     // file size found
	rewind(fptr);                // get the cursor to first location 
	return size;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_stego_image)      //function to copy the header from source(.bmp) to destination(.bmp)
{
	printf("INFO: Copying Image Header\n");
	char header[54];
	rewind(fptr_src_image);          //bring the file pointer to starting of file
	fread(header, 1, 54, fptr_src_image);           //get first 54bytes from source file
	fwrite(header, 1, 54, fptr_stego_image);        //copy it to destination image 
	printf("INFO: Done\n");
	return e_success;      
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)     //function to encode the magic string
{
	printf("INFO: Encoding Magic String Signature\n");
	char arr[8];
	for (int i = 0; i < strlen(MAGIC_STRING); i++)          //loop runs till length of magic string 
	{
		fread(arr, 1, 8, encInfo->fptr_src_image);          //get 8bytes from source file 
		encode_byte_to_lsb(magic_string[i], arr);           //convert 1byte of character into 8bytes (lsb)
		fwrite(arr, 1, 8, encInfo->fptr_stego_image);       //store the 8byte of data to output file
	}
	if (ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))    //if both the file pointers are at same position
	{
		printf("INFO: Done\n");
		return e_success;      //return e_success
	}
	printf("INFO: Fail\n");
	return e_failure;          //else return e_failure
}

/* Encode a byte into LSB of image data array */
Status encode_byte_to_lsb(char data, char *image_buffer)   //function to encode character(1byte) to 8byte data of source file(lsb)
{
	for (int i = 7; i >= 0; i--)
	{
		image_buffer[7 - i] = (image_buffer[7 - i] & (~1)) | ((data >> i) & 1);      //encoding 1byte data into 8bytes data(lsb)
	}
	return e_success;
}

Status encode_int_to_lsb(int size, char *image_buffer)    //function to encode integer(4byte) to 32byte data of source file
{
	for (int i = 31; i >= 0; i--)
	{
		image_buffer[31 - i] = (image_buffer[31 - i] & (~1)) | ((size >> i) & 1);      //encoding 4byte data into 32bytes data
	}
	return e_success;
}

Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)     //function to encode secret file extension size 
{
	printf("INFO: Encoding %s File Extension Size\n",encInfo->secret_fname);
	char arr[32];
	fread(arr, 1, 32, encInfo->fptr_src_image);         //get 32byte data from source file
	encode_int_to_lsb(size, arr);         //encodes integer to 32byte data(lsb)        
	fwrite(arr, 1, 32, encInfo->fptr_stego_image);      //store the 32 byte data into destination file
	if (ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))    //if both the file pointers are at same position
	{
		printf("INFO: Done\n");
		return e_success;      //return e_success
	}
	printf("INFO: Fail\n");
	return e_failure;          //else return e_failure
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
	printf("INFO: Encoding %s File Size\n",encInfo->secret_fname);
	char arr[32];
	fread(arr, 1, 32, encInfo->fptr_src_image);          //get 32byte data from source file
	encode_int_to_lsb(file_size, arr);       //encodes integer to 32byte data(lsb)
	fwrite(arr, 1, 32, encInfo->fptr_stego_image);       //store the 32 byte data into destination file
	if (ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))
	{
		printf("INFO: Done\n");
		return e_success;      //if both file pointer are at same position ... return e_success
	}
	printf("INFO: Fail\n");
	return e_failure;
}

Status encode_secret_file_data(EncodeInfo *encInfo)       //encode secret file data to destination file
{
	printf("INFO: Encoding %s File Data\n",encInfo->secret_fname);
	rewind(encInfo->fptr_secret);       //get the file pointer to starting of secret file
	char arr[8];
	for (int i = 0 ; i < encInfo->size_secret_file ; i++)         //loop runs till secret file size
	{
		fread(encInfo->secret_data, 1, 1, encInfo->fptr_secret);  //get 1byte of data from secret  file
		fread(arr, 1, 8, encInfo->fptr_src_image);                //get 8byte of data from source file
		encode_byte_to_lsb(encInfo->secret_data[0], arr);         //encoding the secret data
		fwrite(arr, 1, 8, encInfo->fptr_stego_image);             //store the encoded 8bytes to destination file
	}
	if (ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))
	{
		printf("INFO: Done\n");
		return e_success;          //if both file pointer are at same position ... return e_success
	}
	printf("INFO: Fail\n");
	return e_failure;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)        //function to encode the ecret file extension
{
	printf("INFO: Encoding %s File Extension\n",encInfo->secret_fname);
	char arr[8];
	for(int i=0 ; i<(strlen(file_extn)) ; i++)            //loop runs till length of file
	{
		fread(arr,1,8,encInfo->fptr_src_image);           //get 8bytes of data from source file
		encode_byte_to_lsb(file_extn[i],arr);             //encodes 1byte data into 8byte
		fwrite(arr,1,8,encInfo->fptr_stego_image);        //store 8byte data into destination file
	}
	if (ftell(encInfo->fptr_src_image) == ftell(encInfo->fptr_stego_image))
	{
		printf("INFO: Done\n");
		return e_success;          //if both file pointer are at same position ... return e_success
	}
	printf("INFO: Fail\n");
	return e_failure;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest, long size)     //function to copy remaining data from source file to destination file
{
	printf("INFO: Copying Left Over Data\n");
	char ch;
    long bytes_copied = 0;

    while (bytes_copied < size && fread(&ch, 1, 1, fptr_src) == 1)         //copy till bytes copied is less thanthe size
    {
        fwrite(&ch, 1, 1, fptr_dest);
        bytes_copied++;
    }

    if (bytes_copied == size)           //if bytes copied is equals to size ... return e_success
	{
		printf("INFO: Done\n");
        return e_success;
	}
    else
	{
		printf("INFO: Fail\n");
        return e_failure;
	}
}
