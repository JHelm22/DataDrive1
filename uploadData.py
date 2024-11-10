'''
Script for uploading a CSV to a remote MariaDB database (on my laptop for testing).
'''


import mysql.connector
import csv

# Connect to MariaDB serve
db_connection = mysql.connector.connect(
    host="134.82.181.6",   # e.g., "IP address or localhost, etc"
    user="'pi'@'wifi185-139.bucknell.edu",                #User
    password="datadriven",   # database password
    database="mock_remote"    # the database to insert the data
)

cursor = db_connection.cursor()

# Open the CSV file
with open('/home/aws022/DataDriveTeamRepo/seniordesigndatadriven/MOCK_DATA.csv', 'r') as csv_file:
    csv_reader = csv.reader(csv_file)
    next(csv_reader)  # Skip the header row 
    for row in csv_reader:

        cursor.execute("""
            INSERT INTO new_table (name, phone, address)
            VALUES (%s, %s, %s)
        """, row)

# Commit the changes to the database
db_connection.commit()

# Close the connection
cursor.close()
db_connection.close()

print("Data has been uploaded to the MariaDB database.")
