'''
Script for uploading a CSV to a remote MariaDB database.
'''


import mysql.connector
import csv

# Connect to your MariaDB server (replace with your credentials)
db_connection = mysql.connector.connect(
    host="remote_host_or_ip",   # e.g., "192.168.1.100" or "example.com"
    user="your_username",       # e.g., "root"
    password="your_password",   # your database password
    database="your_database"    # the database where you want to insert the data
)

cursor = db_connection.cursor()

# Open the CSV file
with open('/path/to/your/file.csv', 'r') as csv_file:
    csv_reader = csv.reader(csv_file)
    next(csv_reader)  # Skip the header row if your CSV has headers
    for row in csv_reader:
        # Assuming your table has columns column1, column2, column3, etc.
        cursor.execute("""
            INSERT INTO your_table (column1, column2, column3)
            VALUES (%s, %s, %s)
        """, row)

# Commit the changes to the database
db_connection.commit()

# Close the connection
cursor.close()
db_connection.close()

print("Data has been uploaded to the MariaDB database.")
