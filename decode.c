#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "decode.h"
#include "types.h"
#include "common.h"


/* Validate the command-line arguments for decoding */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (argv[2] == NULL)
    {
        fprintf(stderr, "INFO: Error: Insufficient args for decoding\n");
        return e_failure;
    }

    char *extension = strrchr(argv[2], '.');

    if (extension == NULL || strcmp(extension, ".bmp") != 0)
    {
        fprintf(stderr, "INFO: Error: stego image file should be a .bmp file\n");
        return e_failure;
    }

    decInfo->stego_image_fname = argv[2];

    printf("INFO: Stego image file name is %s\n",
           decInfo->stego_image_fname);

    return e_success;
}


/* Set the name of the decoded output file */
Status read_and_save_output_file_name(char *argv[], DecodeInfo *decInfo)
{
    if (argv[3] == NULL)
    {
        decInfo->output_fname = "output.txt";
        return e_success;
    }

    char *extension = strrchr(argv[3], '.');

    if (extension != NULL && strcmp(extension, ".txt") == 0)
    {
        decInfo->output_fname = argv[3];
        return e_success;
    }

    size_t name_length;

    if (extension != NULL)
    {
        name_length = (size_t)(extension - argv[3]);
    }
    else
    {
        name_length = strlen(argv[3]);
    }

    char *filename = malloc(name_length + 5);

    if (filename == NULL)
    {
        fprintf(stderr, "INFO: Error: memory allocation failed\n");
        return e_failure;
    }

    memcpy(filename, argv[3], name_length);
    memcpy(filename + name_length, ".txt", 5);

    decInfo->output_fname = filename;

    return e_success;
}


/* Open the input BMP image and output file */
Status open_stego_image_and_output_file(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image =
        fopen(decInfo->stego_image_fname, "rb");

    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "INFO: ERROR: Unable to open file %s\n",
                decInfo->stego_image_fname);

        return e_failure;
    }

    decInfo->fptr_output = fopen(decInfo->output_fname, "wb+");

    if (decInfo->fptr_output == NULL)
    {
        perror("fopen");
        fprintf(stderr, "INFO: ERROR: Unable to open file %s\n",
                decInfo->output_fname);

        fclose(decInfo->fptr_stego_image);
        decInfo->fptr_stego_image = NULL;

        return e_failure;
    }

    return e_success;
}


/* Move the file pointer past the BMP header */
Status skip_bmp_header(FILE *fptr_stego_image)
{
    if (fseek(fptr_stego_image, 54, SEEK_SET) != 0)
    {
        return e_failure;
    }

    return e_success;
}


/* Extract one byte from the least significant bits */
Status decode_byte_from_lsb(FILE *fptr_stego_image, char *data)
{
    unsigned char decoded_byte = 0;
    unsigned char pixel;

    for (int bit = 7; bit >= 0; bit--)
    {
        if (fread(&pixel, 1, 1, fptr_stego_image) != 1)
        {
            return e_failure;
        }

        if ((pixel & 1) != 0)
        {
            decoded_byte |= (unsigned char)(1u << bit);
        }
    }

    *data = (char)decoded_byte;

    return e_success;
}


/* Verify the magic string embedded in the image */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char user_magic_string[5];

    printf("INFO: Enter the magic string to decode: ");

    if (scanf("%4s", user_magic_string) != 1)
    {
        fprintf(stderr, "INFO: Error: unable to read magic string\n");
        return e_failure;
    }

    if (strlen(user_magic_string) != strlen(magic_string))
    {
        fprintf(stderr, "INFO: Error: magic string is not matched\n");
        return e_failure;
    }

    for (size_t i = 0; i < strlen(magic_string); i++)
    {
        char decoded_char;

        if (decode_byte_from_lsb(decInfo->fptr_stego_image,
                                 &decoded_char) != e_success)
        {
            return e_failure;
        }

        if (decoded_char != user_magic_string[i])
        {
            fprintf(stderr, "INFO: Error: magic string is not matched\n");
            return e_failure;
        }
    }

    return e_success;
}


/* Decode a 32-bit integer stored in the image */
Status decode_byte_from_lsb_int(int *extension_size,
                                char *temp_buffer,
                                FILE *fptr_stego_image)
{
    unsigned int decoded_value = 0;
    unsigned char pixel;

    for (int bit = 31; bit >= 0; bit--)
    {
        if (fread(&pixel, 1, 1, fptr_stego_image) != 1)
        {
            return e_failure;
        }

        decoded_value <<= 1;
        decoded_value |= (unsigned int)(pixel & 1);
    }

    memcpy(extension_size, &decoded_value, sizeof(decoded_value));

    *temp_buffer = 0;

    return e_success;
}


