import mysql.connector

# Example of using mysql.connector to connect to a MariaDB database
connection = mysql.connector.connect(
    host="134.82.181.6",
    user="datadrive",     
    password="oPheabiN3kaeselu",
    database="datadrive"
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
