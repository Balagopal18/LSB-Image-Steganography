/*
NAME: BALAGOPAL R NAYAK
START DATE: 29-11-2025
END DATE: 12-11-2025
DESCRIPTION: The art and science of hiding information by embedding messages within other, seemingly harmless messages. Bits of unused data are replaced by bits of valuable information using LSB mechanism. Sender and receiver will have individual key / secret based on which they will be able to extract the actual data from the image. This project also gives basic level understanding of image processing methodologies. 
PRE-REQUISITE: Function pointers
        	   File I/O operations
			   Bitwise operations			   
*/



/* THIS FILE IS COMMOM FOR ENCODING AND DECODING */
#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include <string.h>


/* Check operation type */
OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1], "-e") == 0)           //if users optes for encoding
        return e_encode;

    else if(strcmp(argv[1], "-d") == 0)      //if user optes for decoding
        return e_decode;
        
    else
        return e_unsupported;                //if neither , then return e_unsupported
}

//main function starts here
int main(int argc, char *argv[])
{
	if(argc == 1)
	{
		fprintf(stderr, "Encoding: ./a.out -e <.bmp file> <.txt file> [output file <.bmp file>]\n");
		fprintf(stderr, "Decoding: ./a.out -d <.bmp file> [output file]\n");
		return 1;
	}
    if(check_operation_type(argv)== e_encode)
	{
		EncodeInfo encInfo;			//declaring the variable name for the struct datatype EncodeInfo which is located in encode.h
		if(argc >= 4)		//we are writing here bcoz it sould work for both encoding and decoding
		{
			//call the read and validate encode arguments function
			//we are passing firstly -e (for encoding) and source file name(image), secret message file, and out file name(optional)
			if(read_and_validate_encode_args(argv, &encInfo) == e_failure)     //if validation is failed
			{
				//fprintf(stderr, "Encoding: ./a.out -e <.bmp file> <.txt file> [output file <.bmp file>]\n");      //display error message
				return 0;                          //exit from program
			}
			else
			{
				printf("INFO: Opening required files\n");      
				if(do_encoding(&encInfo)==e_success)           //start encoding by function call
				{
					printf("INFO: ## Encoding Done Successfully ##\n");
				}
				else{                      //if encoding failed...display error message
					printf("INFO: ## Encoding Incomplete ##\n");
				}
				
			}
		}
		else
		{
			fprintf(stderr, "Encoding: ./a.out -e <.bmp file> <.txt file> [output file <.bmp file>]\n");
		}
	}
	else if(check_operation_type(argv) == e_decode)          //if argv[1] == '-d' , then enter the loop
	{
		
		DecodeInfo decInfo;
		//call the read and validate decode arguments function
		if(read_and_validate_decode_args(argv, &decInfo) == e_failure)    //if validation of arguments failed
		{
			//printf("***ERROR: Aruments passed are incorrect***\n");                    //display error message
			return 0;                 //exit from program
		}
		else
		{
			printf("INFO: ## Decoding Procedure Started ##\n");
			if(do_decoding(&decInfo) == e_success)             //start decoding ... by calling the function
			{
				printf("INFO: ## Decoding Done Successfully ##\n");
			}
			else{                       //if decoding failed ... display the error message
				printf("INFO: ## Decoding Failed ##\n");
			}
			
		}	
	}
	else              //if user enters either '-e' or'-d' ....then display error message(e_upsupported)
	{
		fprintf(stderr, "Encoding: ./a.out -e <.bmp file> <.txt file> [output file <.bmp file>]\n");    //error message
		fprintf(stderr, "Decoding: ./a.out -d <.bmp file> [output file]\n");
		return 0;          //exit from program
	}
}      //end of main function
