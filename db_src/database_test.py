import mariadb

from random import randint
from database import DB
import datetime


# Connect to MariaDB server (use correct IP address or localhost)
db = DB()
log = db.log

        # date = datetime.datetime.now().strftime('%Y:%m:%d %H:%M:%S')
        # db.insert_sensor_data('output_directory/test.csv', {'driver': 'hurison hullswurth', 'date': date, 'conditions': 'rurney'})

        # db.insert_sensor_data(gen_rand_data(flexcase='test2', date=date))
        # print(db.retrieve_data(date))
        # db.retrieve_sensor_data('test', 83)
        # db.dict_to_csv(date)
        # parse_csv('output_directory/test.csv')
run_num = db.filter_kpis(1, 4, driver='hurison hullswurth', weather="rurney")
run_info = db.get_run_info(run_num)
print(run_info)
db.close_con()
