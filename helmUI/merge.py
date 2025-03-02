import os
import pandas as pd
import natsort
from datetime import datetime

# Define input and output directories
input_directory = "C://Users//josep//DataDrive//seniordesigndatadriven//helmUI//output_directory"  # input is output because it is tking from the output of mat_to_csv_pi.py
output_directory = "C://Users//josep//DataDrive//seniordesigndatadriven//helmUI//need_upload"  # Directory to store merged files

# Ensure the output directory exists
os.makedirs(output_directory, exist_ok=True)

# Get a sorted list of all files in the directory
files = [f for f in os.listdir(input_directory) if f.endswith(".csv")]
files = natsort.natsorted(files)  # Sort files naturally

# Initialize an empty list to store DataFrames
dataframes = []

# Read and concatenate files in order
for file in files:
    file_path = os.path.join(input_directory, file)
    try:
        df = pd.read_csv(file_path)  # Read the file into a DataFrame
        dataframes.append(df)  # Append to list
        print(f"Added {file} to concatenation.")
    except Exception as e:
        print(f"Error reading {file}: {e}")

# Combine all DataFrames into one
if dataframes:
    final_df = pd.concat(dataframes, ignore_index=True)  # Reset index after concatenation

    # Generate a unique filename using timestamp
    timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
    output_file = os.path.join(output_directory, f"merged_{timestamp}.csv")

    # Save the concatenated file
    final_df.to_csv(output_file, index=False)
    print(f"Concatenation complete. Saved to {output_file}.")
else:
    print("No valid files found to concatenate.")
