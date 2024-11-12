import mariadb

# Try connecting to the database
try:
    conn = mariadb.connect(
        host="",  # Replace with your MariaDB server
        user="datadrive",         # Your MariaDB username
        password="oPheabiN3kaeselu",  # Your MariaDB password
        database="datadrive"  # The database name
    )

    cursor = conn.cursor()
    cursor.execute("SELECT VERSION()")  # Query to check connection
    version = cursor.fetchone()
    print("MariaDB version:", version)

    cursor.close()
    conn.close()

except mariadb.Error as e:
    print(f"Error: {e}")
    
