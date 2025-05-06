import pymysql

import os
from dotenv import load_dotenv
import logging
import datetime
import csv
import hashlib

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

TABLE_NAMES = ['run_table', 'unit_table', 'data_upload_log']

NON_SENSORS = ['flexcase', 'date', 'off_set', 'conditions', 'driver']

FLEX_CASES = ['Steering', 'Motor', 'IMU', 'Wheel', 'ControlPanel', 'Ignition', 'spi', 'GPS', 'MPU', 'DriverInput']

KPI_SENSORS = [('rt_IMUaY', 'IMU'), ('GPS_HorSpd', 'GPS')]



def get_sensors(payload):
    """
        Extracts and returns sensor names from a payload dictionary.
        :param payload: A dictionary containing sensor and metadata.
        :type payload: dictionary
        :return A list of sensor names extracted from the payload.
        :rtype: list
        """
    keys = payload.keys()
    sensors = [sensor for sensor in keys if sensor not in NON_SENSORS]
    return sensors

def compute_file_checksum(filepath):
    """
    Compute the SHA-256 checksum of a file.
    :param filepath: Path to the file.
    :type filepath: str
    :return: SHA-256 checksum of the file.
    :rtype: str
    """
    sha256 = hashlib.sha256()
    with open(filepath, "rb") as f:
        for chunk in iter(lambda: f.read(4096), b""):
            sha256.update(chunk)
    return sha256.hexdigest()

def get_fields(payload: dict):
    """
    Extracts sensor names from the payload and returns a filtered dictionary of sensor data.
    :param payload: dictionary of sensor data and metadata, keys = sensor names, values = sensor data lists
    :type payload: dict
    :return sensor_data: dictionary of sensor data, keys = sensor names, values = sensor data lists
    :return keys_string: string of sensor names separated by commas
    :return sensor_names: list of sensor names
    :rtype tuple
        :rtype sensor_data: dictionary
        :rtype keys_string: string
        :rtype sensor_names: list
    """
    sensor_names = get_sensors(payload)

    sensor_names.insert(0, 'off_set')
    sensor_data = {key: payload[key] for key in sensor_names if key in payload}

    keys_string = ", ".join(sensor_names)
    sensor_names.insert(0, 'run_num')

    return sensor_data, keys_string, sensor_names



def parse_csv(fp: str, log=None):
    """
    Parses a CSV file containing the sensor data and returns a list of dictionaries containing sensor data.
    :param fp: filepath to the CSV file
    :type fp: string
    :return: payload: list of dictionaries containing sensor data as values and sensor names as keys
    :rtype: dictionary
    """
    #TODO delete .csv files after parsing
    if log is not None:
        log.info(f"cur_dir: {os.getcwd()}")
    with (open(fp, mode='r', newline='', encoding='utf-8') as file):
        reader = csv.DictReader(file)

        sensors = reader.fieldnames
        payload = [{'flexcase': str(flexcase)} for flexcase in FLEX_CASES]

        for flexcase in payload:
            flexcase.update({sensor: [] for sensor in sensors if sensor.__contains__(flexcase['flexcase'])})
            flexcase.update({'off_set': []})

        for row in reader:
            for dictionary in payload:
                for sensor in sensors:
                    name = dictionary['flexcase']
                    if sensor.__contains__(name):
                        if row[sensor] == '':
                            dictionary[sensor].append(None)
                        else:
                            dictionary[sensor].append(float(row[sensor]))
                if row['rt_tout'] == '':
                    # dictionary['off_set'].append(None)
                    continue
                else:
                    dictionary['off_set'].append(float(row['rt_tout']))

    return payload, sensors

class DB:
    """
    Singleton class to handle all database operations with a MariaDB instance.

    Includes methods to insert, retrieve, and filter sensor data as well as manage tables and metadata.
    """

    def __init__(self):
        """
        Initializes the database connection and logging.
        """
        self.__init_logs()

        self.__connect_db()
        self.cur = self.connection.cursor()

        #os.chdir(os.curdir)

        self.init_table_names()

    def __init_logs(self):
        """
        initializes the logging configuration for the database operations.
        """
        logging.basicConfig(filename="/home/pi/Documents/seniordesigndatadriven/helmUI/db_src/logs/database_script.log",
                            format='%(asctime)s %(lineno)d %(message)s',
                            filemode='w',
                            level=logging.DEBUG
                            )
        self.log = logging.getLogger()
        self.log.info("logger successfully initialized")

    def __connect_db(self):
        """
        Connects to the MariaDB database using credentials from environment variables.
        """
        load_dotenv()
        self.connection = pymysql.connect(
            host=os.getenv("DB_HOST"),
            user=os.getenv("DB_USER"),
            password=os.getenv("DB_PASSWORD"),
            database=os.getenv("DB_NAME"),
        )
        self.connection.autocommit = True
        self.log.info('connection established')

    def init_table_names(self):
        """
        Initializes the table names by retrieving them from the database.
        """
        self.cur.execute("SHOW TABLES")
        names = self.cur.fetchall()
        for n in names:
            n = str(n[0])
            if not TABLE_NAMES.__contains__(n):
                TABLE_NAMES.append(n)

