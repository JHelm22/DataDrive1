import mysql.connector
import mariadb
import os
from dotenv import load_dotenv
# Example of using mysql.connector to connect to a MariaDB database
load_dotenv()
db_connection = mariadb.connect(
    host=os.getenv("DB_HOST"),
    user=os.getenv("DB_USER"),
    password=os.getenv("DB_PASSWORD"),
    database=os.getenv("DB_NAME")
)

cursor = connection.cursor()
#cursor.execute("SELECT * FROM users")
cursor.execute("SHOW TABLES")
result = cursor.fetchall()
for row in result:
    print(row)

cursor.execute("SELECT * FROM users")
result = cursor.fetchall()
for row in result:
    print(row)
