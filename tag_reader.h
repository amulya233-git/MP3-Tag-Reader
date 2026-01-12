/*
Name: Amulya M
Discription: MP3 Tag reader and Editor project
*/
#ifndef TAG_READER_H
#define TAG_READER_H

// Function to display the selected tags from an MP3 file
void display_tags(const char *filename);

// Function to display the selected tags from an MP3 file
void read_and_display_frames(FILE *fp);

// Function to convert size from big ebdian to little
unsigned int convert_big_to_little(unsigned int big_endian_val);

// Function to validations of mp3 file
int validate_mp3_file(const char *filename);

#endif

