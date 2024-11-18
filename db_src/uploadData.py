import mariadb
from random import randint
import json

import os
from dotenv import load_dotenv

def clear_table(cur):
    pass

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
        try:
            assert payload["sensor1"] == list1
        except:
            print(f'list 1 did not match: \n{payload["sensor1"]}\n{list1}')
        try:
            assert payload["sensor2"] == list2
        except:
            print(f'list 2 did not match: \n{payload["sensor2"]} \n{list2}')
    except mariadb.Error as err:
        print(f"Error retrieving Blob!")

    print("Successfully retrieved blob")


def connect_db():
    load_dotenv()
    return mariadb.connect(
        host=os.getenv("DB_HOST"),
        user=os.getenv("DB_USER"),
        password=os.getenv("DB_PASSWORD"),
        database=os.getenv("DB_NAME")
    )

# Connect to MariaDB server (use correct IP address or localhost)
try:
    #establish connection, create cursor
    db_connection = connect_db()
    cursor = db_connection.cursor()
except mariadb.Error as err:
    print(f"Error with the database connection or query: {err}")
else:
    print("created cursor")

    try:
        list1, list2 = test_blob_insert(cursor)
        test_blob_retrieval(cursor, list1, list2)
    except mariadb.Error as err:
        print(f"{err}")
    else:
        # Commit the changes to the database
        print("Data has been uploaded to the MariaDB database.")



        db_connection.commit()


    finally:
        # Close the cursor and database connection
        if cursor:
            cursor.close()
        if db_connection:
            db_connection.close()
    


