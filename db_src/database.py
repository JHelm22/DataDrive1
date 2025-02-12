import mariadb
from random import randint

import os
from dotenv import load_dotenv
import logging


"""
Output data format:

dictionary_sensor_data = {
    "flexcase": str(flexcase),
    "date": str(run_timestamp),
    "time": [offset_values],
    "conditions": str(conditions),
    "driver": str(driver),
    "sensor1": ([data], str(unit)),
    ...,
    "sensorn": ([data], str(units))
}
"""

TABLE_NAMES = ['run_table', 'unit_table']

TYPE = "DOUBLE"


def gen_rand_data():
    date = []
    value = [float(randint(12, 200)) / float(x * (-1)) for x in range(2, 10)]
    time = []
    for t in range(0,15,1):
        time.append(t)

    list.sort(time)
    time[0] = 0
    blob_payload = {
        "flexcase": 'test',
        "date": '2025:01:01 00:00',
        "time": time,
        "conditions": 'rainy',
        "driver": 'harrison sanders halesworth 3rd',
        "sensor1": value,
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
    logging.basicConfig(filename="./logs/database_script.log",
                        format='%(asctime)s %(lineno)d %(message)s',
                        filemode='w',
                        level=logging.DEBUG
                        )
    log = logging.getLogger()
    log.info("logger successfully initialized")
    return log

def get_sensors(payload):
    # seperate the sensors from the non sensor keys in the payload dictionary
    non_sensors = ['flexcase', 'date', 'time', 'conditions', 'driver']
    keys = payload.keys()
    sensors = [sensor for sensor in keys if sensor not in non_sensors]  # dont think about it
    return sensors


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
            n = n[0]
            if not TABLE_NAMES.__contains__(str(n)) and not (n=='run_table' or n=='unit_table'):
                TABLE_NAMES.append(n)

    #TODO decide if we need this
    def clear_table(self):
        try:
            self.log.info("clearing table")
            self.cur.execute(f"DELETE FROM {TABLE_NAMES[0]}")
            self.connection.commit()
            self.cur.execute(f"DELETE FROM {TABLE_NAMES[2]}")
            self.connection.commit()
            self.log.info("successfully cleared table")
        except mariadb.Error as err:
            self.log.error(f'failed to clear table entries: {err}')
        else:
            self.log.info('successfully cleared table entries')


    # insert dictionary of sensor data into maraidb
    def insert_sensor_data(self, payload=None):
        if payload is None:
            self.log.error("No data was passed!!!")
            return None
        else:
            if isinstance(payload, dict):
                self.log.info("custom data")
            else:
                self.log.error("data was not a dictionary")
                return None

        try:
            if len(payload['date']) > 0:
                # if sensor table doesn't exist:
                if not TABLE_NAMES.__contains__(payload["flexcase"]):
                    self.create_table(payload)

                date = payload['date']
                print(date)
                self.cur.execute(f"INSERT INTO {TABLE_NAMES[0]} (run_id) SELECT %s WHERE NOT EXISTS (SELECT 1 FROM {TABLE_NAMES[0]} WHERE run_id = %s);", (date,date))
                self.connection.commit()
                self.log.info("here") #TODO delete
                self.cur.execute(f"SELECT run_num FROM {TABLE_NAMES[0]} WHERE run_id = (%s)", (date))
                self.connection.commit()
                id = self.cur.fetchall()
                self.log.info(f"successfully inserted date into table: {TABLE_NAMES[0]}; id: {id}")

                # insert sensor data into flex_case table
                table_name = payload['flexcase']
                sensor_names = get_sensors(payload)
                sensor_names.insert(0, 'date')
                sensor_names.insert(0, 'time')
                key_strings = ",".join(sensor_names)
                for elements in zip(*payload.values()):
                    self.cur.execute(f"INSERT INTO {table_name} ({key_strings}) VALUES ({elements});")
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

    def create_table(self, payload):
        name = payload['flexcase']

        sensors = get_sensors(payload)

        if not isinstance(name, str) or len(name)==0:
            return None
        try:
            #create the table
            self.cur.execute(f"CREATE TABLE IF NOT EXISTS {name} (run_num INT, off_set INT DEFAULT 0, PRIMARY KEY (run_num, off_set), FOREIGN KEY (run_num) REFERENCES run_table(run_num) ON DELETE CASCADE);")
            TABLE_NAMES.append(name)
            self.connection.commit()
            self.log.info("table_created")

            #insert the sensors
            for sensor in sensors:
                self.cur.execute(f"ALTER TABLE steering_data ADD COLUMN {sensor} DOUBLE;")
            self.connection.commit()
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
        payload = db.insert_sensor_data(gen_rand_data())
        payload = db.insert_sensor_data(gen_rand_data())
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
        # rt, st = db.test_blob_retrieval("steering_data")
        # print(rt)
        # print(st)
        # db.clear_table()
        # db_connection.commit()


    finally:
        # Close the cursor and database connection
        if cursor:
            cursor.close()
            log.info("cursor closed")
        if db_connection:
            db_connection.close()
            log.info("connection terminated")