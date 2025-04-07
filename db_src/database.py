import mariadb

import os
from dotenv import load_dotenv
import logging
import datetime
import csv
#from PyQt5.QtCore import QVariant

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

FLEX_CASES = ['Steering', 'Motor', 'IMU', 'Wheel', 'ControlPanel', 'Ignition', 'spi', 'GPS', 'MPU']

KPI_SENSORS = [('rt_IMUaY', 'IMU'), ('GPS_HorSpd', 'GPS')]


def get_sensors(payload):
    """
        Extracts and returns sensor names from a payload dictionary.

        Args:
            payload (dict): A dictionary containing sensor and metadata.

        Returns:
            list: List of sensor names (keys not in NON_SENSORS).
        """
    keys = payload.keys()
    # create list of sensor names by removing the non sensor keys
    sensors = [sensor for sensor in keys if sensor not in NON_SENSORS]
    return sensors

"""
get_fields(payload):
    - payload (dict): dictionary of sensor data and meta data, keys = sensor names, values = sensor data lists
    - output (tuple): filtered_data (dict), key_strings (str), sensor_names (list)
    - purpose: separate the sensors from the non sensor keys in the payload dictionary
"""
def get_fields(payload: dict):
    # insert sensor data into flex_case table
    sensor_names = get_sensors(payload)
    sensor_names.insert(0, 'off_set')
    filtered_data = {key: payload[key] for key in sensor_names if key in payload}
    key_strings = ", ".join(sensor_names)
    # run_num is intentionally inserted after key_strings is made
    sensor_names.insert(0, 'run_num')
    return filtered_data, key_strings, sensor_names


def parse_csv(fp: str):
    #TODO delete .csv files after parsing
    with (open(fp, mode='r', newline='', encoding='utf-8') as file):
        reader = csv.DictReader(file)

        sensors = reader.fieldnames
        payload = [{'flexcase': str(flex)} for flex in FLEX_CASES]
        for flexcase in payload:
            flexcase.update({sensor: [] for sensor in sensors if sensor.__contains__(flexcase['flexcase'])})
            flexcase.update({'off_set': []})

        for row in reader:
            #TODO check sensor name for flexcase and add it to correct dict
            # use switch case to append to correct dict, maybe helper funct. too
            for dictionary in payload:
                for sensor in sensors:
                    name = dictionary['flexcase']
                    if sensor.__contains__(name):
                        if row[sensor] == '':
                            dictionary[sensor].append('NULL')
                        else:
                            dictionary[sensor].append(float(row[sensor]))
                if row['rt_tout'] == '':
                    dictionary['off_set'].append('NULL')
                else:
                    dictionary['off_set'].append(float(row['rt_tout']))

    return payload

def insert_meta_data(meta_data, payload_list: list):
    #Convert QVariant to python dictionary
    #meta_data = dict(QVariant(meta_data).value())
    meta_data = dict(meta_data)
    #Update dictionary to contain meta data kv pairs
    for payload in payload_list:
        payload.update(meta_data)

    return payload_list



class DB:
    """
    Singleton class to handle all database operations with a MariaDB instance.

    Includes methods to insert, retrieve, and filter sensor data as well as manage tables and metadata.
    """

    def __init__(self):
        # initialize logging attribute
        self.__init_logs()

        #connect to DB, get cursor and connection attributes
        self.__connect_db()
        self.cur = self.connection.cursor()

        os.chdir(os.curdir)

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

    def init_table_names(self):
        #update table names list
        self.cur.execute("SHOW TABLES")
        names = self.cur.fetchall()
        for n in names:
            n = str(n[0])
            if not TABLE_NAMES.__contains__(n):
                TABLE_NAMES.append(n)

