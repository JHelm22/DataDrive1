import json
import sys
import os

from database import DB

if len(sys.argv) < 3:
    print("Error: Missing required arguments.")
    sys.exit(1)

fp = sys.argv[1]
meta = " ".join(sys.argv[2:])  # Join arguments in case JSON has spaces

# Debug prints
print(f"Received file path: {fp}")
print(f"Raw metadata string: {meta}")

# Ensure file exists
if not os.path.exists(fp):
    print(f"Error: File does not exist at {fp}")
    sys.exit(1)

# Ensure JSON is valid
try:
    meta = json.loads(meta)
except json.JSONDecodeError as e:
    print(f"JSON Decode Error: {e}")
    sys.exit(1)

# Debug print after parsing
print(f"Parsed metadata: {meta}")

# Initialize database connection
db = DB()

# Insert data into the database
db.insert_sensor_data(fp, meta)

# Close the database connection
db.close_con()

print("Upload script completed successfully.")
