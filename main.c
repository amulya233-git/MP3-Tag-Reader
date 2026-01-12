#include <stdio.h>
#include <string.h>
#include "tag_reader.h"
#include "tag_editor.h"

void print_error_message(const char *prog_name) 
{
    printf("------------- ERROR MESSAGE ------------\n");
    printf("ERROR: %s : INVALID ARGUMENTS\n", prog_name);
    printf("USAGE:\n");
    printf("  To view: %s -v <mp3filename>\n", prog_name);
    printf("  To edit: %s -e -t/-a/-A/-m/-y/-c <changing_text> <mp3filename>\n", prog_name);
    printf("  To help: %s --help\n", prog_name);
    printf("-------------------------\n");
}

void print_help_menu() 
{
    printf("------------ HELP MENU -----------\n");
    printf("1. -v -> to view MP3 file contents\n");
    printf("2. -e -> to edit MP3 file contents\n");
    printf("   2.1. -t -> to edit song title\n");
    printf("   2.2. -a -> to edit artist name\n");
    printf("   2.3. -A -> to edit album name\n");
    printf("   2.4. -y -> to edit year\n");
    printf("   2.5. -m -> to edit content\n");
    printf("   2.6. -c -> to edit comment\n");
    printf("-----------------------------------\n");
}

int main(int argc, char *argv[]) 
{
    if (argc < 2) 
    {
        print_error_message(argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "--help") != 0 &&
        strcmp(argv[1], "-v") != 0 &&
        strcmp(argv[1], "-e") != 0) 
    {
        printf("ERROR:  %s : INVALID ARGUMENTS\n", argv[1]);
    }
    
    if (strcmp(argv[1], "--help") == 0) 
    {
        print_help_menu();
        return 0;
    }

    if (strcmp(argv[1], "-v") == 0) 
    {
        if (argc != 3) 
        {
            print_error_message(argv[0]);
            return 1;
        }
        if (!validate_mp3_file(argv[2]))
        return 1;
        display_tags(argv[2]);
    }
    else if (strcmp(argv[1], "-e") == 0) 
    {
       if (argc != 5) 
       {
           print_error_message(argv[0]);
           return 1;
       }

       const char *frame_id = get_frame_id_from_flag(argv[2]);
       if (!frame_id) 
       {
           printf("Error: Unknown tag type '%s'\n", argv[2]);
           return 1;
       }
       if (!validate_mp3_file(argv[4]))
        return 1;
       edit_tag(argv[4], frame_id, argv[3]);
    }

    return 0;
}



