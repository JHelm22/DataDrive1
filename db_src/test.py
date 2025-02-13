payload = {
    'list1': [1,2,3,4,5,6],
    'list2': [7,8,9,10,11,12],
    'list3': [13,14,15,16,17,18]
}
for i in zip(*payload.values()):
    # print(f'list1: %s, list2: %s, list3: %s', i)
    print(i)