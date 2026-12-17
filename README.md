# InternTrack – Internship Application Management System

InternTrack is a menu-driven **C programming project** that helps users manage internship applications from the command line. It supports adding, viewing, searching, updating, deleting, sorting, and summarising internship records.

## Features

- **Add applications** with company name, role, stipend, and application deadline.
- **View applications** saved in the system.
- **Search applications** by application ID or company name.
- **Update application status** to Applied, Shortlisted, Selected, or Rejected.
- **Delete applications** using their application ID.
- **Sort applications** by stipend in ascending or descending order.
- **View statistics** showing application counts and selection rate.
- **Input validation** for required text fields, stipend values, and date format.

## Technologies and C concepts

- C
- Structures (struct)
- Enumerations (enum)
- Functions and header files
- Arrays and strings
- File handling in binary mode
- Input validation

## Project structure

    InternShipTracker/
    ├── main.c           # Menu and program entry point
    ├── application.c    # Application management functions
    ├── application.h    # Structure, enum, constants, and declarations
    └── README.md        # Project documentation

## Requirements

- GCC compiler (or another C11-compatible compiler)
- Windows, Linux, or macOS terminal

## Compile and run

Compile both C source files together:

    gcc main.c application.c -Wall -Wextra -std=c11 -o InternTrack

On Windows, you can create an executable with:

    gcc main.c application.c -Wall -Wextra -std=c11 -o InternTrack.exe

Run on Windows PowerShell:

    .\InternTrack.exe

Run on Linux or macOS:

    ./InternTrack

## Data storage

The program stores application records in a binary file named internships.dat in the directory from which the program is run. The file is created automatically when the first application is added. Deletion uses a temporary file named temp.dat.

These files, along with the compiled executable, are generated while using or building the program and do not need to be committed to GitHub.

## Application statuses

| Status | Meaning |
|---|---|
| Applied | Application submitted |
| Shortlisted | Selected for the next stage |
| Selected | Internship offer received |
| Rejected | Application not successful |

## Learning purpose

This project was built to practise fundamental C programming concepts by applying them to a practical application-management task.

## Future improvements

- Stronger input handling in every menu and submenu
- More flexible search and sorting options
- Exporting application summaries
- A graphical or web-based interface
