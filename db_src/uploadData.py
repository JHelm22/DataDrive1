import mariadb
from random import randint
import json

import os
from dotenv import load_dotenv
import logging

from pycparser.c_ast import Enumerator

# import numpy as np

TABLE_NAMES = ['run_table','steering_data']

def gen_rand_data(log):
    log.info("default data")
    date = []
    delta = 0
    sensor = [float(randint(12, 200)) / float(x * (-1)) for x in range(2, 10)]
    time = [randint(0, 100) for x in range(13)]
    for t in time:
        delta += t
        date.append(f"2025-01-30 02:50:{delta}")

    list.sort(time)
    time[0] = 0
    blob_payload = {
        "sensor": sensor,
        "time": time,
        "date": date
    }
    return blob_payload

def connect_db():
    load_dotenv()
    return mariadb.connect(
        host=os.getenv("DB_HOST"),
        user=os.getenv("DB_USER"),
        password=os.getenv("DB_PASSWORD"),
        database=os.getenv("DB_NAME")
    )

def init_logs():
    # Create and configure logger
    logging.basicConfig(filename="./logs/upload_script.log",
                        format='%(asctime)s %(message)s',
                        filemode='w',
                        level=logging.DEBUG
                        )
    log = logging.getLogger()
    log.info("logger successfully initialized")
    return log


class DB:

    def __init__(self):
        # initialize logging
        self.log = init_logs()

        #connect to DB and get cursor
        self.connection = connect_db()
        self.cur = self.connection.cursor()


    def clear_table(self):
        try:
            self.log.info("clearing table")
            self.cur.execute(f"DELETE FROM {TABLE_NAMES[0]}")
            self.connection.commit()
            self.cur.execute(f"DELETE FROM {TABLE_NAMES[1]}")
            self.connection.commit()
            self.log.info("successfully cleared table")
        except mariadb.Error as err:
            self.log.error(f'failed to clear table entries: {err}')
        else:
            self.log.info('successfully cleared table entries')


    def test_blob_insert(self, payload=None):
        if payload is None:
            log.error("No data was passed!!!")
            return None
        else:
            if isinstance(payload, dict):
                self.log.info("custom data")
            else:
                self.log.error("data was not a dictionary")
                return None
        # try:
        #     payload = json.dumps(blob_payload)
        #     self.log.info(payload)
        # except Exception as e:
        #     self.log.error(e)

        try:
            if len(payload['date']) > 0:
                date = [payload['date'][0]]
                self.cur.execute(f"INSERT INTO {TABLE_NAMES[0]} (run_id) VALUES (%s)", (date))
                self.log.info(f"successfully inserted into table: {TABLE_NAMES[0]}")
                self.connection.commit()
                for id, time, sensor in zip(payload['date'], payload['time'], payload['sensor']):
                    self.cur.execute(f"INSERT INTO {TABLE_NAMES[1]} (run_id, off_set, wheel) VALUES (%s, %d, %f)", [id], [time], [sensor])
                    self.connection.commit()
                self.log.info(f"successfully inserted into table: {TABLE_NAMES[1]}")
        except mariadb.Error as err:
            self.log.error(f"Error inserting blob: {err}")
        else:
            self.log.info("Blob successfully inserted!!!")

        return payload


    def test_blob_retrieval(self, op_list=None, cols=[]):
        try:
            if not isinstance(cols, list):
                return None
            elif len(cols) == 0:
                cols.append('*')

            for y in cols:
                if not isinstance(y, str):
                    return None

            if op_list is not None:
                for y in op_list:
                    if not isinstance(y, str):
                        return None
                    else:
                        #might need to add space before WHERE
                        op = 'WHERE ' + ''.join(o for o in op)
            else:
                op = None

            # cols = ''.join(c for c in cols)
            # cols = ", ".join([f"`{col}`" for col in cols]
            # print(f"cols: {cols}")
            # print(f"op: {op}")

            self.cur.execute(f"SELECT * FROM {TABLE_NAMES}") # TODO
            # if op is None:
            #     self.cur.execute(f"SELECT %s FROM {TABLE_NAME}%s", (cols, op))
            # else:
            #     self.cur.execute(f"SELECT %s FROM {TABLE_NAME}", (cols,))
            # self.connection.commit()
            payload = self.cur.fetchall()
            if not len(payload):
                self.log.error("Retrieval response was empty")
                return None
            payload = payload[0]
            # payload = json.loads(response)
        except mariadb.Error as err:
            self.log.error(f"Error retrieving Blob! {err}")
        else:
            self.log.info("Successfully retrieved blob")
            return payload



# Connect to MariaDB server (use correct IP address or localhost)
try:
    db = DB()
    log = db.log
    try:
        #establish connection, create cursor
        db_connection = connect_db()
        cursor = db_connection.cursor()
    except mariadb.Error as err:
        log.error(err)
except Exception as err:
    print(f"couldn't create object or initialize logs: {err}")
    raise err
else:
    log.info("created cursor")

    try:
        payload = db.test_blob_insert(payload=gen_rand_data(log))
        # payload = db.test_blob_insert(blob_payload=gen_rand_data(log))
        # response = db.test_blob_retrieval()
        # if response is not None:
        #     if len(response) == 2:
        #         print(f"Run Number: {response[0]} \nData: {response[1]}")
        #     elif len(response) == 3:
        #         print(f"Run Number: {response[0]} \nData: {response[1]} \nname: {response[2]}")
        # else:
        #     print("failed!!!")
    except mariadb.Error as err:
        log.error(f"{err}")
    else:
        # Commit the changes to the database
        log.info("Data has been uploaded to the MariaDB database.")
        # db.clear_table()
        # db.test_blob_retrieval()
        db_connection.commit()


    finally:
        # Close the cursor and database connection
        if cursor:
            cursor.close()
            log.info("cursor closed")
        if db_connection:
            db_connection.close()
            log.info("connection terminated")