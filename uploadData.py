import csv

import mariadb
from random import randint
import json

import os
from dotenv import load_dotenv


def test_blob_insert(cur):
    sensor1 = [randint(0, 10) for x in range(10)]
    sensor2 = [randint(12, 200) for x in range(13)]
    blob_payload = {
        "sensor1": sensor1,
        "sensor2": sensor2,
    }
    payload = [json.dumps(blob_payload)]
    print(payload)

    try:
        cur.execute("""INSERT INTO blob_test (test) VALUES (%s)""", payload)
    except mariadb.Error as err:
        print(f"Error inserting blob: {err}")
    else:
        print("Blob successfully inserted!!!")
        db_connection.commit()

    return sensor1, sensor2


def test_blob_retrieval(cur, list1, list2):
    try:
        cur.execute("""SELECT * FROM blob_test""")
        response = cur.fetchall()
        response = response[0][0]
        payload = json.loads(response)
        print(type(payload))
        # for row in response:
        # payload += json.load(response)
        print(payload)
        # assert blob_payload["sensor1"] == list1
        # assert blob_payload["sensor2"] == list2
    except mariadb.Error as err:
        print(f"Error retrieving Blob!")

    print("Successfully retrieved blob")

# Connect to MariaDB server (use correct IP address or localhost)
try:
    load_dotenv()
    db_connection = mariadb.connect(
        host=os.getenv("DB_HOST"),
        user=os.getenv("DB_USER"),
        password=os.getenv("DB_PASSWORD"),
        database=os.getenv("DB_NAME")
    )

    cursor = db_connection.cursor()
    print("created cursor")

    # Open the CSV file (ensure the path is correct and accessible)
    try:
        '''/with open('/home/aws022/DataDriveTeamRepo/seniordesigndatadriven/MOCK_DATA.csv', 'r') as csv_file:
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
            print(f"Error inserting row {row}: {err}")'''
        try:
            list1, list2 = test_blob_insert(cursor)
            test_blob_retrieval(cursor, list1, list2)
        except mariadb.Error as err:
            print(f"{err}")

        # Commit the changes to the database
        db_connection.commit()
        print("Data has been uploaded to the MariaDB database.")

    except FileNotFoundError:
        print("Error: The specified CSV file was not found.")

    finally:
        # Close the cursor and database connection
        if cursor:
            cursor.close()
        if db_connection:
            db_connection.close()
    
except mariadb.Error as err:
    print(f"Error with the database connection or query: {err}")