###################################################################
    #Main Functions

    # insert dictionary of sensor data into maraidb
    def insert_sensor_data(self, fp: str, meta_data: dict):

        payload_list = parse_csv(fp)


        if payload_list is None:
            self.log.error("csv not found")
            return None

        payload_list = insert_meta_data(meta_data, payload_list)

        for payload in payload_list:
            for x in NON_SENSORS:
                if [payload.keys()].__contains__(x): #TODO review this
                    self.log.error('payload did not contain all the required keys')
                    return None

            date = payload['date']
            table_name = payload['flexcase']

            try:
                # payload = self.insert_into_units_table(payload)
                #TODO get units working, uncomment line above

                # if flexcase table doesn't exist create table
                if not TABLE_NAMES.__contains__(table_name):
                    self.create_table(payload)

                self.insert_into_run_table(date)

                id = self.retrieve_run_num(date)

                self.insert_meta_data(id, meta_data)

                # sensor_names also contains run_number, key_strings and filtered_data do not
                filtered_data, key_strings, sensor_names = get_fields(payload)

                self.insert_into_flexcase_table(filtered_data, id, key_strings, sensor_names, table_name)

                self._set_kpis(id)

            except mariadb.Error as err:
                self.log.error(f"Error inserting: {err}")

            else:
                self.log.info("Successfully inserted!!!")


    def retrieve_data(self, date: str):
        try:
            run_number = self.retrieve_run_num(date)

            data_dictionary = {}
            run_num = []
            off_set = []

            for table in TABLE_NAMES:
                if table == 'run_table' or table == 'unit_table':
                    continue
                if data := self.retrieve_sensor_data(table, run_number):
                    # data_dictionaries_list.append(data)
                    run_num = data.pop('run_num', None)
                    off_set = data.pop('off_set', None)
                    data_dictionary.update(data)

            data_dictionary.update({'run_num': run_num, 'off_set': off_set})

            return data_dictionary


        except mariadb.Error as err:
            self.log.error(f"Error retrieving data: {err}")
        else:
            self.log.info("successfully retrieved data")


    def dict_to_csv(self, date: str):
        # retrieve data from run date
        payload = self.retrieve_data(date)

        self.log.info(f"retrieved data from {date}")

        csv_file = f"./retrieved_data/{date}_data.csv"

        # Writing to CSV file
        with open(csv_file, mode="w", newline="") as file:
            # Define the fieldnames (column names)
            fieldnames = list(payload.keys())

            # Create a DictWriter object
            writer = csv.DictWriter(file, fieldnames=fieldnames)

            # Write the header row
            writer.writeheader()

            # Transpose: convert list of columns → list of rows
            rows = zip(*[payload[key] for key in fieldnames])

            # Write data rows
            for row_values in rows:
                row_dict = dict(zip(fieldnames, row_values))
                writer.writerow(row_dict)

            self.log.info(f"successfully wrote to {csv_file}")

        return csv_file


