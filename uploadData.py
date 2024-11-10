import mariadb
import csv

# Connect to MariaDB server (use correct IP address or localhost)
try:
    db_connection = mariadb.connect(
        host="134.82.181.6",        # Replace with the IP address of your remote database server
        user="pi",                  # MariaDB user (use just the username, not the full domain)
        password="datadriven",      # Database password
        database="mock_remote"      # The database to insert the data
    )

    cursor = db_connection.cursor()

    # Open the CSV file (ensure the path is correct and accessible)
    try:
        with open('/home/aws022/DataDriveTeamRepo/seniordesigndatadriven/MOCK_DATA.csv', 'r') as csv_file:
            csv_reader = csv.reader(csv_file)
            next(csv_reader)  # Skip the header row

            # Loop through each row in the CSV and insert it into the database
            for row in csv_reader:
                try:
                    cursor.execute("""
                        INSERT INTO new_table (name, phone, address)
                        VALUES (%s, %s, %s)
                    """, row)
                except mariadb.Error as err:
                    print(f"Error inserting row {row}: {err}")

        # Commit the changes to the database
        db_connection.commit()
        print("Data has been uploaded to the MariaDB database.")

    except FileNotFoundError:
        print("Error: The specified CSV file was not found.")
    
except mariadb.Error as err:
    print(f"Error with the database connection or query: {err}")

finally:
    # Close the cursor and database connection
    if cursor:
        cursor.close()
    if db_connection:
        db_connection.close()
