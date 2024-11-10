import mariadb

# Try connecting to the database
try:
    conn = mariadb.connect(
        host="new_server",  # Replace with your MariaDB server
        user="pi",         # Your MariaDB username
        password="datadriven",  # Your MariaDB password
        database="mock_remote"  # The database name
    )

    cursor = conn.cursor()
    cursor.execute("SELECT VERSION()")  # Query to check connection
    version = cursor.fetchone()
    print("MariaDB version:", version)

    cursor.close()
    conn.close()

except mariadb.Error as e:
    print(f"Error: {e}")