##################################################################
    #Helper Functions

    def create_table(self, payload: dict):
        name = payload['flexcase']

        sensors = get_sensors(payload)

        if not isinstance(name, str) or len(name)==0:
            return None
        try:
            #create the table
            self.cur.execute(f"CREATE TABLE IF NOT EXISTS {name} (run_num INT, off_set DOUBLE DEFAULT 0, PRIMARY KEY (run_num, off_set), FOREIGN KEY (run_num) REFERENCES run_table(run_num) ON DELETE CASCADE);")
            TABLE_NAMES.append(name)
            self.log.info("table_created")

            self.add_col(name, sensors)
        except mariadb.Error as err:
            self.log.error(f"Error creating table {name}: {err}")
        else:
            self.log.info(f"table {name} successfully created")

    def add_col(self, table_name: str, sensors: list):
        #TODO type checking params
        # insert the sensors
        for sensor in sensors:
            self.cur.execute(f"ALTER TABLE {table_name} ADD COLUMN {sensor} DOUBLE;")

    def retrieve_run_num(self, date: str):
        date = datetime.datetime.strptime(date, "%Y:%m:%d %H:%M:%S")
        self.cur.execute(f"SELECT run_num FROM {TABLE_NAMES[0]} WHERE run_id = %s", (date,))
        id = self.cur.fetchall()[0][0]
        self.log.info(f"successfully retrieved run number {id} from {TABLE_NAMES[0]}")
        return id

    def get_existing_cols(self, table_name: str):
        # (table name, database name)
        strings = (table_name, 'datadrive')
        self.cur.execute(f"SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS WHERE TABLE_NAME = %s AND TABLE_SCHEMA = %s;", strings)
        existing_cols = self.cur.fetchall()
        existing_cols = [col[0] for col in existing_cols]
        return existing_cols

    def clear_tables(self):
        try:
            self.log.info("clearing table")
            for table in TABLE_NAMES:self.cur.execute(f"DELETE FROM {table}")
            self.log.info("successfully cleared table")
        except mariadb.Error as err:
            self.log.error(f'failed to clear table entries: {err}')
        else:
            self.log.info('successfully cleared table entries')

    def insert_into_run_table(self, date: str):
        self.cur.execute(
            f"INSERT INTO {TABLE_NAMES[0]} (run_id) SELECT %s WHERE NOT EXISTS (SELECT 1 FROM {TABLE_NAMES[0]} WHERE run_id = %s);",
            (date, date)
        )

        self.log.info(f"successfully inserted date into table: {TABLE_NAMES[0]}")

    def insert_meta_data(self, id: str|int, meta_data: dict):
        driver = meta_data['driver']
        conditions = meta_data['conditions']

        self.cur.execute(f"UPDATE {TABLE_NAMES[0]} SET conditions = %s, driver = %s WHERE run_num = %s;", (conditions, driver, id))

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

    def insert_into_flexcase_table(self, filtered_data: dict, id: str|int, key_strings, sensor_names: list, table_name: str):
        for elements in zip(*filtered_data.values()):
            try:
                if len(filtered_data.keys()) <= 1:
                    continue
                self.cur.execute(
                    f"INSERT INTO {table_name} ({key_strings}, run_num) VALUES {str(elements)},%s;, [id]"
                )
            except:
                # get missing columns and add them to table before inserting
                missing_cols = [x for x in sensor_names if x not in self.get_existing_cols(table_name)]
                self.add_col(table_name, missing_cols)

                self.cur.execute(
                    f"INSERT INTO {table_name} ({key_strings}, run_num) VALUES {str(elements).rstrip(')')},%d);", [id]
                )
                self.log.info(f"successfully inserted into table: {table_name}")

    def _set_kpis(self, id: str|int):

        try:
            for sensor, table in KPI_SENSORS:
                self.log.info(f'calculating max and avg {sensor} for run_num {id}')
                self.cur.execute(f"""UPDATE run_table SET
                max_{sensor} = (SELECT MAX(ABS({sensor})) FROM {table} WHERE run_num = {id}),
                avg_{sensor} = (SELECT AVG(ABS({sensor})) FROM {table} WHERE run_num = {id})
                WHERE run_num = {id};""")

        except mariadb.Error as err:
            self.log.error(f"couldn't calculate max or avg: {err}")

    def filter_kpis(
            self,
            max_rt_IMUaY_thresh=None,
            max_GPS_HorSpd_thresh=None,
            avg_rt_IMUaY_min=None,
            avg_rt_IMUaY_max=None,
            avg_GPS_HorSpd_min=None,
            avg_GPS_HorSpd_max=None,
            driver=None,
            weather=None
    ):
        try:
            base_query = "SELECT run_num FROM run_table"
            conditions = []
            params = []

            # Dynamically add conditions
            if weather is not None:
                conditions.append("conditions = %s")
                params.append(weather)

            if driver is not None:
                conditions.append("driver = %s")
                params.append(driver)

            if max_rt_IMUaY_thresh is not None:
                conditions.append("max_rt_IMUaY < %s")
                params.append(max_rt_IMUaY_thresh)

            if max_GPS_HorSpd_thresh is not None:
                conditions.append("max_GPS_HorSpd < %s")
                params.append(max_GPS_HorSpd_thresh)

            if avg_rt_IMUaY_min is not None:
                conditions.append("avg_rt_IMUaY >= %s")
                params.append(avg_rt_IMUaY_min)

            if avg_rt_IMUaY_max is not None:
                conditions.append("avg_rt_IMUaY <= %s")
                params.append(avg_rt_IMUaY_max)

            if avg_GPS_HorSpd_min is not None:
                conditions.append("avg_GPS_HorSpd >= %s")
                params.append(avg_GPS_HorSpd_min)

            if avg_GPS_HorSpd_max is not None:
                conditions.append("avg_GPS_HorSpd <= %s")
                params.append(avg_GPS_HorSpd_max)

            # Combine the query
            if conditions:
                query = base_query + " WHERE " + " AND ".join(conditions)
            else:
                query = base_query  # No filters applied

            # Execute the query
            self.cur.execute(query, params)
            return self.cur.fetchall()

        except mariadb.Error as err:
            self.log.error(err)
            return None

    def get_run_info(self, run_nums: list):
        run_info = []

        try:
            for run_num in run_nums:
                self.cur.execute(f"SELECT * FROM run_table WHERE run_num = %s", (run_num[0],))
                payload = self.cur.fetchall()
                if len(payload) > 0:
                    run_info.append(payload)
            return run_info

        except mariadb.Error as err:
            self.log.error(f"Error retrieving run info: {err}")
            return None

        except TypeError as err:
            self.log.error(f"Error retrieving run info: {err}")
            return None

    def retrieve_run_dates(self):
        self.cur.execute(f"SELECT run_id FROM {TABLE_NAMES[0]}")

        payload = self.cur.fetchall()
        return [str(x[0]) for x in payload]

    def retrieve_sensor_data(self, table_name: str, run_num: str|int):
        cols = self.get_existing_cols(table_name)
        self.connection.commit()
        self.cur.execute(f"SELECT * FROM {table_name} WHERE run_num = %s", (run_num,))
        payload = self.cur.fetchall()

        if not len(payload):
            return

        num_cols = len(cols)
        len_tuple = len(payload[0])
        formated_payload = {key: None for key in cols}
        payload = list(zip(*payload))
        for index in range(num_cols):

            formated_payload[str(cols[index])] = list(payload[index])

        # formated_payload.update({'flexcase': table_name})

        #TODO uncomment
        # formated_payload.update({'units': self.get_units(cols)})


        return formated_payload

    def get_units(self, sensors: list):
        if sensors.__contains__('run_num'):
            sensors.remove('run_num')
        if sensors.__contains__('off_set'):
            sensors.remove('off_set')

        for sensor in sensors:
            self.cur.execute(f"SELECT * FROM {TABLE_NAMES[1]}")

        return self.cur.fetchall()

    def close_con(self):
        # Close the cursor and database connection
        if self.cur:
            self.cur.close()
            self.log.info("cursor closed")
        if self.connection:
            self.connection.close()
            self.log.info("connection terminated")

