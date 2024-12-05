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
with open('config.yaml', 'r') as file:
    config = yaml.safe_load(file)

input_directory = config['input_directory']
output_directory = config['output_directory']
db_config = config['database']

# Set up logging
logging.basicConfig(level=logging.INFO, format='%(asctime)s - %(levelname)s - %(message)s')

# Set up database engine
engine = create_engine(f"mysql+mysqlconnector://{db_config['user']}:{db_config['password']}@{db_config['host']}/{db_config['database']}")

def signal_handler(sig, frame):
    logging.info('Program terminated by user.')
    sys.exit(0)

signal.signal(signal.SIGINT, signal_handler)

def setup_directories():
    os.makedirs(output_directory, exist_ok=True)
    os.makedirs(input_directory, exist_ok=True)
    logging.info(f"Monitoring '{input_directory}' for new .mat files.")

def flatten_mat_data(mat_data):
    flat_data = {}
    for key, value in mat_data.items():
        if key.startswith("__"):
            continue
        if isinstance(value, dict):
            nested_data = flatten_mat_data(value)
            for nested_key, nested_value in nested_data.items():
                flat_data[f"{key}_{nested_key}"] = nested_value
        else:
            flat_data[key] = value
    return flat_data

def extract_kpis(df):
    kpis = {}
    if 'speed' in df.columns:
        kpis['max_speed'] = df['speed'].max()
    if 'acceleration' in df.columns:
        kpis['max_acceleration'] = df['acceleration'].max()
    logging.info(f"Extracted KPIs: {kpis}")
    return kpis

def process_file(filename):
    mat_file_path = os.path.join(input_directory, filename)
    try:
        logging.info(f"Processing '{mat_file_path}'")
        mat_data = scipy.io.loadmat(mat_file_path)
        flat_data = flatten_mat_data(mat_data)
        df = pd.DataFrame(flat_data)
        extract_kpis(df)
        csv_filename = os.path.join(output_directory, f"{os.path.splitext(filename)[0]}.csv")
        df.to_csv(csv_filename, index=False)
        logging.info(f"Saved CSV '{csv_filename}'")
        # Insert into database
        df.to_sql(name='sensor_data', con=engine, if_exists='append', index=False)
        logging.info(f"Inserted data into database.")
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
                # Optionally join threads if you want to wait for them to finish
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
