import mariadb
from random import randint

import os
from dotenv import load_dotenv
import logging


# import numpy as np

TABLE_NAMES = []

def gen_rand_data(log, day):
    log.info("default data")
    date = []
    value = [float(randint(12, 200)) / float(x * (-1)) for x in range(2, 10)]
    time = []
    for t in range(0,15,1):
        time.append(t)
        date.append(day)

    list.sort(time)
    time[0] = 0
    blob_payload = {
        "value": value,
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

        #update table names
        self.init_table_names()

    #TODO create function to pull previous table names and update table names list with existing tables
    def init_table_names(self):
        self.cur.execute("SHOW TABLES")
        names = self.cur.fetchall()
        for n in names:
            TABLE_NAMES.append(n[0])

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


    def test_blob_insert(self, table_name, payload=None):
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

                # if sensor table doesn't exist:
                if not TABLE_NAMES.__contains__(table_name):
                    self.create_table(table_name, "INT")

                for id, time, value in zip(payload['date'], payload['time'], payload['value']):
                    self.cur.execute(f"INSERT INTO {table_name} (run_id, off_set, value) VALUES (%s, %s, %s);", (id, time, value))
                    self.connection.commit()

                self.log.info(f"successfully inserted into table: {table_name}")

        except mariadb.Error as err:
            self.log.error(f"Error inserting blob: {err}")

        else:
            self.log.info("Blob successfully inserted!!!")

        return payload


    def test_blob_retrieval(self, table_name, op_list=None, cols=[]):
        try:
            # if not isinstance(cols, list):
            #     return None
            # elif len(cols) == 0:
            #     cols.append('*')
            # # TODO create table columns list and add new ...
            #
            # for y in cols:
            #     if not isinstance(y, str):
            #         return None
            #
            # if op_list is not None:
            #     for y in op_list:
            #         if not isinstance(y, str):
            #             return None
            #         else:
            #             #might need to add space before WHERE
            #             op = 'WHERE ' + ''.join(o for o in op)
            # else:
            #     op = None

            # cols = ''.join(c for c in cols)
            # cols = ", ".join([f"`{col}`" for col in cols]
            # print(f"cols: {cols}")
            # print(f"op: {op}")

            #TODO if table name doesn't exist handle
            self.cur.execute(f"SELECT * FROM {TABLE_NAMES[0]}")
            self.cur.execute(f"SELECT * FROM {table_name}")
            # if op is None:
            #     self.cur.execute(f"SELECT %s FROM {TABLE_NAME}%s", (cols, op))
            # else:
            #     self.cur.execute(f"SELECT %s FROM {TABLE_NAME}", (cols,))
            # self.connection.commit()
            payload = self.cur.fetchall()
            run_table, steering_table = [],[]
            for i in payload:
                run_table.append(i[0])
                steering_table.append(i[2])

            if not (len(run_table) and len(steering_table)):
                self.log.error("Retrieval response was empty")
                return None
        except mariadb.Error as err:
            self.log.error(f"Error retrieving Blob! {err}")
        else:
            self.log.info("Successfully retrieved blob")
            return run_table, steering_table

    def create_table(self, name, type):
        if not isinstance(name, str) or len(name)==0:
            return None
        if not isinstance(type, str) or len(type)==0:
            return None
        #TODO create way to check if type is a valid mariadb type
        try:
            self.cur.execute(f"CREATE TABLE IF NOT EXISTS {name} (run_id TIMESTAMP NOT NULL, off_set INT DEFAULT 0, value {type}, PRIMARY KEY (run_id, off_set), FOREIGN KEY (run_id) REFERENCES run_table(run_id) ON DELETE CASCADE);")
            TABLE_NAMES.append(name)
        except mariadb.Error as err:
            self.log.error(f"Error creating table {name}: {err}")
        else:
            self.log.info(f"table {name} successfully created")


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
        print(TABLE_NAMES)
        payload = db.test_blob_insert("steering_data", payload=gen_rand_data(log, "2025:01:01 00:00"))
        payload = db.test_blob_insert("steering_data", payload=gen_rand_data(log, "2025:01:02 00:00"))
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
        db.clear_table()
    else:
        # Commit the changes to the database
        log.info("Data has been uploaded to the MariaDB database.")
        rt, st = db.test_blob_retrieval("steering_data")
        print(rt)
        print(st)
        db.clear_table()
        db_connection.commit()


    finally:
        # Close the cursor and database connection
        if cursor:
            cursor.close()
            log.info("cursor closed")
        if db_connection:
            db_connection.close()
            log.info("connection terminated")