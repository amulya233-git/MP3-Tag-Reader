MP3 Tag Reader & Editor

📌 Description

The MP3 Tag Reader & Editor is a console-based application developed in C language under the Advanced C Programming module. This project allows users to view and modify ID3v2 metadata tags of MP3 files such as title, artist, album, year, genre, and comments using a command-line interface.

This project was developed to demonstrate file handling, binary data processing, and command-line argument parsing in C.

⚙️ Features

View MP3 file metadata (ID3v2 tags)

Edit tags such as title, artist, album, year, genre, and comment

Command-line based interface

Input validation for arguments and MP3 files

Supports selective tag editing using flags

🛠 Technologies Used

Language: C Programming

Modules Covered:

File Handling

Structures

Functions

Command Line Arguments

Binary File Processing

Compiler/IDE: GCC / Code::Blocks / DevC++

File Format: MP3 (ID3v2 tags)

📂 Project Structure

MP3_Tag_Reader/
├── main.c          # Main program (argument handling)
├── tag_reader.c    # Read and display MP3 tags
├── tag_reader.h
├── tag_editor.c    # Edit MP3 tags
├── tag_editor.h
└── README.md       # Project documentation


▶️ Usage

Compile the program:

gcc *.c -o mp3tag


View MP3 tags:

./mp3tag -v song.mp3


Edit MP3 tags:

./mp3tag -e -t "New Title" song.mp3


Help menu:

./mp3tag --help


📚 Learning Outcomes

Understanding of ID3v2 tag structure

Binary file handling in C

Command-line argument parsing

Modular programming using header files

Data validation and error handling

🚧 Limitations

Supports only ID3v2 tags

No support for batch editing

Console-based application only

👨‍💻 Author

Amulya M

📜 License

Open-source and available for educational purposes
