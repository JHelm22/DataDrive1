# Connect laptop to mariadb
import os
import mariadb

from dotenv import load_dotenv

# Try connecting to the database
try:
    conn = mariadb.connect(
        host=os.getenv("DB_HOST"),
        user=os.getenv("DB_USER"),
        password=os.getenv("DB_PASSWORD"),
        database=os.getenv("DB_NAME")
    )

    cursor = conn.cursor()
    cursor.execute("SELECT VERSION()")  # Query to check connection
    version = cursor.fetchone()
    print("MariaDB version:", version)

    cursor.close()
    conn.close()

except mariadb.Error as e:
    print(f"Error: {e}")
    
    # Do we need to be on the VPN?
