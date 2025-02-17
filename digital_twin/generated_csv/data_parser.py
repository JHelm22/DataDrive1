import os
import pandas as pd
from datetime import datetime

data_dir = "./"

# Init the sensor data dictionary
sensor_data = {
    "flexcase": "example_flexcase",
    "date": datetime.now().strftime("%Y-%m-%d"),
    "time": [],
    "conditions": "example_conditions",
    "driver": "example_driver",
}

# Mapping of units (Beal hasn't updated his code to input the unit so we just keep these as placeholder)
unit_mapping = {
    "Controls.csv": "boolean",
    "Controls_switch.csv": "boolean",
    "Controls_lamp.csv": "boolean",
    "Motor_Left_Feedback.csv": "Nm, V, A, RPM",
    "Motor_Right_Feedback.csv": "Nm, V, A, RPM",
    "Steering_Left.csv": "degrees",
    "Steering_Right.csv": "degrees",
    "WFT_Left.csv": "force/torque",
    "WFT_Right.csv": "force/torque",
    "IMU.csv": "m/s², deg/s",
    "Driver.csv": "sensor units",
    "GPS.csv": "degrees, meters, speed",
}

# Process each CSV file in the directory
for filename in os.listdir(data_dir):
    if filename.endswith(".csv"):
        file_path = os.path.join(data_dir, filename)

        try:
            # Read CSV file
            df = pd.read_csv(file_path, low_memory=False)
            
            # Extract time
            if "time" in df.columns:
                sensor_data["time"] = df["time"].tolist()
            
            # Extract sensor name from filename
            sensor_name = os.path.splitext(filename)[0]

            # Store sensor data as a list of values, with units if applicable
            for col in df.columns:
                column_values = df[col].tolist()
                column_unit = unit_mapping.get(filename, "unknown")  # Assigning units

                # Store in dictionary under appropriate sensor category
                sensor_data[f"{sensor_name}_{col}"] = (column_values, column_unit)

        except Exception as e:
            print(f"Error reading {filename}: {e}")

# Convert dictionary to a DataFrame
sensor_df = pd.DataFrame({key: value[0] for key, value in sensor_data.items() if isinstance(value, tuple)})

# Add units as the first row
units_row = {key: value[1] for key, value in sensor_data.items() if isinstance(value, tuple)}
units_df = pd.DataFrame([units_row])

# Append units as the first row and save to CSV
final_df = pd.concat([units_df, sensor_df], ignore_index=True)

output_file = "sensor_data_output.csv"

final_df.to_csv(output_file, index=False)

print(f"Sensor data saved successfully to {output_file}")
