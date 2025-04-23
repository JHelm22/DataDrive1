# Project Directory Structure

## Main Directories

### `helmUI/`
- Contains the Helm chart configuration files for deploying the application
- Key files:
  - `mainwindow.cpp/h` - Main application window implementation
  - `secondwindow.cpp/h` - Secondary window implementation
  - `main.cpp` - Application entry point
  - `helmUI.pro` - Qt project configuration file
  - `CMakeLists.txt` - CMake build configuration
  - `config.yaml` - Helm chart configuration
  - `mat_to_csv_pi.py` - MATLAB to CSV conversion script
  - `merge.py` - Data merging utility
  - `readingCSV.py` - CSV file reading utility
  - `test_sql.cpp` - SQL database testing code
  - `merged_20250302_170652.csv` - Example merged data file

### `db_src/`
- Contains database source code and configuration files
- Likely includes database schema definitions and initialization scripts
- Key files:
  - `database.py` - Main database interface implementation
  - `pysql_database.py` - Python SQL database wrapper
  - `database_test.py` - Database testing utilities
  - `checkMariadb.py` - MariaDB connection verification tool
  - `logs/` - Database operation logs
  - `output_directory/` - Database output files

### `mariadb-connector-c/`
- Contains MariaDB connector library files
- Used for database connectivity in the application

### `digital_twin/`
- Contains Beal's digital twin implementation code
- Includes simulation and modeling components
- Key files:
  - `README.md` - Digital twin documentation
  - `p1_digital_twin/` - Phase 1 digital twin implementation
  - `p1_data_files/` - Phase 1 data files
  - `p1/` - Phase 1 implementation files

### `Experimental_Data/`
- Store output from Digital Twin
- Storage for experimental data files
- Used for storing test results and experimental datasets


### `google_drive_upload/`
- Contains code for Google Drive integration
- Used for uploading data to Google Drive

### `p1_digital_twin/`
- Contains Phase 1 digital twin implementation
- Early version of the digital twin system

### `p1/`
- Contains Phase 1 project files
- Initial implementation of the project

### `debug/`
- Contains debug builds and debugging tools
- Used for development and troubleshooting
- Includes debug versions of compiled binaries

### `release/`
- Contains release builds and deployment files
- Production-ready versions of the application
- Includes optimized release versions of compiled binaries

### `input_directory/`
- Directory for input files and data
- Used for storing input data for processing

## Important Python scripts

### `uploadData.py`
- Python script for uploading data
- Handles data transfer operations

### `checkMariadb.py`
- Python script for checking MariaDB connection
- Database connectivity verification tool

### `checkDBwithMysql.py`
- Python script for checking database with MySQL
- Database connection testing tool

### `README.md`
- Project documentation
- Contains basic information about the project

### `.env`
- Environment configuration file
- Contains environment variables and sensitive configuration

## Version Control

### `.git/`
- Git version control directory
- Contains repository history and configuration 