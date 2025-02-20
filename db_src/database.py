import mariadb
from random import randint

import os
from dotenv import load_dotenv
import logging
import datetime

"""
Output data format:

dictionary_sensor_data = {
    "flexcase": str(flexcase), *string containing the flexcase*
    "date": str(run_timestamp), *string of the timestamp, format %y:%m:%d %H:%M:%S (year:month:day hours:minutes:seconds)*
    "off_set": [offset_values], *list of double values for the offset from the original time*
    "conditions": str(conditions), *string describing the conditions for that run*
    "driver": str(driver), *string of the name of the driver*
    "sensor1": [data], *sensor data in a list of double values*
    ...,
    "sensorn": [data], *same format for every sensor*
    "units": [(str(sensor_name), str(unit)), ...], *list of tuples matching sensor name to its respective unit*
}
"""

TABLE_NAMES = ['run_table', 'unit_table']

NON_SENSORS = ['flexcase', 'date', 'off_set', 'conditions', 'driver']

def get_sensors(payload):
    # separate the sensors from the non sensor keys in the payload dictionary
    keys = payload.keys()
    sensors = [sensor for sensor in keys if sensor not in NON_SENSORS]  # dont think about it
    return sensors

def get_fields(payload):
    # insert sensor data into flex_case table
    sensor_names = get_sensors(payload)
    sensor_names.insert(0, 'off_set')
    filtered_data = {key: payload[key] for key in sensor_names if key in payload}
    key_strings = ", ".join(sensor_names)
    # run_num is intentionally inserted after key_strings is made
    sensor_names.insert(0, 'run_num')
    return filtered_data, key_strings, sensor_names


class DB:

    def __init__(self):
        # initialize logging attribute
        self.__init_logs()

        #connect to DB, get cursor and connection attributes
        self.__connect_db()
        self.cur = self.connection.cursor()

        #update table names
        self.init_table_names()

    def __init_logs(self):
        # Create and configure logger
        logging.basicConfig(filename="./logs/database_script.log",
                            format='%(asctime)s %(lineno)d %(message)s',
                            filemode='w',
                            level=logging.DEBUG
                            )
        self.log = logging.getLogger()
        self.log.info("logger successfully initialized")

    def __connect_db(self):
        load_dotenv()
        self.connection = mariadb.connect(
            host=os.getenv("DB_HOST"),
            user=os.getenv("DB_USER"),
            password=os.getenv("DB_PASSWORD"),
            database=os.getenv("DB_NAME"),
        )
        self.connection.autocommit = True
        self.log.info('connection established')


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
        for x in NON_SENSORS:
            if [payload.keys()].__contains__(x):
                self.log.error('payload did not contain all the required keys')
                return None

        date = payload['date']
        table_name = payload['flexcase']
        try:
            payload = self.insert_into_units_table(payload)
            # if flexcase table doesn't exist create table
            if not TABLE_NAMES.__contains__(table_name):
                self.create_table(payload)

            self.insert_into_run_table(date)

            id = self.retrieve_run_num(date)

            # sensor_names also contains run_number, key_strings and filtered_data do not
            filtered_data, key_strings, sensor_names = get_fields(payload)

            self.insert_into_flexcase_table(filtered_data, id, key_strings, sensor_names, table_name)

        except mariadb.Error as err:
            self.log.error(f"Error inserting: {err}")

        else:
            self.log.info("Successfully inserted!!!")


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

    def retrieve_run_num(self, date):
        date = datetime.datetime.strptime(date, "%Y:%m:%d %H:%M:%S")
        self.cur.execute(f"SELECT run_num FROM {TABLE_NAMES[0]} WHERE run_id = %s", (date,))
        id = self.cur.fetchall()[0][0]
        self.log.info(f"successfully retrieved run number {id} from {TABLE_NAMES[0]}")
        return id

    def get_existing_cols(self):
        # (table name, database name)
        strings = ('test', 'datadrive')
        self.cur.execute(f"SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS WHERE TABLE_NAME = %s AND TABLE_SCHEMA = %s;", strings)
        existing_cols = self.cur.fetchall()
        existing_cols = [col[0] for col in existing_cols]
        return existing_cols

    def init_table_names(self):
        #update table names list
        self.cur.execute("SHOW TABLES")
        names = self.cur.fetchall()
        for n in names:
            n = str(n[0])
            if not TABLE_NAMES.__contains__(n):
                TABLE_NAMES.append(n)

    def clear_tables(self):
        try:
            self.log.info("clearing table")
            for table in TABLE_NAMES:self.cur.execute(f"DELETE FROM {table}")
            self.log.info("successfully cleared table")
        except mariadb.Error as err:
            self.log.error(f'failed to clear table entries: {err}')
        else:
            self.log.info('successfully cleared table entries')

    def insert_into_run_table(self, date):
        self.cur.execute(
            f"INSERT INTO {TABLE_NAMES[0]} (run_id) SELECT %s WHERE NOT EXISTS (SELECT 1 FROM {TABLE_NAMES[0]} WHERE run_id = %s);",
            (date, date)
        )
        self.log.info(f"successfully inserted date into table: {TABLE_NAMES[0]}")

    def insert_into_units_table(self, payload):
        units_list = payload.pop('units')
        for unit_tuple in units_list:
            sensor = str(unit_tuple[0])
            unit = str(unit_tuple[1])
            self.cur.execute(
                f"INSERT INTO {TABLE_NAMES[1]} (sensor, units) SELECT %s, %s WHERE NOT EXISTS (SELECT 1 FROM {TABLE_NAMES[1]} WHERE sensor = %s);",
                (sensor, unit, sensor)
            )
        self.log.info(f"successfully inserted date into table: {TABLE_NAMES[1]}")
        return payload

    def insert_into_flexcase_table(self, filtered_data, id, key_strings, sensor_names, table_name):
        #TODO handle units part of tuple
        for elements in zip(*filtered_data.values()):
            elements = elements
            try:
                self.cur.execute(
                    f"INSERT INTO {table_name} ({key_strings}, run_num) VALUES {str(elements)},%s;, [id]"
                )
            except:
                # get missing columns and add them to table before inserting
                missing_cols = [x for x in sensor_names if x not in self.get_existing_cols()]
                self.add_col(table_name, missing_cols)

                self.cur.execute(
                    f"INSERT INTO {table_name} ({key_strings}, run_num) VALUES {str(elements).rstrip(')')},%d);", [id]
                )
                self.log.info(f"successfully inserted into table: {table_name}")
