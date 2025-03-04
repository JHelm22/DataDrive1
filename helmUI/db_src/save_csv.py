import sys

from database import DB


date = str(sys.argv[1])

db = DB()

db.dict_to_csv(date)

db.close_con()