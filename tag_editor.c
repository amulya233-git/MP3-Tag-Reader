/*
Name: Amulya M
Discription: MP3 Tag reader and Editor project
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tag_editor.h"
#include "tag_reader.h"

// Structure to map human-readable tag names to their corresponding ID3 frame IDs
typedef struct {
    const char *type;  // e.g., "title"
    const char *frame_id;  // e.g., "TIT2"
} TagMap;

TagMap tag_map[] = {
    {"title",   "TIT2"},
    {"artist",  "TPE1"},
    {"album",   "TALB"},
    {"year",    "TYER"},
    {"comment", "COMM"},
    {"genre",   "TCON"},
};

// Function to get the frame ID corresponding to a given tag type
const char* get_frame_id_from_flag(const char* flag) 
{
    if (strcmp(flag, "-t") == 0) return "TIT2"; // Title
    if (strcmp(flag, "-a") == 0) return "TPE1"; // Artist
    if (strcmp(flag, "-A") == 0) return "TALB"; // Album
    if (strcmp(flag, "-y") == 0) return "TYER"; // Year
    if (strcmp(flag, "-m") == 0) return "TCON"; // Content/Genre
    if (strcmp(flag, "-c") == 0) return "COMM"; // Comment
    return NULL;
}

// Function to edit the given tag in the MP3 file
void edit_tag(const char *filename, const char *tag_type, const char *new_text) 
{    
    if (!tag_type) 
    {
        printf("Error: Unknown tag type '%s'\n", tag_type);
        return;
    }
    
    // Open the original MP3 file for reading
    FILE *fp = fopen(filename, "rb");
    if (!fp) 
    {
        perror("Error opening file for reading");
        return;
    }
    // Create a temporary file to store the updated content
    FILE *temp = fopen("temp.mp3", "wb");
    if (!temp) 
    {
        perror("Error creating temp file");
        fclose(fp);
        return;
    }

    // Read and copy the ID3v2 header (first 10 bytes)
    unsigned char header[10];
    fread(header, 1, 10, fp);
    fwrite(header, 1, 10, temp);

    char current_frame[5] = {0}; // Buffer to store current frame ID
    unsigned char size_bytes[4]; // Frame size in 4 bytes
    unsigned char flags[2];      // Frame flags
    int found = 0;               // Flag to track if the tag was found

    // Loop through all frames in the MP3 file
    while (1) 
    {
        // Read the frame ID (4 bytes)
        if (fread(current_frame, 1, 4, fp) != 4) 
            break; // End of file
        if (current_frame[0] == 0x00) 
            break; // No more frames (padding reached)
    
        // Read size (4 bytes) and flags (2 bytes)
        fread(size_bytes, 1, 4, fp);
        fread(flags, 1, 2, fp);

        // Convert size bytes to an integer
        unsigned int size = (size_bytes[0] << 24) | (size_bytes[1] << 16) |
                            (size_bytes[2] << 8) | size_bytes[3];

        // Check if this is the frame we want to edit
        if (strcmp(current_frame, tag_type) == 0) 
        {
            found = 1; // Mark that we found the tag

            // Calculate new size (string length + 1 for encoding byte)
            unsigned int new_size = strlen(new_text) + 1;

            // Convert size to 4-byte big endian format
            unsigned char new_size_bytes[4] = {
                (new_size >> 24) & 0xFF,
                (new_size >> 16) & 0xFF,
                (new_size >> 8) & 0xFF,
                new_size & 0xFF
            };

            // Write the updated frame header
            fwrite(tag_type, 1, 4, temp);
            fwrite(new_size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);

            unsigned char encoding = 0;// Write encoding byte
            fwrite(&encoding, 1, 1, temp);
            fwrite(new_text, 1, strlen(new_text), temp);// Write the new tag text
            // Skip over old frame data in the original file
            fseek(fp, size, SEEK_CUR);
        }
        else 
        {
            // Copy unchanged frame to temp file
            fwrite(current_frame, 1, 4, temp);
            fwrite(size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);

            // Read frame data and copy it
            unsigned char *data = malloc(size);
            fread(data, 1, size, fp);
            fwrite(data, 1, size, temp);
            free(data);
        }
    }
    // Copy the rest of the MP3 data (audio frames)
    unsigned char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), fp)) > 0) 
    {
        fwrite(buffer, 1, bytes, temp);
    }

    fclose(fp);
    fclose(temp);
    // If tag was not found, delete temp file and exit
    if (!found) 
    {
        printf("Tag '%s' not found in the file.\n", tag_type);
        remove("temp.mp3");
        return;
    }

    // Replace original file with updated one
    remove(filename);
    rename("temp.mp3", filename);
    printf("Tag '%s' updated successfully!\n", tag_type);
}

