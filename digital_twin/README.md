# Execute the Digital Twin and Generate CSV Files

## Steps to Run the Digital Twin

1. **Open MATLAB and Navigate to the Project Folder**
2. **Run the Setup Script `setupP1DigitalTwin`**
3. **Open and Run the Simulink Model**
4. **Generate Data and Save to Workspace**
   - After the model finishes executing, return to the MATLAB command window and run:
     ```matlab
     parseP1data
     ```
5. **Optional: Plot the Generated Data**
   - To visualize the generated data, run:
     ```matlab
     plotAllData
     ```