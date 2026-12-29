Research Data Management System

Project Overview

The Research Data Management System is a C++ desktop application designed to manage research records and measurements. It provides a graphical user interface for adding, viewing, searching, updating, and deleting records using an SQLite database.

Technologies Used

- C++
- Qt 6 (Qt Widgets)
- SQLite
- CMake

Features

- Add new research records
- View all stored records in a table
- Search records by researcher name
- Update existing records
- Delete records
- Calculate the average of all measurements
- Store records persistently using SQLite

Project Structure

- "main.cpp" – Application entry point
- "mainwindow.cpp" – GUI functionality
- "mainwindow.h" – Main window declarations
- "mainwindow.ui" – GUI design
- "CMakeLists.txt" – Build configuration

How to Build and Run

Requirements

- macOS
- Qt 6
- CMake
- SQLite

Build Instructions

Clone the repository:

git clone https://github.com/vamiqajmal/ResearchDataManagementGUI.git

Open the project directory:

cd ResearchDataManagementGUI

Configure the project:

cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"

Build the application:

cmake --build build

Run the application:

open build/ResearchDataManagementGUI.app

Author

Vamiq Ajmal