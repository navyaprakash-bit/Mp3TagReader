# 🎵 MP3 Tag Reader & Editor

A menu-driven **C application** to read, display, and edit ID3 metadata tags in MP3 audio files using C file handling and binary file operations.

---

## 📌 About the Project

MP3 files contain metadata such as song title, artist, album, year, and genre. This project provides a simple command-line interface to read and modify this information.

The application is developed using modular C programming, with separate modules for reading, writing, utility operations, and error handling.

## ✨ Features

- 📖 **View MP3 Tags** – Extract and display available metadata.
- ✏️ **Edit MP3 Tags** – Modify supported metadata fields.
- 📂 **File Handling** – Perform file operations using C.
- ⚠️ **Error Handling** – Handle invalid inputs and file-related errors.
- 🧩 **Modular Design** – Organized implementation using separate source and header files.

## 🛠️ Technologies & Concepts

![C](https://img.shields.io/badge/Language-C-blue?style=flat-square&logo=c)
![Platform](https://img.shields.io/badge/Platform-Linux-orange?style=flat-square&logo=linux)
![Status](https://img.shields.io/badge/Status-Completed-success?style=flat-square)

- C Programming
- Structures and Pointers
- File I/O Operations
- Binary File Handling
- String Manipulation
- Command-Line Arguments
- Modular Programming
- Error Handling

## 📁 Project Structure

```text
Mp3TagReader/
│
├── main.c
├── main.h
│
├── id3_reader.c
├── id3_reader.h
│
├── id3_writer.c
├── id3_writer.h
│
├── id3_utils.c
├── id3_utils.h
│
├── error_handling.c
├── error_handling.h
│
├── .gitignore
└── README.md
```

## ⚙️ Compilation

Clone the repository:

```bash
git clone https://github.com/navyaprakash-bit/Mp3TagReader.git
cd Mp3TagReader
```

Compile the source files:

```bash
gcc -Wall -Wextra main.c id3_reader.c id3_utils.c id3_writer.c error_handling.c -o mp3tagreader
```

## ▶️ Execution

Run the executable:

```bash
./mp3tagreader
```

Follow the menu displayed in the terminal to read or edit MP3 metadata.

**Note:** Use a valid MP3 file as input. Keep a backup before modifying audio metadata.

## 🎯 Learning Outcomes

Through this project, I gained practical experience in:

- Understanding MP3 metadata and ID3 tag structure.
- Reading and modifying binary file contents.
- Implementing file operations in C.
- Developing modular applications.
- Handling errors and validating user inputs.

## 👩‍💻 Author

**Navya P**

Electronics & Instrumentation Engineering  
Emertxe Embedded Systems Training

---

⭐ *A hands-on C programming project focused on file handling, binary data processing, and modular software development.*
