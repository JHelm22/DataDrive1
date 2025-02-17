import os
import pandas as pd

data_dir = "./" 

for filename in os.listdir(data_dir):
    if filename.endswith(".csv"):
        file_path = os.path.join(data_dir, filename)
        
        try:
            # Read CSV file
            df = pd.read_csv(file_path, low_memory=False)
            
            print(f"\nFile: {filename}")
            print("=" * (len(filename) + 6))
            
            for col in df.columns:
                print(f"Column: {col} | Type: {df[col].dtype}")
            
            print("\n" + "-"*40)
            
        except Exception as e:
            print(f"Error reading {filename}: {e}")
