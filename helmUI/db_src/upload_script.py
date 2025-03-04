import datetime
import json
import sys

from database import DB

fp = str(sys.argv[1])
meta = sys.argv[2]

for arg in sys.argv:
    print(arg)

# fp = datetime.time.strftime()

meta = json.loads(meta)


db = DB()

db.insert_sensor_data(fp, meta)


db.close_con()