import csv

with (open("./need_upload", mode='r', newline='', encoding='utf-8') as file):
    reader = csv.DictReader(file)

    sensors = reader.fieldnames

    for row in reader:
        print(row['rt_Ignition'])
