import mariadb
import faulthandler
from random import randint
from database import DB
import datetime

def gen_rand_data(flexcase='test', date=datetime.datetime.now().strftime('%Y:%m:%d %H:%M:%S'), conditions='rainy', driver='harrison sanders halesworth 3rd', num_sensors=1):
    time = []
    for t in range(0,15,1):
        time.append(t)

    blob_payload = {
        "flexcase": flexcase,
        "date": date,
        "off_set": time,
        "conditions": conditions,
        "driver": driver,
        "units": []
    }

    for sensor in range(0,num_sensors):
        value = [float(randint(12, 200)) / float(x * (-1)) for x in range(2, 10)]
        blob_payload.update({f'sensor{sensor}': value})
        blob_payload['units'].append((f'sensor{sensor}', f'unit{sensor}'))

    return blob_payload


# Connect to MariaDB server (use correct IP address or localhost)
try:
    faulthandler.enable()
    db = DB()
    log = db.log
except Exception as err:
    print(f"couldn't create object or initialize logs: {err}")
    raise err
else:
    log.info("created cursor")

    try:
        date = datetime.datetime.now().strftime('%Y:%m:%d %H:%M:%S')
        log.info("date")
        db.insert_sensor_data('output_directory/test.csv', {'driver': 'driver1', 'date': date, 'conditions': 'clear'})
        log.info("past testfile insert call")
        # db.insert_sensor_data(gen_rand_data(flexcase='test2', date=date))
        # print(db.retrieve_data(date))
        # db.retrieve_sensor_data('test', )
        db.dict_to_csv(date)
        # parse_csv('output_directory/test.csv')
        run_num = db.filter_kpis(1, 4, driver='hurison hullswurth', weather="rurney")
        run_info = db.get_run_info(run_num)
        print(run_info)
    except mariadb.Error as err:
        log.error(f"{err}")
        # db.clear_table()
    # else:
        # Commit the changes to the database
        # log.info("Data has been uploaded to the MariaDB database.")
        # db.clear_tables()
    finally:
        db.close_con()
