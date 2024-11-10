# Execute the Digital Twin and Generate CSV Files

## Steps to Run the Digital Twin

1. **Open MATLAB and Navigate to the Project Folder**
2. **Run the Setup Script**
   - Execute the setup script by running:
     ```matlab
     setupP1DigitalTwin
     ```

3. **Open and Run the Simulink Model**
   - Open the `p1_digital_twin.slx` Simulink model:
     ```matlab
     open_system('p1_digital_twin')
     ```
   - Run the model within Simulink. Wait for it to finish executing.

4. **Generate Data and Save to Workspace**
   - After the model finishes executing, return to the MATLAB command window and run:
     ```matlab
     parseP1data
     ```
   - This will generate a workspace containing all the data and export it to CSV files.

5. **Optional: Plot the Generated Data**
   - To visualize the generated data, run:
     ```matlab
     plotAllData
     ```