###################################################################
    #Main Functions

    def insert_sensor_data(self, fp: str, meta_data):
        """
        Inserts sensor data from a CSV file into the database.  Main function controlling the data flow.
        :param fp: filepath to the CSV file with the sensor data
        :type fp: string
        :param meta_data: metadata information to be added to the payload in dict like Qt object
        :type meta_data: QMap | dictionary
        """

        self.log.info(fp)
        try:
            payload_list, original_sensor_order = parse_csv(fp, self.log)
        except Error as err:
            self.log.info(err)

        self.log.info("here")
        if payload_list is None:
            self.log.error("csv not found")
            return None

        payload_list = self.add_meta_data(meta_data, payload_list)

        for payload in payload_list:
            for non_sensor in NON_SENSORS:
                if [payload.keys()].__contains__(non_sensor):
                    self.log.error('payload did not contain all the required keys')
                    return None

            date = payload['date']
            self.log.info(date)
            table_name = payload['flexcase']

            try:
                # payload = self.insert_into_units_table(payload)
                #TODO get units working, uncomment line above

                if not TABLE_NAMES.__contains__(table_name):
                    self.create_table(payload)

                self.insert_into_run_table(date)

                run_num = self.retrieve_run_num(date)

                self.insert_meta_data(run_num, payload)

                sensor_data, keys_string, sensor_names = get_fields(payload)

                self.insert_into_flexcase_table(sensor_data, run_num, keys_string, sensor_names, table_name)

                self._set_kpis(run_num)

            except pymysql.Error as err:
                self.log.error(f"Error inserting: {err}")

        checksum = compute_file_checksum(fp)

        self.cur.execute("""
            INSERT INTO data_upload_log (filename, run_id, checksum, status)
            VALUES (%s, %s, %s, %s)
            """, (os.path.basename(fp), payload_list[0]['date'], checksum, 'success')
                         )

        self.dict_to_csv(date, original_sensor_order, fp)

        self.log.info(f"Checksum logged: {checksum}")

        self.log.info("Successfully inserted!!!")


    def retrieve_data(self, date: str):
        """
        Retrieves sensor data from the database for a given date.
        :param date: date string in the format %Y:%m:%d %H:%M:%S of the run
        :type date: string
        :return: the sensor data
        :rtype: dictionary
        :raises pymysql.Error: if there is an error retrieving the data
        """
        try:
            run_number = self.retrieve_run_num(date)

            data_dictionary = {}
            run_num = []
            off_set = []

            for table in TABLE_NAMES:
                if table == "data_upload_log" or table == 'run_table' or table == 'unit_table':
                    continue
                if data := self.retrieve_sensor_data(table, run_number):
                    # data_dictionaries_list.append(data)
                    run_num = data.pop('run_num', None)
                    off_set = data.pop('off_set', None)
                    data_dictionary.update(data)

            data_dictionary.update({'run_num': run_num, 'off_set': off_set})

            return data_dictionary

        except pymysql.Error as err:
            self.log.error(f"Error retrieving data: {err}")


    def dict_to_csv(self, date: str, custom_order: list = None, original_fp: str = None):
        """
        Converts the retrieved data into a CSV file format and save it to ./retrieved_data/
        :param date: date string in the format %Y:%m:%d %H:%M:%S of the run
        :type date: string
        :param custom_order: list of sensor names in the order they should be written to the CSV file
        :type custom_order: list
        :param original_fp: filepath to the original CSV file
        :type original_fp: string
        :return: csv_file: filepath to the CSV file
        :rtype: string
        """
        payload = self.retrieve_data(date)

        payload['rt_tout'] = payload.pop('off_set')

        csv_file = f"/home/pi/Documents/seniordesigndatadriven/helmUI/db_src/retrieved_data/{date}_data.csv"


        with open(csv_file, mode="w+", newline="") as file:

            #transpose rows
            rows = zip(*[payload[key] for key in custom_order])

            writer = csv.DictWriter(file, fieldnames=custom_order, lineterminator='\n')

            writer.writeheader()

            for row_values in rows:
                row_dict = dict(zip(custom_order, row_values))
                writer.writerow(row_dict)

            # remove last newline character
            file.seek(file.tell() - 1)
            file.truncate()

            self.log.info(f"successfully wrote to {csv_file}")

        verify = self.verify_data_integrity(csv_file, date)

        if not verify:
            self.log.error("Data integrity check failed. Check raw data csv file for malformed data, missing columns, or other issues.")
            return None
        else:
            # self.remove_file(original_fp)
            self.remove_file(csv_file)

        self.log.info("successfully retrieved data")

        return csv_file


