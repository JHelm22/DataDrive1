import mariadb
from random import randint

import os
from dotenv import load_dotenv
import logging
import datetime

"""
Output data format:

dictionary_sensor_data = {
    "flexcase": str(flexcase),
    "date": str(run_timestamp),
    "off_set": [offset_values],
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
        "off_set": time,
        "conditions": 'rainy',
        "driver": 'harrison sanders halesworth 3rd',
        "sensor1": value,
        "sensor2": value,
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
    non_sensors = ['flexcase', 'date', 'off_set', 'conditions', 'driver']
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
            self.cur.execute(f"DELETE FROM {TABLE_NAMES[2]}")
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
                self.cur.execute(f"INSERT INTO {TABLE_NAMES[0]} (run_id) SELECT %s WHERE NOT EXISTS (SELECT 1 FROM {TABLE_NAMES[0]} WHERE run_id = %s);", (date,date))
                self.log.info(f"successfully inserted date into table: {TABLE_NAMES[0]}")
                date = datetime.datetime.strptime(date, "%Y:%m:%d %H:%M")
                self.cur.execute(f"SELECT run_num FROM {TABLE_NAMES[0]} WHERE run_id = %s", (date,))
                id = self.cur.fetchall()[0][0]
                self.log.info(f"successfully retrieved run number {id} from {TABLE_NAMES[0]}")

                # insert sensor data into flex_case table
                table_name = payload['flexcase']
                sensor_names = get_sensors(payload)
                sensor_names.insert(0, 'off_set')
                filtered_data = {key: payload[key] for key in sensor_names if key in payload}
                key_strings = ", ".join(sensor_names)

                sensor_names.insert(0, 'run_num')

                for elements in zip(*filtered_data.values()):
                    # print(len(elements))
                    # elements = ",".join(str(elements))
                    # print(isinstance(str(elements), str))
                    # print(str(elements))
                    try:
                        print(f"INSERT INTO {table_name} ({key_strings}, run_num) VALUES {str(elements).rstrip(')')},%d);", [id])
                        self.cur.execute(
                            f"INSERT INTO {table_name} ({key_strings}, run_num) VALUES {str(elements)},%s;, [id]"
                            )
                    except:
                        existing_cols = self.get_existing_cols()
                        missing_cols = [x for x in sensor_names if x not in existing_cols] #TODO fix this
                        print(missing_cols)
                        print(sensor_names)
                        print(existing_cols)
                        self.add_col(table_name, missing_cols)

                        self.cur.execute(f"INSERT INTO {table_name} ({key_strings}, run_num) VALUES {str(elements).rstrip(')')},%d);", [id])
                        self.connection.commit()
                    # print(f"INSERT INTO {table_name} ({key_strings}) VALUES {str(elements)};")
                    # print(elements)

                        self.log.info(f"successfully inserted into table: {table_name}")

        except mariadb.Error as err:
            self.log.error(f"Error inserting: {err}")

        else:
            self.log.info("Successfully inserted!!!")

        return payload

    def get_existing_cols(self):
        # (table name, database name)
        strings = ('test', 'datadrive')
        self.cur.execute(f"SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS WHERE TABLE_NAME = %s AND TABLE_SCHEMA = %s;", strings)
        existing_cols = self.cur.fetchall()
        existing_cols = [col[0] for col in existing_cols]
        return existing_cols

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
            self.log.info("table_created")

            self.add_col(name, sensors)
        except mariadb.Error as err:
            self.log.error(f"Error creating table {name}: {err}")
        else:
            self.log.info(f"table {name} successfully created")

    def add_col(self, table_name, sensors):
        #TODO type checking params
        # insert the sensors
        for sensor in sensors:
            self.cur.execute(f"ALTER TABLE {table_name} ADD COLUMN {sensor} DOUBLE;")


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
        # payload = db.insert_sensor_data(gen_rand_data())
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
        # db.clear_table()
    else:
        # Commit the changes to the database
        log.info("Data has been uploaded to the MariaDB database.")
        # rt, st = db.test_blob_retrieval("steering_data")
        # print(rt)
        # print(st)
        # db.clear_table()
        # db_connection.()


    finally:
        # Close the cursor and database connection
        if cursor:
            cursor.close()
            log.info("cursor closed")
        if db_connection:
            db_connection.close()
            log.info("connection terminated")