/* Read the length of the secret file extension */
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    if (decode_byte_from_lsb_int(&decInfo->extension_size,
                                 &decInfo->temp_buffer,
                                 decInfo->fptr_stego_image) == e_success)
    {
        if (decInfo->extension_size < 0 ||
            (size_t)decInfo->extension_size >=
            sizeof(decInfo->extension_data))
        {
            fprintf(stderr, "INFO: Error: invalid extension size\n");
            return e_failure;
        }

        return e_success;
    }

    fprintf(stderr,
            "INFO: Error: unable to decode the secret file extension size\n");

    return e_failure;
}


/* Extract the secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    for (int i = 0; i < decInfo->extension_size; i++)
    {
        if (decode_byte_from_lsb(decInfo->fptr_stego_image,
                                 &decInfo->temp_buffer) != e_success)
        {
            return e_failure;
        }

        decInfo->extension_data[i] = decInfo->temp_buffer;
    }

    decInfo->extension_data[decInfo->extension_size] = '\0';

    return e_success;
}


/* Decode the size of the secret file */
Status decode_secret_file_size(int *secret_file_size,
                               char *temp_buffer,
                               FILE *fptr_stego_image)
{
    if (decode_byte_from_lsb_int(secret_file_size,
                                 temp_buffer,
                                 fptr_stego_image) == e_success)
    {
        if (*secret_file_size < 0)
        {
            fprintf(stderr, "INFO: Error: invalid secret file size\n");
            return e_failure;
        }

        return e_success;
    }

    fprintf(stderr, "INFO: Error: unable to decode the secret file size\n");

    return e_failure;
}


/* Recover the original secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    for (int i = 0; i < decInfo->secret_file_size; i++)
    {
        if (decode_byte_from_lsb(decInfo->fptr_stego_image,
                                 &decInfo->temp_buffer) != e_success)
        {
            fprintf(stderr, "INFO: Error: incomplete secret file data\n");
            return e_failure;
        }

        if (fwrite(&decInfo->temp_buffer, 1, 1,
                   decInfo->fptr_output) != 1)
        {
            fprintf(stderr, "INFO: Error: unable to write output data\n");
            return e_failure;
        }
    }

    for (int progress = 50; progress <= 100; progress++)
    {
        printf("\rINFO: Decoding secret file data %d%%", progress);

        if (progress == 100)
        {
            printf("\rINFO: Secret file data decoded successfully\n");
            break;
        }

        fflush(stdout);
        usleep(50000);
    }

    return e_success;
}


/* Display the decoded contents */
Status print_decoded_data(DecodeInfo *decInfo)
{
    if (fflush(decInfo->fptr_output) != 0 ||
        fseek(decInfo->fptr_output, 0, SEEK_SET) != 0)
    {
        fprintf(stderr, "INFO: Error: unable to read decoded data\n");
        return e_failure;
    }

    printf("Decoded data is:\n");

    for (int i = 0; i < decInfo->secret_file_size; i++)
    {
        int ch = fgetc(decInfo->fptr_output);

        if (ch == EOF)
        {
            fprintf(stderr, "INFO: Error: unable to read output data\n");
            return e_failure;
        }

        putchar(ch);
    }

    printf("\n");

    return e_success;
}


/* Execute the complete decoding procedure */
Status do_decoding(DecodeInfo *decInfo)
{
    if (open_stego_image_and_output_file(decInfo) != e_success)
    {
        fprintf(stderr, "INFO: Error: stego image or output file is not opened\n");
        return e_failure;
    }

    printf("INFO: Stego image file opened successfully\n");

    if (skip_bmp_header(decInfo->fptr_stego_image) != e_success)
    {
        fprintf(stderr, "INFO: Error: unable to skip the BMP header\n");
        return e_failure;
    }

    printf("INFO: BMP header skipped successfully\n");

    if (decode_magic_string(MAGIC_STRING, decInfo) != e_success)
    {
        fprintf(stderr, "INFO: Error: magic string is not matched\n");
        return e_failure;
    }

    printf("INFO: Magic string decoded successfully\n");

    if (decode_secret_file_extn_size(decInfo) != e_success)
    {
        fprintf(stderr, "INFO: Error: unable to decode the secret file extension size\n");
        return e_failure;
    }

    printf("INFO: Secret file extension size decoded successfully\n");
    printf("INFO: Secret file extension size is %d\n",
           decInfo->extension_size);

    if (decode_secret_file_extn(decInfo) != e_success)
    {
        fprintf(stderr, "INFO: Error: unable to decode the secret file extension\n");
        return e_failure;
    }

    printf("INFO: Secret file extension decoded successfully\n");

    if (decode_secret_file_size(&decInfo->secret_file_size,
                                &decInfo->temp_buffer,
                                decInfo->fptr_stego_image) != e_success)
    {
        fprintf(stderr, "INFO: Error: unable to decode the secret file size\n");
        return e_failure;
    }

    printf("INFO: Secret file size is %d\n", decInfo->secret_file_size);

    if (decode_secret_file_data(decInfo) != e_success)
    {
        fprintf(stderr, "INFO: Error: unable to decode the secret file data\n");
        return e_failure;
    }

    if (print_decoded_data(decInfo) != e_success)
    {
        return e_failure;
    }

    return e_success;
}