##################################################################
    #Helper Functions

    def create_table(self, payload: dict):
        """
        Creates a new table in the database based on the payload data. If the table doesn't exist for that flex case, it creates a new one.
        :param payload: dictionary containing the sensor data and metadata
        :type payload: dictionary
        :exception pymysql.Error: if there is an error creating the table
        """
        name = payload['flexcase']

        sensors = get_sensors(payload)

        if not isinstance(name, str) or len(name)==0:
            return None
        try:
            self.cur.execute(f"CREATE TABLE IF NOT EXISTS {name} (run_num INT, off_set DOUBLE DEFAULT 0, PRIMARY KEY (run_num, off_set), FOREIGN KEY (run_num) REFERENCES run_table(run_num) ON DELETE CASCADE);")
            TABLE_NAMES.append(name)

            self.add_col(name, sensors)
        except pymysql.Error as err:
            self.log.error(f"Error creating table {name}: {err}")

    def add_col(self, table_name: str, sensors: list):
        """
        Adds new columns to the specified table for each sensor in the list.
        :param table_name: name of the table to add columns to
        :type table_name: string
        :param sensors: list of sensor names to add as columns
        :type sensors: list
        """
        for sensor in sensors:
            self.cur.execute(f"ALTER TABLE {table_name} ADD COLUMN {sensor} DOUBLE;")

    def retrieve_run_num(self, date: str):
        """
        Retrieves the run number for a given date from the database.
        :param date: date string in the format %Y:%m:%d %H:%M:%S of the run
        :type date: string
        :return: the run number
        :rtype: int
        """
        date = datetime.datetime.strptime(date, "%Y:%m:%d %H:%M:%S")
        self.cur.execute(f"SELECT run_num FROM {TABLE_NAMES[0]} WHERE run_id = %s", (date,))
        run_num = self.cur.fetchall()[0][0]
        return run_num

    def get_existing_cols(self, table_name: str):
        """
        Retrieves the existing columns of a specified table from the database.
        :param table_name: name of the table to check
        :type table_name: string
        :return: list of existing column names
        :rtype: list
        """
        strings = (table_name, 'datadrive')
        self.cur.execute(f"SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS WHERE TABLE_NAME = %s AND TABLE_SCHEMA = %s;", strings)
        existing_cols = self.cur.fetchall()
        existing_cols = [col[0] for col in existing_cols]
        if 'other' in existing_cols:
            existing_cols.remove('other')
        return existing_cols

    def clear_tables(self):
        """
        Clears all entries from the specified tables in the database.
        :exception pymysql.Error: if there is an error clearing the tables
        """
        try:
            for table in TABLE_NAMES:self.cur.execute(f"DELETE FROM {table}")
        except pymysql.Error as err:
            self.log.error(f'failed to clear table entries: {err}')

    def insert_into_run_table(self, date: str):
        """
        Inserts a new entry into the run_table with the given date if it doesn't already exist.
        :param date: date string in the format %Y:%m:%d %H:%M:%S of the run
        :type date: string
        """
        self.cur.execute(
            f"INSERT INTO {TABLE_NAMES[0]} (run_id) SELECT %s WHERE NOT EXISTS (SELECT 1 FROM {TABLE_NAMES[0]} WHERE run_id = %s);",
            (date, date)
        )

    def insert_meta_data(self, run_num: str|int, meta_data: dict):
        """
        Inserts metadata information into the run_table for a specific run number.
        :param run_num: run number to insert metadata for
        :type run_num: string|int
        :param meta_data: metadata information to be added to the payload
        :type meta_data: dictionary
        """
        driver = meta_data['driver']
        conditions = meta_data['conditions']

        self.cur.execute(f"UPDATE {TABLE_NAMES[0]} SET conditions = %s, driver = %s WHERE run_num = %s;", (conditions, driver, run_num))

    def add_meta_data(self, meta_data: str | dict, payload_list: dict):
        """
        Updates the payload list with metadata information.
        :param meta_data: metadata information to be added to the payload
        :type meta_data: string | dictionary
        :param payload_list: list of all the flexcase dictionaries to be inserted
        :type payload_list: list
        :return: list of all the flexcase dictionaries with metadata added
        :rtype: list
        """
        try:
            meta_data = dict(meta_data)
        except TypeError as err:
            self.log.error(f"Error converting QVariant to dictionary: {err}")

        for payload in payload_list:
            payload.update(meta_data)

        return payload_list

    def insert_into_units_table(self, payload: dict):
        """
        Inserts unit information into the unit_table for each sensor in the payload. It checks if the table doesn't already contain a unit for that sensor.
        :param payload: dictionary containing units, can contain other data as well without affecting fucntionality
        :type payload: dictionary
        :return: payload: the original payload WITHOUT the units information
        :rtype: dictionary
        """
        units_list = payload.pop('units')
        for unit_tuple in units_list:
            sensor = str(unit_tuple[0])
            unit = str(unit_tuple[1])
            self.cur.execute(
                f"INSERT INTO {TABLE_NAMES[1]} (sensor, units) SELECT %s, %s WHERE NOT EXISTS (SELECT 1 FROM {TABLE_NAMES[1]} WHERE sensor = %s);",
                (sensor, unit, sensor)
            )
        return payload

    def insert_into_flexcase_table(self, filtered_data: dict, run_num: str|int, key_strings, sensor_names: list, table_name: str):
        """
        Inserts sensor data into the specified flexcase table for a given run number. It checks if the table doesn't already contain data for that run number.
        :param filtered_data: dictionary containing sensor data and sensor names as keys
        :type filtered_data: dictionary
        :param run_num: run number to insert data for
        :type run_num: string|int
        :param key_strings: string of sensor names separated by commas
        :type key_strings: string
        :param sensor_names: list of sensor names to be inserted into the table
        :type sensor_names: list
        :param table_name: name of the table to insert data into
        :type table_name: string
        :exception pymysql.Error: if there is an error inserting the data it tries to add the missing columns then insert
        """
        run_num = int(run_num)

        for elements in zip(*filtered_data.values()):
            try:
                if len(filtered_data.keys()) <= 1:
                    continue

                values = tuple(elements) + (run_num,)
                placeholders = ', '.join(['%s'] * len(values))

                query = f"INSERT INTO {table_name} ({key_strings}, run_num) VALUES ({placeholders})"
                self.cur.execute(query, values)

            except:
                missing_cols = [sensor for sensor in sensor_names if sensor not in self.get_existing_cols(table_name)]
                self.add_col(table_name, missing_cols)

                self.cur.execute(
                    f"INSERT INTO {table_name} ({key_strings}, run_num) VALUES {str(elements).rstrip(')')},{run_num});"
                )

    def _set_kpis(self, run_num: str|int):
        """
        Calculates and updates the maximum and average absolute values for specified sensors in the run_table.
        :param run_num: run number to calculate KPIs for
        :type run_num: string|int
        :exception pymysql.Error: if there is an error calculating the KPIs
        """
        try:
            for sensor, table in KPI_SENSORS:
                self.cur.execute(f"""UPDATE run_table SET
                max_{sensor} = (SELECT MAX(ABS({sensor})) FROM {table} WHERE run_num = {run_num}),
                avg_{sensor} = (SELECT AVG(ABS({sensor})) FROM {table} WHERE run_num = {run_num})
                WHERE run_num = {run_num};""")

        except pymysql.Error as err:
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
        """
        Filters the run_table based on specified thresholds and conditions.
        :param max_rt_IMUaY_thresh: Maximum threshold for rt_IMUaY, lateral acceleration sensor from IMU
        :type max_rt_IMUaY_thresh: int | double
        :param max_GPS_HorSpd_thresh: Maximum threshold for GPS_HorSpd, horizontal speed sensor from GPS
        :type max_GPS_HorSpd_thresh: int | double
        :param avg_rt_IMUaY_min: Minimum average threshold for rt_IMUaY, lateral acceleration sensor from IMU
        :type avg_rt_IMUaY_min: int | double
        :param avg_rt_IMUaY_max: Maximum average threshold for rt_IMUaY, lateral acceleration sensor from IMU
        :type avg_rt_IMUaY_max: int | double
        :param avg_GPS_HorSpd_min: Minimum average threshold for GPS_HorSpd, horizontal speed sensor from GPS
        :type avg_GPS_HorSpd_min: int | double
        :param avg_GPS_HorSpd_max: Maximum average threshold for GPS_HorSpd, horizontal speed sensor from GPS
        :type avg_GPS_HorSpd_max: int | double
        :param driver: Name of the driver to filter by
        :type driver: string
        :param weather: Weather conditions to filter by
        :type weather: string
        :return: List of run numbers that match the specified criteria
        :rtype: list
        :raises pymysql.Error: if there is an error executing the query
        """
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
                query = base_query

            self.cur.execute(query, params)
            return self.cur.fetchall()

        except pymysql.Error as err:
            self.log.error(err)
            return None

    def get_run_info(self, run_nums: list):
        """
        Retrieves run information for a list of run numbers from the database.
        :param run_nums: list of run numbers to retrieve information for
        :type run_nums: list
        :return: list of run meta information
        :rtype: list
        :raises pymysql.Error: if there is an error executing the query
        :raises TypeError: if the run number returns no results and it tries to access the index
        """
        run_info = []

        try:
            for run_num in run_nums:
                self.cur.execute(f"SELECT * FROM run_table WHERE run_num = %s", (run_num[0],))
                payload = self.cur.fetchall()
                if len(payload) > 0:
                    run_info.append(payload)
            return run_info

        except pymysql.Error as err:
            self.log.error(f"Error retrieving run info: {err}")
            return None

        except TypeError as err:
            self.log.error(f"Error retrieving run info: {err}")
            return None

    def retrieve_run_dates(self):
        """
        Retrieves all run dates from the run_table.
        :return: list of run dates
        :rtype: list
        """
        self.cur.execute(f"SELECT run_id FROM {TABLE_NAMES[0]}")

        payload = self.cur.fetchall()
        return [str(run_id[0]) for run_id in payload]

    def retrieve_sensor_data(self, table_name: str, run_num: str|int):
        """
        Retrieves sensor data from a specified table for a given run number.
        :param table_name: name of the table (flexcase) to retrieve data from
        :type table_name: string
        :param run_num: run number to retrieve data for
        :type run_num: string|int
        :return: dictionary containing sensor data and metadata
        :rtype: dictionary
        """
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

        #TODO uncomment
        # formated_payload.update({'units': self.get_units(cols)})

        return formated_payload

    def get_units(self, sensors: list):
        """
        Retrieves the units for the specified sensors from the unit_table.
        :param sensors: list of sensor names to retrieve units for
        :type sensors: list
        :return: list of tuples containing sensor names and their respective units
        :rtype: list
        """
        if sensors.__contains__('run_num'):
            sensors.remove('run_num')
        if sensors.__contains__('off_set'):
            sensors.remove('off_set')

        for sensor in sensors:
            self.cur.execute(f"SELECT * FROM {TABLE_NAMES[1]}")

        return self.cur.fetchall()

    def verify_data_integrity(self, filepath, run_id):
        """
        Verifies the integrity of uploaded data by comparing checksums.
        :param filepath: Path to the file to verify.
        :type filepath: str
        :param run_id: Run ID to compare against.
        :type run_id: str
        :return: True if the checksum matches, False otherwise.
        :rtype: bool
        """
        expected_checksum = None
        self.cur.execute("SELECT checksum FROM data_upload_log WHERE run_id = %s;", (run_id,))
        result = self.cur.fetchone()
        if result:
            expected_checksum = result[0]

        actual_checksum = compute_file_checksum(filepath)

        if expected_checksum == actual_checksum:
            self.log.info("Data integrity check PASSED.")
            return True
        else:
            self.log.warning(f"Data integrity check FAILED. Retrieved checksum = {actual_checksum}, expected checksum = {expected_checksum}")
            return False

    def remove_file(self, fp):
        """
        Removes a file from the filesystem.
        :param fp: filepath to the file to be removed
        :type fp: string
        """
        try:
            os.remove(fp)
            self.log.info(f"removed {fp}")
        except OSError as err:
            self.log.error(f"Error removing file {fp}: {err}")
            return None

    def close_con(self):
        """
        Closes the database connection and cursor.
    """
        if self.cur:
            self.cur.close()
            self.log.info("cursor closed")
        if self.connection:
            self.connection.close()
            self.log.info("connection terminated")

