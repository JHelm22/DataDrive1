import os
import sys
import time
import logging
import signal
import yaml
import pandas as pd
import scipy.io
from sqlalchemy import create_engine
from threading import Thread

# Load configuration
with open('C://Users//josep//DataDrive//seniordesigndatadriven//helmUI//config.yaml', 'r') as file:
    config = yaml.safe_load(file)

input_directory = config['input_directory']
output_directory = config['output_directory']
db_config = config['database']

# Set up logging
logging.basicConfig(level=logging.INFO, format='%(asctime)s - %(levelname)s - %(message)s')

# Set up database engine
#engine = create_engine(f"mysql+mysqlconnector://{db_config['user']}:{db_config['password']}@{db_config['host']}/{db_config['database']}")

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

def extract_data(mat_data):
    extracted_data = {}
    for key in keys_to_extract:
        if key in mat_data:
            extracted_data[key] = mat_data[key].flatten()  # Flatten arrays for CSV compatibility
        else:
            logging.warning(f"Key '{key}' not found in .mat file.")
            extracted_data[key] = None  # Placeholder for missing data
    return extracted_data

def process_file(filename):
    mat_file_path = os.path.join(input_directory, filename)
    try:
        logging.info(f"Processing '{mat_file_path}'")
        mat_data = scipy.io.loadmat(mat_file_path)
        extracted_data = extract_data(mat_data)
        df = pd.DataFrame.from_dict(extracted_data, orient='index').transpose()  # Transpose for correct format
        csv_filename = os.path.join(output_directory, f"{os.path.splitext(filename)[0]}.csv")

        # Save DataFrame to CSV (correcting the erroneous 'tolist' call)
        df.to_csv(csv_filename, index=False)

        logging.info(f"Saved CSV '{csv_filename}'")
        # Optional: display DataFrame head (for debugging)
        logging.info(f"Data preview:\n{df.head()}")

        # Insert into database (currently commented out)
        # df.to_sql(name='sensor_data', con=engine, if_exists='append', index=False)
        # logging.info("Inserted data into database.")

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
