import os
import sys
import time
import logging
import signal
import yaml
import csv
from threading import Thread
import struct
import array

# Load configuration
with open('config.yaml', 'r') as file:
    config = yaml.safe_load(file)

# Use relative paths like in merge.py
input_directory = "./input_directory"  # Directory for incoming .mat files
output_directory = "./output_directory"  # Directory for output CSV files (which will be input for merge.py)

# Set up logging
logging.basicConfig(level=logging.INFO, format='%(asctime)s - %(levelname)s - %(message)s')

def signal_handler(sig, frame):
    logging.info('Program terminated by user.')
    sys.exit(0)

signal.signal(signal.SIGINT, signal_handler)

def setup_directories():
    os.makedirs(output_directory, exist_ok=True)
    os.makedirs(input_directory, exist_ok=True)
    logging.info(f"Monitoring '{input_directory}' for new .mat files.")

# List of keys to extract from the .mat file
keys_to_extract = [
    "rt_tout", "rt_Ignition", "rt_ControlPanel", "rt_spiBytesIn",
    "rt_DriverInput", "rt_SteeringLeft", "rt_SteeringRight",
    "rt_MotorLeft", "rt_MotorRight", "rt_IMU", "rt_WheelForceLeft",
    "rt_WheelForceRight", "rt_MotorLeftSpeed", "rt_MotorLeftTorque",
    "rt_MotorLeftCurrent", "rt_MotorLeftVoltage", "rt_MotorRightTorque",
    "rt_MotorRightVoltage", "rt_MotorRightCurrent", "rt_MotorRightSpeed",
    "rt_IMUaX", "rt_IMUaY", "rt_IMUaZ", "rt_IMUgX", "rt_IMUgY", "rt_IMUgZ"
]

def read_mat_file(file_path):
    """Read a .mat file and return its contents as a dictionary"""
    data = {}
    try:
        with open(file_path, 'rb') as f:
            # Skip header (116 bytes)
            f.seek(116)
            
            # Read data elements
            while True:
                try:
                    # Read element tag
                    tag = f.read(8)
                    if not tag or len(tag) < 8:
                        break
                    
                    # Parse tag
                    data_type = struct.unpack('I', tag[4:8])[0]
                    size = struct.unpack('I', tag[0:4])[0]
                    
                    # Read data
                    if data_type == 14:  # miMATRIX
                        # Read array flags
                        flags = f.read(8)
                        array_class = struct.unpack('I', flags[4:8])[0]
                        
                        # Read dimensions
                        dims = f.read(8)
                        num_dims = struct.unpack('I', dims[4:8])[0]
                        dim_array = f.read(num_dims * 4)
                        
                        # Read name
                        name_tag = f.read(8)
                        name_size = struct.unpack('I', name_tag[0:4])[0]
                        name = f.read(name_size).decode('utf-8').strip('\x00')
                        
                        # Align to 8-byte boundary
                        if name_size % 8:
                            f.seek((8 - (name_size % 8)), 1)
                        
                        # Read data
                        data_tag = f.read(8)
                        data_size = struct.unpack('I', data_tag[0:4])[0]
                        
                        if name in keys_to_extract:
                            values = array.array('d')
                            values.frombytes(f.read(data_size))
                            data[name] = values.tolist()
                        else:
                            f.seek(data_size, 1)
                            
                        # Align to 8-byte boundary
                        if data_size % 8:
                            f.seek((8 - (data_size % 8)), 1)
                    else:
                        # Skip unknown data type
                        f.seek(size, 1)
                        
                except (struct.error, EOFError):
                    break
    except Exception as e:
        logging.error(f"Error reading .mat file: {e}")
    return data

def process_file(filename):
    mat_file_path = os.path.join(input_directory, filename)
    try:
        logging.info(f"Processing '{mat_file_path}'")
        mat_data = read_mat_file(mat_file_path)
        
        # Check if we got any valid data
        if not mat_data:
            logging.error(f"No valid data found in {filename}")
            return
            
        # Create CSV file
        csv_filename = os.path.join(output_directory, f"{os.path.splitext(filename)[0]}.csv")
        
        # Write to CSV
        with open(csv_filename, 'w', newline='') as csvfile:
            writer = csv.writer(csvfile)
            
            # Write headers
            writer.writerow(keys_to_extract)
            
            # Find the maximum length of all arrays
            valid_lengths = [len(mat_data[key]) for key in keys_to_extract if key in mat_data and mat_data[key]]
            if not valid_lengths:
                logging.error(f"No valid arrays found in {filename}")
                return
                
            max_length = max(valid_lengths)
            
            # Write data rows
            for i in range(max_length):
                row = []
                for key in keys_to_extract:
                    values = mat_data.get(key, [])
                    if values and i < len(values):
                        row.append(values[i])
                    else:
                        row.append(None)
                writer.writerow(row)
        
        logging.info(f"Saved CSV '{csv_filename}'")
        
        # Display data preview
        logging.info("Data preview (first 5 rows):")
        with open(csv_filename, 'r', newline='') as csvfile:
            reader = csv.reader(csvfile)
            headers = next(reader)
            for i, row in enumerate(reader):
                if i >= 5:
                    break
                logging.info(row)
        
        os.remove(mat_file_path)
        logging.info(f"Deleted original file '{mat_file_path}'.")
    except Exception as e:
        logging.error(f"Error processing file '{filename}': {e}")

def monitor_directory():
    logging.info("Starting directory monitoring.")
    while True:
        try:
            files = [f for f in os.listdir(input_directory) if f.endswith(".mat")]
            if files:
                logging.info(f"Found {len(files)} new file(s).")
                threads = []
                for filename in files:
                    thread = Thread(target=process_file, args=(filename,))
                    thread.start()
                    threads.append(thread)
                for thread in threads:
                    thread.join()
            else:
                logging.info("No new files found. Sleeping...")
            time.sleep(2)
        except Exception as e:
            logging.error(f"Error during directory monitoring: {e}")

if __name__ == "__main__":
    setup_directories()
    monitor_directory()
