/*
Name: Amulya M
Discription: MP3 Tag reader and Editor project
*/
#ifndef TAG_EDITOR_H
#define TAG_EDITOR_H

// Function to edit a specific tag in an MP3 file
void edit_tag(const char *filename, const char *edit_type, const char *new_value);

// Function to get the frame ID corresponding to a given tag type
const char *get_frame_id_from_flag(const char *flag);

#endif
