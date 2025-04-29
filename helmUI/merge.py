import os
import csv
from datetime import datetime
import natsort

# Define input and output directories
#input_directory = "./output_directory"
input_directory = "./output_directory"
output_directory = "./need_upload"

# Ensure the output directory exists
os.makedirs(output_directory, exist_ok=True)

# Get a sorted list of all files in the directory
files = [f for f in os.listdir(input_directory) if f.endswith(".csv")] #Change to .csv
files = natsort.natsorted(files)  # Sort files naturally

# Initialize an empty list to store all rows
all_rows = []
headers = None

# Read and concatenate files in order
for file in files:
    file_path = os.path.join(input_directory, file)
    try:
        with open(file_path, 'r', newline='') as csvfile:
            reader = csv.reader(csvfile)
            current_headers = next(reader)  # Read headers

            # Store headers from first file
            if headers is None:
                headers = current_headers
            # Verify headers match
            elif current_headers != headers:
                print(f"Warning: Headers in {file} don't match previous files")
                continue

            # Add all rows from current file
            for row in reader:
                all_rows.append(row)
            print(f"Added {file} to concatenation.")
    except Exception as e:
        print(f"Error reading {file}: {e}")

# Write the concatenated data to a new file
if all_rows:
    # Generate a unique filename using timestamp
    timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
    output_file = os.path.join(output_directory, f"merged_{timestamp}.csv")

    # Write the concatenated file
    with open(output_file, 'w', newline='') as csvfile:
        writer = csv.writer(csvfile)
        writer.writerow(headers)  # Write headers
        writer.writerows(all_rows)  # Write all rows
    print(f"Concatenation complete. Saved to {output_file}.")

    for file in files:
        try:
            os.remove(os.path.join(input_directory, file))
            print(f"Deleted {file} from input directory.")
        except Exception as e:
            print(f"Error deleting {file}: {e}")

else:
    print("No valid files found to concatenate.")
