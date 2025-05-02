# Data Drive

**A vehicle data collection and management system**

## Executive Summary

Data Drive is a software project designed to simplify and automate the process of uploading, storing, and sharing data collected from a research vehicle. The system handles the entire data pipeline from capturing sensor readings during test runs to organizing them in a centralized database and providing easy access for researchers.

### Core Components
- Output parser
- User interface
- Database integration
- Google Drive upload capability

## Introduction & Licensing

This project provides researchers with free access to vehicle data collected during test runs of a Kinetics research vehicle. Each run captures both sensor data from the vehicle and metadata, such as weather conditions. The software streamlines the previously tedious process of downloading, merging, and storing run data by automating these tasks and organizing the results in a centralized database.

### Key Features
- Parses fragmented output files into a usable format
- Supports run-specific searches
- Generates key performance indicators (KPIs) for quick insights
- Enables efficient retrieval of complete datasets
- Provides direct upload to Google Drive for easy sharing
- Offers an intuitive user interface

### Licensing & Attribution
- MariaDB - GNU General Public License Version 2, June 1991
- Qt - GNU General Public License Version 3, 29 June 2007

### Credits
- Professor Beal - Provided data, feedback throughout development, and assisted in deploying the program on the Pi
- Professor Havil - Mentor, provided design feedback and helped brainstorm solutions

## System Requirements

### OS Compatibility
- **Raspberry Pi 4**: Raspberry Pi OS (formerly Raspbian)
- **Data retrieval interface**: Linux, Mac, Windows

### Required Dependencies
- Qt
- MariaDB
- Python >= 3.10

## Installation

### Hardware Setup
The program runs on a Raspberry Pi 4, which controls the sensors on the vehicle. The Pi collects sensor readings, indicates when sensors should be sampling, combines readings into data files, and handles data uploads to the Bucknell MariaDB server via WiFi.

When searching and retrieving data, the program can be run on a separate computer. To use the Pi directly, you'll need:
1. Keyboard, mouse, and display, OR
2. SSH access to the Pi from your laptop

### Installation Steps

1. **Connect to WiFi**
   - Connect the Pi to Bucknell.edu

2. **Clone the Repository**
   ```bash
   git clone https://gitlab.bucknell.edu/mkh016/seniordesigndatadriven.git
   cd seniordesigndatadriven
   ```

3. **Build the UI**
   ```bash
   cd helmUI
   make clean
   make helmUI
   ```

4. **Configure Database Credentials**
   Create a `.env` file in the root directory with the following content:
   ```
   DB_HOST=db.eg.bucknell.edu
   DB_USER=datadrive
   DB_PASSWORD=oPheabiN3kaeselu
   DB_NAME=datadrive
   ```

5. **Install Required Python Packages**
   ```bash
   pip install dotenv
   pip install mariadb
   ```

## Running the Application

1. Navigate to the project directory
   ```bash
   cd seniordesigndatadriven/helmUI
   ```

2. Build and run the application
   ```bash
   make clean
   make helmUI
   ./helmUI
   ```

3. Using the application:
   - Enter metadata about the run
   - Click 'Next' to advance to the next screen
   - Click 'Approve and Run'
   - Begin driving
   - At the end of the run, click 'End Run'
   - When finished, click 'Upload' to store in the database or 'Upload to Drive' for Google Drive



## File Directory Structure & Important Files

This section outlines the organization of the project files and directories. It is intended to help developers and technical users quickly locate and understand key components of the system.
helmUI/
- Primary application source directory. Contains UI logic, deployment scripts, and key build configurations.
  - mainwindow.cpp/h — Main application window
  - secondwindow.cpp/h — Secondary window
  - main.cpp — Application entry point
  - helmUI.pro — Qt project file
  - CMakeLists.txt — CMake configuration
  - config.yaml — Helm chart config
  - mat_to_csv_pi.py — MATLAB to CSV
  - merge.py — Merging utility
  - readingCSV.py — CSV reading utility
  - test_sql.cpp — SQL test code
  - merged_*.csv — Sample merged data
db_src/
- Database-related source and utilities.
  - database.py — Database interface using MariaDB (Deprecated)
  - pysql_database.py — SQL wrapper 
  - database_test.py — DB tests
  - checkMariadb.py — MariaDB checker
  - logs/ — Log directory
  - output_directory/ — Output data
mariadb-connector-c/
- MariaDB client libraries.
digital_twin/
- Digital twin codebase.
  - README.md — Docs
  - p1_digital_twin/ — Phase 1 implementation
  - p1_data_files/ — Data files
  - p1/ — Additional phase files

Experimental_Data/
- Stores digital twin output and datasets.
google_drive_upload/
- Scripts for Google Drive uploads.
p1_digital_twin/, p1/
- Professor Beal’s data collection file, output storage, and digital twin
debug/
- Debug builds and tools
release/
- Production-ready binaries and configs.
input_directory/
- Input data storage.
Important Python Scripts
------------------------
uploadData.py — Data upload handler  
checkMariadb.py — MariaDB connection checker  
checkDBwithMysql.py — MySQL DB test tool  
Project Metadata & Configuration
README.md — Project documentation  
.env — Environment variables and config  
Version Control
---------------
.git/ — Git repository and metadata


## Database Schema

The database is organized around a central run table that stores metadata about each test run, including:
- Driver's name
- Weather conditions
- Date and time (timestamp)
- Run number (unique identifier)

Sensor data is stored in separate tables grouped by flexcases (logical groups of sensors):
- Each flexcase table includes a run number column and an offset column (time in seconds)
- One column per sensor, with readings stored as double-precision floating-point numbers
- Summary statistics (average and maximum values) for speed and acceleration sensors

## Troubleshooting

If you encounter issues with Python or MariaDB dependencies, please see the full documentation for detailed troubleshooting steps, including:
- Installing Python 3.11+ on older Raspberry Pi OS versions
- Building and configuring MariaDB connector from source
- Verifying correct installation of components

## Contact Information

For support, please contact our team members:
- Alec Sanders (aws022@bucknell.edu, asanders4205@gmail.com, or via LinkedIn): Raspberry Pi, User Interface
- Harrison Halesworth (hrh004@bucknell.edu)
- Hung Ngo (htn002@bucknell.edu)
- Joseph Helm (jah085@bucknell.edu)
- Junior Weil (rmw020@bucknell.edu)
- Max Harar (mkh016@bucknell.edu)