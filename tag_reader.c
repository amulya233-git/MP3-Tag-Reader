/*
Name: Amulya M
Discription: MP3 Tag reader and Editor project
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tag_reader.h"
/*
unsigned int convert_big_to_little(unsigned int big_endian_val)
{
    return ((big_endian_val & 0xFF000000) >> 24) |
           ((big_endian_val & 0x00FF0000) >> 8)  |
           ((big_endian_val & 0x0000FF00) << 8)  |
           ((big_endian_val & 0x000000FF) << 24);
}*/
int validate_mp3_file(const char *filename)
{
    if(strstr(filename, ".mp3") == NULL)
    {
        printf("ERROR: The source file should be in mp3!\n");
    }

    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        perror("Error opening file");
        return 0;
    }

    unsigned char header[10];

    // Read first 10 bytes
    if (fread(header, 1, 10, fp) != 10)
    {
        printf("Error: File too small to be a valid MP3\n");
        fclose(fp);
        return 0;
    }

    // Check for "ID3" signature
    if (strncmp(header, "ID3", 3) != 0)
    {
        printf("Error: No ID3 tag found. This may not be a tagged MP3 file.\n");
        fclose(fp);
        return 0;
    }

    // Extract version info
    unsigned char major = header[3];
    unsigned char revision = header[4];
    printf("Valid MP3 file with ID3 tag found.\n");
    printf("ID3 version: ID3v2.%d.%d\n", major, revision);

    fclose(fp);
    return 1;
}
// Convert 4-byte big-endian to integer
unsigned int big_endian_to_int(unsigned char *bytes)
{
    return (bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | bytes[3];
}

void read_and_display_frames(FILE *fp) 
{
    char frame_id[5];
    unsigned char size_bytes[4];
    unsigned char flags[2];
    unsigned char *data;

    int tag_count = 0;
    while (tag_count < 6) 
    {
        if (fread(frame_id, 1, 4, fp) != 4) 
        break;

        frame_id[4] = '\0';

        if (frame_id[0] == 0x00)//checks whether the first byte of the next frame ID is 0x00 (NULL) 
        break;

        if(fread(size_bytes, 1, 4, fp) != 4)
        break;
        if(fread(flags, 1, 2, fp) != 2)
        break;

        unsigned int size = big_endian_to_int(size_bytes);
       // unsigned int size = convert_big_to_little(value);
       // printf("size (little endian)0x%x\n", size);
        if (size <= 1) 
        {
            fseek(fp, size, SEEK_CUR);
            continue;
        }

        data = (unsigned char *)malloc(size + 1); // +1 for safety
        fread(data, 1, size, fp);
    
        data[size] = '\0'; // Null terminate buffer

        unsigned char encoding = data[0];
        char *text = (char *)(data + 1); // Skip encoding byte
        
        if (strcmp(frame_id, "TIT2") == 0) 
        {
            printf("TITLE       : %s\n", text); tag_count++;
        } 
        else if (strcmp(frame_id, "TPE1") == 0) 
        {
            printf("ARTIST      : %s\n", text); tag_count++;
        } 
        else if (strcmp(frame_id, "TALB") == 0) 
        {
            printf("ALBUM       : %s\n", text); tag_count++;
        } 
        else if (strcmp(frame_id, "TYER") == 0) 
        {
            printf("YEAR        : %s\n", text); tag_count++;
        } 
        else if (strcmp(frame_id, "TCON") == 0) 
        {
            printf("MUSIC       : %s\n", text); tag_count++;
        } 
        else if (strcmp(frame_id, "COMM") == 0) 
        {
            printf("COMMENT     : %s\n", text + 4); 
            tag_count++; // Skip 4-byte lang + desc in COMM
        }

        free(data);
    }
}

void display_tags(const char *filename) 
{
    FILE *fp = fopen(filename, "rb");
    if (!fp) 
    {
        perror("Error opening file");
        return;
    }

    fseek(fp, 10, SEEK_SET); // Skip ID3 header

    printf("------------------MP3 TAG READER AND EDITOR FOR ID3v2------------------\n\n");
    printf("                    --------SELECTED VIEW DETAILS---------\n\n");

    read_and_display_frames(fp);

    printf("\n------------------DETAILS DISPLAYED SUCCESSFULLY-----------------------\n");

    fclose(fp);
}

