import datetime
import json
import sys

from database import DB

fp = str(sys.argv[1])
meta = sys.argv[2]

for args in sys.argv:
    print(args)

print(fp)
print(meta)

# fp = datetime.time.strftime()

meta = json.loads(meta)

print(meta['date'])
print(type(meta))

db = DB()

db.insert_sensor_data(fp, meta)

db.dict_to_csv(meta['date'])

db.close_con()