import pymysql

# Connection parameters (change these to match your database)
db_host = 'localhost'  # or 'localhost' if the server is on the Raspberry Pi
db_user = 'alec'
db_password = ''
db_name = 'datadrive_db'

# Connect to the MariaDB server
connection = pymysql.connect(host=db_host,
                               user=db_user,
                               password=db_password,
                               database=db_name)

try:
    # Create a cursor object to interact with the database
    with connection.cursor() as cursor:
        # SQL query to insert data
        query = "INSERT INTO your_table (column1, column2) VALUES (%s, %s)"
        values = ('value1', 'value2')  # Replace with the data you want to insert
        
        # Execute the query with the provided data
        cursor.execute(query, values)
        
        # Commit the changes to the database
        connection.commit()

        print("Data inserted successfully.")

finally:
    # Close the connection
    connection.close()
